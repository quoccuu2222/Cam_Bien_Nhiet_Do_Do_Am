#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>

#include "../include/sensor_logic.h"

static void test_is_valid_reading() {
  assert(iot_logic::isValidReading(25.5f, 60.0f));
  assert(iot_logic::isValidReading(-40.0f, 0.0f));
  assert(iot_logic::isValidReading(80.0f, 100.0f));

  assert(!iot_logic::isValidReading(std::numeric_limits<float>::quiet_NaN(), 50.0f));
  assert(!iot_logic::isValidReading(25.0f, std::numeric_limits<float>::infinity()));
  assert(!iot_logic::isValidReading(-40.1f, 50.0f));
  assert(!iot_logic::isValidReading(80.1f, 50.0f));
  assert(!iot_logic::isValidReading(25.0f, -0.1f));
  assert(!iot_logic::isValidReading(25.0f, 100.1f));
}

static void test_alert_hysteresis() {
  iot_logic::AlertController ctrl(40.0f, 38.0f);

  assert(!ctrl.isActive());
  assert(!ctrl.update(39.9f));  // Below ON threshold
  assert(ctrl.update(40.0f));   // Hits ON threshold -> activates
  assert(ctrl.update(39.5f));   // Inside hysteresis band -> stays ON
  assert(ctrl.update(38.1f));   // Still above OFF threshold -> stays ON
  assert(ctrl.update(std::numeric_limits<float>::quiet_NaN()));  // Ignore NaN
  assert(!ctrl.update(38.0f));  // Drops to OFF threshold -> clears
  assert(!ctrl.update(39.9f));  // Stays OFF until >= 40.0 again
}

static void test_reconnect_backoff() {
  assert(iot_logic::computeReconnectDelayMs(0, 2000UL, 60000UL) == 2000UL);
  assert(iot_logic::computeReconnectDelayMs(1, 2000UL, 60000UL) == 4000UL);
  assert(iot_logic::computeReconnectDelayMs(2, 2000UL, 60000UL) == 8000UL);
  assert(iot_logic::computeReconnectDelayMs(5, 2000UL, 60000UL) == 60000UL);
  assert(iot_logic::computeReconnectDelayMs(100, 2000UL, 60000UL) == 60000UL);
  assert(iot_logic::computeReconnectDelayMs(0, 5000UL, 3000UL) == 3000UL);
  assert(iot_logic::computeReconnectDelayMs(0, 0UL, 60000UL) == 0UL);
}

int main() {
  test_is_valid_reading();
  test_alert_hysteresis();
  test_reconnect_backoff();
  std::cout << "All sensor_logic unit tests PASSED.\n";
  return 0;
}
