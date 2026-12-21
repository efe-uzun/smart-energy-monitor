#pragma once

#include <math.h>
#include <stdint.h>

// Integrates non-negative load power using the trapezoidal rule.
// Timestamp subtraction is unsigned so millis() rollover is handled safely.
class EnergyAccumulator {
 public:
  EnergyAccumulator()
      : energyWh_(0.0), previousPowerW_(0.0f),
        previousTimestampMs_(0), hasPrevious_(false) {}

  void reset() {
    energyWh_ = 0.0;
    previousPowerW_ = 0.0f;
    previousTimestampMs_ = 0;
    hasPrevious_ = false;
  }

  // Returns false for invalid or negative power. An invalid sample clears
  // the integration baseline so a later sample cannot bridge a bad interval.
  bool addSample(float powerW, uint32_t timestampMs) {
    if (!isfinite(powerW) || powerW < 0.0f) {
      hasPrevious_ = false;
      return false;
    }

    if (!hasPrevious_) {
      previousPowerW_ = powerW;
      previousTimestampMs_ = timestampMs;
      hasPrevious_ = true;
      return true;
    }

    const uint32_t elapsedMs = timestampMs - previousTimestampMs_;
    if (elapsedMs > 0U) {
      const double averagePowerW =
          (static_cast<double>(previousPowerW_) +
           static_cast<double>(powerW)) / 2.0;
      energyWh_ += averagePowerW *
                   static_cast<double>(elapsedMs) / 3600000.0;
    }

    previousPowerW_ = powerW;
    previousTimestampMs_ = timestampMs;
    return true;
  }

  double energyWh() const { return energyWh_; }

 private:
  double energyWh_;
  float previousPowerW_;
  uint32_t previousTimestampMs_;
  bool hasPrevious_;
};
