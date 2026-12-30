#pragma once

// Hardware pins
constexpr int DHT_PIN = 15;

// Sampling & telemetry intervals (ms)
constexpr unsigned long SAMPLE_INTERVAL_MS = 2000UL;
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 10000UL;

// Reconnect exponential backoff (ms)
constexpr unsigned long RECONNECT_BASE_DELAY_MS = 2000UL;
constexpr unsigned long RECONNECT_MAX_DELAY_MS = 60000UL;

// Over-temperature alert hysteresis (°C)
// Alert turns ON at >= 40.0°C and clears only when dropping <= 38.0°C
// to avoid rapid flickering around the threshold.
constexpr float TEMP_ALERT_ON_C = 40.0f;
constexpr float TEMP_ALERT_OFF_C = 38.0f;

// Hardware watchdog timeout (seconds)
constexpr uint32_t WATCHDOG_TIMEOUT_SECONDS = 30;
