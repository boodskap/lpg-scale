// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/lpg_scale/gas_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
static bool near(float a, float b, float by) { return std::fabs(a - b) <= by; }

static void testScale() {
  gas::Scale s;
  CHECK(!s.isLoaded(400000));                // no zero yet, so nothing can be said
  CHECK(!s.calibrate(400000, 29700));
  s.zero = -120000;                          // cheap cells are far from 0 when empty
  s.hasZero = true;
  const int32_t full = -120000 + static_cast<int32_t>(29700 * 14.2f);
  CHECK(!s.isLoaded(-119000));
  CHECK(!s.calibrate(-119000, 29700));       // nothing on it
  CHECK(s.calibrate(full, 29700));
  CHECK(near(s.grams(full), 29700, 1));
  CHECK(near(s.grams(-120000), 0, 1));
  const int32_t half = -120000 + static_cast<int32_t>(22600 * 14.2f);
  CHECK(!s.calibrate(half, 29700));          // a half-empty cylinder is not taken for a full one
  CHECK(near(s.grams(full), 29700, 1));      // and changes nothing

  gas::Scale swapped;                        // two signal wires the wrong way round
  swapped.hasZero = true;
  CHECK(swapped.calibrate(-29700 * 14, 29700));
  CHECK(near(swapped.grams(-15500 * 14), 15500, 1));

  int32_t out = 0;
  int32_t good[] = {1000, 1010, 990, 1005, 900000, 995, 1000, -50000};  // two stray ones
  CHECK(gas::steadyValue(good, 8, out) && near(out, 1000, 10));
  int32_t moving[] = {1000, 9000, 3000, 7000, 5000, 11000, 2000, 6000};
  CHECK(!gas::steadyValue(moving, 8, out));
  int32_t broken[] = {8388607, 8388607, 8388607, 8388607, 8388607, 8388607, 8388607, 8388607};
  CHECK(!gas::steadyValue(broken, 8, out));
  CHECK(!gas::steadyValue(good, 3, out));
}

// A home that uses perDay grams, weighed every few hours, with the cells' noise and drift.
static void testMonths(float perDay, int everyHours) {
  gas::Usage u;
  int32_t empty = 15500;
  float realEmpty = 15800, gasLeft = 14200;  // the stamped weight is a little off
  float drift = 0;
  bool saving = false;
  int changes = 0, worst = 0;
  const int days = 200;
  for (int hour = 0; hour < days * 24; hour++) {
    const int hourOfDay = hour % 24;
    const bool cooking = hourOfDay == 7 || hourOfDay == 12 || hourOfDay == 20;
    if (cooking) gasLeft -= perDay / 3;
    if (hour % everyHours) continue;
    drift = 100 * std::sin(hour * 0.26f) + hour * 0.02f;  // day and night, and creep
    if (gasLeft < perDay) {
      // taken away for one reading, then a full one with another empty weight
      const gas::Reading none = u.update(30, everyHours * 3600, empty, 14200, saving);
      CHECK(!none.present);
      gasLeft = 14200;
      realEmpty = changes % 2 ? 15100 : 16900;
      changes++;
      gas::Reading r = u.update(realEmpty + gasLeft + drift, everyHours * 3600, empty, 14200, saving);
      CHECK(!r.newCylinder && u.maybeNew);
      r = u.update(realEmpty + gasLeft + drift + 15, 120, empty, 14200, saving);
      CHECK(r.newCylinder && saving && near(r.percent, 100, 0.5f));
      empty = r.emptyGrams;
      CHECK(near(empty, realEmpty + drift, 20));
      continue;
    }
    const float noise = (std::rand() % 41) - 20;
    const gas::Reading r = u.update(realEmpty + gasLeft + drift + noise, everyHours * 3600, empty, 14200, saving);
    CHECK(r.present && !r.newCylinder);
    if (changes > 0 && gasLeft < 5000) {
      const int off = std::abs(r.daysLeft - static_cast<int>(gasLeft / perDay));
      if (off > worst) worst = off;
    }
  }
  std::printf("  %.0f g a day, weighed every %d h: %d cylinders, average found %.0f g, days left off by at most %d\n", perDay, everyHours, changes, u.gramsPerDay, worst);
  CHECK(changes > 0);
  CHECK(near(u.gramsPerDay, perDay, perDay * 0.15f + 10));
  CHECK(worst <= 2 + 200 / perDay);
}

static void testOddThings() {
  gas::Usage u;
  bool saving = false;
  gas::Reading r = u.update(20500, 0, 15500, 14200, saving);
  CHECK(r.present && saving && r.daysLeft == 16 && near(r.gasGrams, 5000, 1) && near(r.percent, 35.2f, 0.1f));

  // Somebody leans on it for one reading: no new cylinder, and the average stays.
  r = u.update(26000, 3600, 15500, 14200, saving);
  CHECK(!r.newCylinder && r.emptyGrams == 15500);
  r = u.update(20480, 120, 15500, 14200, saving);
  CHECK(!r.newCylinder && !u.maybeNew && u.gramsPerDay == 300);

  // Exchanged for one that is not full: the empty weight that was set stays.
  u.update(24500, 3600, 15500, 14200, saving);
  r = u.update(24500, 120, 15500, 14200, saving);
  CHECK(r.newCylinder && r.emptyGrams == 15500 && near(r.gasGrams, 9000, 1));

  // The same cylinder is lifted for cleaning and put back.
  r = u.update(0, 3600, 15500, 14200, saving);
  CHECK(!r.present);
  r = u.update(24450, 3600, 15500, 14200, saving);
  CHECK(r.present && !r.newCylinder && !u.maybeNew);

  // Nobody cooks for a month: the days left grow, but stay a sensible number.
  for (int day = 0; day < 60; day++) r = u.update(24450, 86400, 15500, 14200, saving);
  CHECK(r.daysLeft > 200 && r.daysLeft <= 999);

  // Below the empty weight there is no gas, and not less than none.
  gas::Usage v;
  r = v.update(15300, 0, 15500, 14200, saving);
  CHECK(r.present && r.gasGrams == 0 && r.daysLeft == 0);
}

int main() {
  testScale();
  testMonths(150, 4);
  testMonths(300, 4);
  testMonths(300, 1);
  testMonths(550, 4);
  testOddThings();
  std::printf(failures ? "%d checks failed\n" : "Gas arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
