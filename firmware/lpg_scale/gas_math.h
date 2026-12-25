// Arithmetic of the LPG scale: from the load cells' counts to grams, gas and days left.
// It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace gas {

// ---------- From counts to grams ----------

// The converter gives 24-bit numbers. At either end the wires are loose or a cell is broken.
constexpr int32_t kLowestCount = -8388608, kHighestCount = 8388607;
// Counts that a cylinder makes at the very least, and an empty scale's drift never does
constexpr int32_t kCylinderCounts = 60000;
// Half of the readings may lie this far apart, about 100 g. More means that something moves.
constexpr int32_t kSteadyCounts = 1500;

struct Scale {
  bool hasZero = false, hasSpan = false;
  int32_t zero = 0;              // counts with nothing on it
  float countsPerGram = 12.5f;   // rough, until it is calibrated. Negative if two wires are swapped.

  float grams(int32_t counts) const { return (static_cast<float>(counts) - zero) / countsPerGram; }
  bool isLoaded(int32_t counts) const { return hasZero && fabsf(static_cast<float>(counts) - zero) > kCylinderCounts; }

  // Learns the counts for a gram from a full cylinder of known weight. After the first time only
  // a small correction is taken, so that a half-empty one is not mistaken for a full one.
  bool calibrate(int32_t counts, float knownGrams) {
    if (!isLoaded(counts) || knownGrams < 1000) return false;
    const float found = (static_cast<float>(counts) - zero) / knownGrams;
    if (fabsf(found) < 4 || fabsf(found) > 40) return false;
    if (hasSpan && fabsf(found / countsPerGram - 1) > 0.10f) return false;
    countsPerGram = found;
    hasSpan = true;
    return true;
  }
};

// Average of the middle half of the readings, which it sorts in place. Returns false if they
// are too far apart or at the end of the range.
inline bool steadyValue(int32_t* values, size_t count, int32_t& out) {
  if (count < 4) return false;
  for (size_t i = 1; i < count; i++) {
    const int32_t v = values[i];
    size_t j = i;
    for (; j > 0 && values[j - 1] > v; j--) values[j] = values[j - 1];
    values[j] = v;
  }
  const size_t from = count / 4, to = count - count / 4;
  if (values[from] <= kLowestCount || values[to - 1] >= kHighestCount) return false;
  if (values[to - 1] - values[from] > kSteadyCounts) return false;
  int64_t sum = 0;
  for (size_t i = from; i < to; i++) sum += values[i];
  out = static_cast<int32_t>(sum / static_cast<int64_t>(to - from));
  return true;
}

// ---------- The cylinder and what is used ----------

constexpr uint32_t kDay = 86400;
constexpr float kSlowestUse = 20;     // grams a day, so that the days left stay a sensible number
constexpr int32_t kMostDays = 999;
constexpr float kMemoryDays = 14;     // how far back the average reaches

struct Reading {
  bool present = false;       // a cylinder stands on the scale
  bool newCylinder = false;   // it was exchanged for another one just now
  float gasGrams = 0, percent = 0;
  int32_t daysLeft = 0;
  int32_t emptyGrams = 0;     // changed when newCylinder is true and it was a full one
};

struct Usage {
  float gramsPerDay = 300;
  uint16_t daysLearned = 0;
  bool hasLast = false;
  float lastGrams = 0;        // total weight when a cylinder was last seen
  bool dayRuns = false;
  float dayStartGrams = 0;
  uint32_t daySeconds = 0;
  bool maybeNew = false;      // the weight has jumped up, and is looked at once more
  float maybeGrams = 0;

  void startDay(float grams) {
    dayRuns = true;
    dayStartGrams = grams;
    daySeconds = 0;
  }

  // Takes the weight on the scale, seconds after the last time. worthSaving tells
  // that something was learned that should outlast a power cut.
  Reading update(float grams, uint32_t seconds, int32_t emptyGrams, int32_t fullGasGrams, bool& worthSaving) {
    Reading r;
    r.emptyGrams = emptyGrams;
    worthSaving = false;
    if (grams < emptyGrams * 0.8f) {  // taken away
      maybeNew = false;
      dayRuns = false;
      return r;
    }
    r.present = true;

    if (hasLast && grams > lastGrams + fullGasGrams * 0.2f) {
      // Much heavier: another cylinder, or somebody leans on it. The next reading tells.
      if (maybeNew && fabsf(grams - maybeGrams) < 200) {
        maybeNew = false;
        r.newCylinder = worthSaving = true;
        // Refilled ones are full, so the rest is its empty weight. That also takes out what the
        // load cells have drifted. If the result is odd, it was not full.
        const int32_t empty = lroundf(grams) - fullGasGrams;
        if (fabsf(static_cast<float>(empty - emptyGrams)) <= fullGasGrams * 0.18f) r.emptyGrams = empty;
        lastGrams = grams;
        startDay(grams);
      } else {
        maybeNew = true;
        maybeGrams = grams;
        dayRuns = false;
      }
    } else {
      maybeNew = false;
      if (!hasLast) worthSaving = true;
      hasLast = true;
      lastGrams = grams;
      if (!dayRuns) startDay(grams);
      else daySeconds += seconds;
      if (daySeconds >= kDay) {
        learn((dayStartGrams - grams) * kDay / daySeconds, fullGasGrams);
        startDay(grams);
        worthSaving = true;
      }
    }

    r.gasGrams = grams - r.emptyGrams;
    if (r.gasGrams < 0) r.gasGrams = 0;
    r.percent = 100 * r.gasGrams / fullGasGrams;
    if (r.percent > 100) r.percent = 100;
    const float days = r.gasGrams / (gramsPerDay > kSlowestUse ? gramsPerDay : kSlowestUse);
    r.daysLeft = days > kMostDays ? kMostDays : static_cast<int32_t>(days);
    return r;
  }

 private:
  void learn(float used, int32_t fullGasGrams) {
    // A little below 0 is drift, and is kept so that it averages out. More is something put on top.
    if (used < -300 || used > fullGasGrams) return;
    // The first guess counts as one day.
    const float share = 1.0f / (daysLearned + 2 < kMemoryDays ? daysLearned + 2 : kMemoryDays);
    gramsPerDay += (used - gramsPerDay) * share;
    if (daysLearned < UINT16_MAX) daysLearned++;
  }
};

}  // namespace gas
