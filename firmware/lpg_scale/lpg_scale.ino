// LPG cylinder scale: Seeed XIAO nRF52840 + Wio-SX1262 + HX711 + four 50 kg load cells.
// Weighs the cylinder, and works out the gas and the days that are left. Sleeping, radio,
// LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
//
// This is not a gas leak alarm.
#include "sensor_node.h"
#include "gas_math.h"

constexpr uint8_t PIN_BUTTON = D0;       // to GND while pressed
constexpr uint8_t PIN_SCALE_DATA = D6;   // HX711 DT
constexpr uint8_t PIN_SCALE_CLOCK = D7;  // HX711 SCK. HIGH puts it to sleep, and the load cells with it.

constexpr uint32_t HOLD_SET_UP_MS = 5000;   // set the zero, or calibrate
constexpr uint32_t HOLD_FORGET_MS = 15000;  // forget both, and set the zero
constexpr uint32_t SECOND_LOOK_MS = 120000;  // when the cylinder seems to be a new one

// ---------- What is kept when the power goes ----------

struct Kept {
  uint32_t version;
  gas::Scale scale;
  gas::Usage usage;
};
struct SavedKept {
  Kept kept;
  uint32_t check;
};
constexpr uint32_t KEPT_VERSION = 1;
constexpr const char* KEPT_FILE = "/gas";

Kept kept;
enum class SetUp : uint8_t { kNo, kZeroOrSpan, kForget };
SetUp setUpWanted = SetUp::kNo;
bool reportWanted = false;
uint32_t lastTicks = 0;
uint32_t lastRoundMs = 0;

uint32_t checkOf(const Kept& k) {
  const uint8_t key[16] = {};  // only finds damage, so it needs no secret
  return static_cast<uint32_t>(sensorlink::siphash24(key, reinterpret_cast<const uint8_t*>(&k), sizeof(k)));
}

void saveKept() {
  static SavedKept saved;
  memcpy(static_cast<void*>(&saved.kept), &kept, sizeof(kept));
  saved.check = checkOf(kept);
  if (!writeFile(KEPT_FILE, &saved, sizeof(saved))) LOG("Could not write to the flash\n");
}

void forgetKept() {
  memset(static_cast<void*>(&kept), 0, sizeof(kept));
  kept = Kept();
  kept.version = KEPT_VERSION;
  kept.usage.gramsPerDay = FIRST_GRAMS_PER_DAY;
}

void loadKept() {
  static SavedKept saved;
  forgetKept();
  if (!readFile(KEPT_FILE, &saved, sizeof(saved)) || saved.kept.version != KEPT_VERSION || saved.check != checkOf(saved.kept)) return;
  memcpy(static_cast<void*>(&kept), &saved.kept, sizeof(kept));
  // Nobody knows how long the battery was out, so a new day begins.
  kept.usage.dayRuns = kept.usage.maybeNew = false;
}

void blink(uint8_t led, int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(led, LOW);
    delay(250);
    digitalWrite(led, HIGH);
    delay(250);
  }
}

// ---------- Load cells ----------

bool waitForScale(uint32_t ms) {
  const uint32_t start = millis();
  while (digitalRead(PIN_SCALE_DATA) == HIGH) {
    if (millis() - start > ms) return false;
    delay(2);
  }
  return true;
}

int32_t readScale() {
  uint32_t v = 0;
  noInterrupts();  // a clock pulse over 60 us would put the HX711 to sleep
  for (int i = 0; i < 25; i++) {  // the 25th pulse asks for gain 128 again
    digitalWrite(PIN_SCALE_CLOCK, HIGH);
    delayMicroseconds(1);
    if (i < 24) v = v << 1 | (digitalRead(PIN_SCALE_DATA) == HIGH);
    digitalWrite(PIN_SCALE_CLOCK, LOW);
    delayMicroseconds(1);
  }
  interrupts();
  return static_cast<int32_t>(v << 8) >> 8;  // 24 bits with a sign
}

// Wakes the HX711, weighs until the readings agree, and lets it sleep again.
bool weigh(int32_t& counts) {
  bool good = false;
  digitalWrite(PIN_SCALE_CLOCK, LOW);
  for (int attempt = 0; attempt < 3 && !good; attempt++) {
    int32_t values[8];
    size_t count = 0;
    // The first ones after waking up are not settled yet.
    for (int i = 0; i < 12 && waitForScale(700); i++) {
      const int32_t v = readScale();
      if (i >= 4) values[count++] = v;
    }
    if (count < 8) {
      LOG("The HX711 does not answer\n");
      break;
    }
    good = gas::steadyValue(values, count, counts);
  }
  digitalWrite(PIN_SCALE_CLOCK, HIGH);
  return good;
}

// ---------- Setting up with the button ----------

void setUpScale(bool weighed, int32_t counts) {
  if (setUpWanted == SetUp::kForget) forgetKept();
  setUpWanted = SetUp::kNo;
  bool good = weighed;
  if (weighed && !kept.scale.isLoaded(counts)) {
    kept.scale.zero = counts;
    kept.scale.hasZero = true;
    LOG("Zero set at %ld\n", static_cast<long>(counts));
    blink(LED_GREEN, 2);
  } else if (weighed) {
    const bool first = !kept.scale.hasSpan;
    good = kept.scale.calibrate(counts, setting(sensorlink::kEmptyWeightG) + setting(sensorlink::kFullGasG));
    if (good && first) kept.usage.hasLast = false;  // what was seen before was in rough grams
    if (good) blink(LED_GREEN, 4);
  }
  if (good) saveKept();
  else blink(LED_RED, 5);
}

bool reportNow() {
  if (reportWanted) return true;
  if (kept.usage.maybeNew && millis() - lastRoundMs > SECOND_LOOK_MS) return reportWanted = true;
  if (digitalRead(PIN_BUTTON) == HIGH) return false;
  // Blue while it is held, green once it is long enough for setting up, red for forgetting all.
  const uint32_t start = millis();
  digitalWrite(LED_BLUE, LOW);
  while (digitalRead(PIN_BUTTON) == LOW && millis() - start < 30000) {
    const uint32_t held = millis() - start;
    if (held > HOLD_SET_UP_MS) {
      digitalWrite(LED_BLUE, HIGH);
      digitalWrite(LED_GREEN, held > HOLD_FORGET_MS ? HIGH : LOW);
      digitalWrite(LED_RED, held > HOLD_FORGET_MS ? LOW : HIGH);
    }
    delay(20);
  }
  const uint32_t held = millis() - start;
  digitalWrite(LED_BLUE, HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, HIGH);
  // Half a minute is a stuck button, not a wish.
  if (held < 30000 && held > HOLD_SET_UP_MS) setUpWanted = held > HOLD_FORGET_MS ? SetUp::kForget : SetUp::kZeroOrSpan;
  return reportWanted = held < 30000;
}

void beforeRestart() {
  if (kept.version == KEPT_VERSION) saveKept();
}

// ---------- One round ----------

void prepareSensor() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_SCALE_DATA, INPUT);
  digitalWrite(PIN_SCALE_CLOCK, HIGH);
  pinMode(PIN_SCALE_CLOCK, OUTPUT);
}

void measure(sensorlink::Report& report, float) {
  if (kept.version != KEPT_VERSION) loadKept();  // the files are ready by now
  // Counted in ticks, because millis() does not wrap round evenly on this board.
  const uint32_t ticks = xTaskGetTickCount();
  const uint32_t seconds = (ticks - lastTicks) / configTICK_RATE_HZ;
  reportWanted = false;

  int32_t counts = 0;
  const bool weighed = weigh(counts);
  if (setUpWanted != SetUp::kNo) setUpScale(weighed, counts);
  lastRoundMs = millis();
  if (!weighed || !kept.scale.hasZero) return;
  lastTicks += seconds * configTICK_RATE_HZ;  // a round without a weight counts with the next one

  const float grams = kept.scale.grams(counts);
  if (!kept.scale.hasSpan) {
    // Only roughly right until it is calibrated, so nothing is worked out from it.
    report.values.add(sensorlink::kWeight, lroundf(grams));
    return;
  }
  bool worthSaving = false;
  const gas::Reading r = kept.usage.update(grams, seconds, setting(sensorlink::kEmptyWeightG), setting(sensorlink::kFullGasG), worthSaving);
  if (r.present) {
    if (r.emptyGrams != setting(sensorlink::kEmptyWeightG) && sensorlink::settingInRange(sensorlink::kEmptyWeightG, r.emptyGrams)) {
      settings.product.change(sensorlink::kEmptyWeightG, r.emptyGrams);
      saveSettings(settings);
      describeNext = true;  // show it on the receiver
    }
    report.values.add(sensorlink::kDaysLeft, r.daysLeft);
    report.values.add(sensorlink::kGasLeft, lroundf(r.gasGrams));
    report.values.add(sensorlink::kLevel, lroundf(r.percent * 10));
  }
  report.values.add(sensorlink::kWeight, lroundf(grams));
  if (worthSaving) saveKept();
}

void setup() { beginNode(); }
void loop() { runNode(); }
