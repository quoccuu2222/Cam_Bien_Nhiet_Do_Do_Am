#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Missing include/secrets.h! Copy include/secrets.h.example to include/secrets.h and fill in your credentials."
#endif

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHTesp.h>

#define DHTPIN 15
DHTesp dht;

BlynkTimer timer;

bool controlState = false;

BLYNK_WRITE(V2)
{
  int value = param.asInt();
  controlState = (value == 1);
  Serial.print("[Control] Trang thai dieu khien tu App: ");
  Serial.println(controlState ? "BAT" : "TAT");
}

void sendData() {
  if (Blynk.connected()) {
    TempAndHumidity data = dht.getTempAndHumidity();

    if (dht.getStatus() != 0) {
      Serial.print("[CANH BAO] Loi: Khong doc duoc DHT22! Ma loi: ");
      Serial.println(dht.getStatusString());
      return;
    }

    float t = data.temperature;
    float h = data.humidity;

    Serial.print("[Nhiet Do] "); Serial.print(t);
    Serial.print("°C | [Do Am] "); Serial.print(h); Serial.println("%");

    Blynk.virtualWrite(V1, t);                 // Nhiệt độ (°C)
    Blynk.virtualWrite(V4, h);                 // Độ ẩm (%)
    Blynk.virtualWrite(V3, t > 40 ? 1 : 0);    // LED cảnh báo (T > 40°C)

    Serial.print("[Control] Trang thai dieu khien: ");
    Serial.println(controlState ? "BAT" : "TAT");
  } else {
    Serial.println("... Doi ket noi Blynk...");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println(">>> Khoi dong ESP32 Wokwi + DHT22 (DHTesp) + Blynk");

  pinMode(DHTPIN, INPUT_PULLUP);
  dht.setup(DHTPIN, DHTesp::DHT22);

  delay(3000); // Cho DHT khoi dong

  dht.getTempAndHumidity();
  delay(100);

  Serial.print("--- Dang ket noi WiFi: ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  int counter = 0;
  while (WiFi.status() != WL_CONNECTED && counter < 20) {
    delay(500);
    Serial.print(".");
    counter++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[THANH CONG] Ket noi WiFi thanh cong!");
    Serial.print("IP Address: "); Serial.println(WiFi.localIP());

    Serial.println("--- Dang ket noi Blynk...");
    Blynk.config(BLYNK_AUTH_TOKEN);
  } else {
    Serial.println("\n[THAT BAI] Ket noi WiFi that bai! Co gang ket noi lai sau.");
  }

  timer.setInterval(2000L, sendData); // Gui du lieu moi 2 giay
}

void loop() {
  Blynk.run();
  timer.run();
}
