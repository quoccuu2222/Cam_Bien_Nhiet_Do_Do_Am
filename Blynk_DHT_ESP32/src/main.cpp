#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Missing include/secrets.h! Copy include/secrets.h.example to include/secrets.h and fill in your credentials."
#endif

#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <BlynkSimpleEsp32.h>
#include <DHTesp.h>
#include <WiFi.h>
#include <esp_task_wdt.h>

#include "config.h"
#include "sensor_logic.h"

namespace {

DHTesp dht;
BlynkTimer timer;
iot_logic::AlertController alertCtrl(TEMP_ALERT_ON_C, TEMP_ALERT_OFF_C);

bool controlState = false;
float lastTempC = NAN;
float lastHumidityPct = NAN;

unsigned int wifiAttempts = 0;
unsigned long nextWifiRetryMs = 0;
unsigned int blynkAttempts = 0;
unsigned long nextBlynkRetryMs = 0;
bool blynkConfigured = false;

void logMsg(const char* level, const char* message) {
  Serial.print('[');
  Serial.print(millis());
  Serial.print("ms] [");
  Serial.print(level);
  Serial.print("] ");
  Serial.println(message);
}

void logReading(float t, float h, bool alertActive, bool synced) {
  Serial.print('[');
  Serial.print(millis());
  Serial.print("ms] [INFO] Temp=");
  Serial.print(t, 1);
  Serial.print("C Hum=");
  Serial.print(h, 1);
  Serial.print("% Alert=");
  Serial.print(alertActive ? "ON" : "OFF");
  Serial.print(" Control=");
  Serial.print(controlState ? "ON" : "OFF");
  Serial.print(" Cloud=");
  Serial.println(synced ? "SYNCED" : "OFFLINE");
}

void ensureConnectivity() {
  const unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    if (now >= nextWifiRetryMs) {
      const unsigned long backoff = iot_logic::computeReconnectDelayMs(
          wifiAttempts, RECONNECT_BASE_DELAY_MS, RECONNECT_MAX_DELAY_MS);
      nextWifiRetryMs = now + backoff;
      ++wifiAttempts;

      logMsg("WARN", "Wi-Fi disconnected; attempting reconnect...");
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASS);
    }
    return;
  }

  if (wifiAttempts > 0) {
    wifiAttempts = 0;
    logMsg("INFO", "Wi-Fi connected.");
    Serial.print("[INFO] IP Address: ");
    Serial.println(WiFi.localIP());
  }

  if (!blynkConfigured) {
    Blynk.config(BLYNK_AUTH_TOKEN);
    blynkConfigured = true;
    nextBlynkRetryMs = 0;
  }

  if (!Blynk.connected() && now >= nextBlynkRetryMs) {
    const unsigned long backoff = iot_logic::computeReconnectDelayMs(
        blynkAttempts, RECONNECT_BASE_DELAY_MS, RECONNECT_MAX_DELAY_MS);
    nextBlynkRetryMs = now + backoff;
    ++blynkAttempts;

    logMsg("WARN", "Blynk disconnected; attempting reconnect...");
    if (Blynk.connect(2000)) {
      blynkAttempts = 0;
      logMsg("INFO", "Blynk connected.");
    }
  } else if (Blynk.connected() && blynkAttempts > 0) {
    blynkAttempts = 0;
    logMsg("INFO", "Blynk connected.");
  }
}

void sampleAndPublish() {
  TempAndHumidity data = dht.getTempAndHumidity();
  if (dht.getStatus() != 0) {
    Serial.print('[');
    Serial.print(millis());
    Serial.print("ms] [ERROR] DHT22 read failed: ");
    Serial.println(dht.getStatusString());
    return;
  }

  if (!iot_logic::isValidReading(data.temperature, data.humidity)) {
    logMsg("WARN", "Discarded out-of-range or NaN DHT22 reading.");
    return;
  }

  lastTempC = data.temperature;
  lastHumidityPct = data.humidity;
  const bool alertActive = alertCtrl.update(lastTempC);

  bool synced = false;
  if (Blynk.connected()) {
    Blynk.virtualWrite(V1, lastTempC);          // Nhiệt độ (°C)
    Blynk.virtualWrite(V4, lastHumidityPct);    // Độ ẩm (%)
    Blynk.virtualWrite(V3, alertActive ? 1 : 0); // LED cảnh báo (hysteresis 40°C / 38°C)
    synced = true;
  }

  logReading(lastTempC, lastHumidityPct, alertActive, synced);
}

}  // namespace

BLYNK_WRITE(V2) {
  controlState = (param.asInt() == 1);
  logMsg("INFO", controlState ? "Remote control -> ON" : "Remote control -> OFF");
}

void setup() {
  Serial.begin(115200);
  logMsg("INFO", "Booting ESP32 DHT22 Monitor (Watchdog + Hysteresis + Backoff Reconnect)");

#if defined(ESP_IDF_VERSION_MAJOR) && ESP_IDF_VERSION_MAJOR >= 5
  const esp_task_wdt_config_t wdtConfig = {
      .timeout_ms = WATCHDOG_TIMEOUT_SECONDS * 1000U,
      .idle_core_mask = 0,
      .trigger_panic = true,
  };
  if (esp_task_wdt_init(&wdtConfig) == ESP_ERR_INVALID_STATE) {
    esp_task_wdt_reconfigure(&wdtConfig);
  }
#else
  esp_task_wdt_init(WATCHDOG_TIMEOUT_SECONDS, true);
#endif
  esp_task_wdt_add(nullptr);

  pinMode(DHT_PIN, INPUT_PULLUP);
  dht.setup(DHT_PIN, DHTesp::DHT22);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  const unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - wifiStart) < WIFI_CONNECT_TIMEOUT_MS) {
    esp_task_wdt_reset();
    delay(250);
  }

  if (WiFi.status() == WL_CONNECTED) {
    logMsg("INFO", "Initial Wi-Fi connection established.");
    Serial.print("[INFO] IP Address: ");
    Serial.println(WiFi.localIP());
    Blynk.config(BLYNK_AUTH_TOKEN);
    blynkConfigured = true;
  } else {
    logMsg("WARN", "Initial Wi-Fi timeout; will retry with backoff in loop.");
  }

  timer.setInterval(SAMPLE_INTERVAL_MS, sampleAndPublish);
}

void loop() {
  esp_task_wdt_reset();
  ensureConnectivity();
  if (Blynk.connected()) {
    Blynk.run();
  }
  timer.run();
}
