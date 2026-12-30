#pragma once

#include <cmath>
#include <cstdint>

namespace iot_logic {

// DHT22 datasheet operating limits: -40°C to 80°C, 0% to 100% RH.
inline bool isValidReading(float tempC, float humidityPct) {
  if (!std::isfinite(tempC) || !std::isfinite(humidityPct)) {
    return false;
  }
  if (tempC < -40.0f || tempC > 80.0f) {
    return false;
  }
  if (humidityPct < 0.0f || humidityPct > 100.0f) {
    return false;
  }
  return true;
}

// Hysteresis alert state machine to prevent chatter around a single threshold.
class AlertController {
 public:
  AlertController(float onThresholdC, float offThresholdC)
      : onThresholdC_(onThresholdC), offThresholdC_(offThresholdC) {}

  bool update(float tempC) {
    if (!std::isfinite(tempC)) {
      return active_;
    }
    if (!active_ && tempC >= onThresholdC_) {
      active_ = true;
    } else if (active_ && tempC <= offThresholdC_) {
      active_ = false;
    }
    return active_;
  }

  bool isActive() const { return active_; }

 private:
  float onThresholdC_;
  float offThresholdC_;
  bool active_ = false;
};

// Overflow-safe exponential backoff for Wi-Fi / Blynk reconnect attempts.
inline unsigned long computeReconnectDelayMs(
    unsigned int attempt,
    unsigned long baseDelayMs,
    unsigned long maxDelayMs) {
  if (baseDelayMs == 0 || maxDelayMs == 0) {
    return 0;
  }
  if (baseDelayMs >= maxDelayMs) {
    return maxDelayMs;
  }
  unsigned long delayMs = baseDelayMs;
  for (unsigned int i = 0; i < attempt; ++i) {
    if (delayMs >= maxDelayMs / 2) {
      return maxDelayMs;
    }
    delayMs *= 2;
  }
  return delayMs;
}

}  // namespace iot_logic
