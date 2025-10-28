#define BLYNK_TEMPLATE_ID "TMPL6shpqBmS_"
#define BLYNK_TEMPLATE_NAME "Quickstart Device"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHTesp.h> 

#define BLYNK_AUTH_TOKEN "jpB_NqkmmTYmUx4cppXNrPlHcXZKR4UG"
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASS ""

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
    // Đọc dữ liệu
    TempAndHumidity data = dht.getTempAndHumidity();

    // Kiểm tra trạng thái đọc
    if (dht.getStatus() != 0) {
      Serial.print("[CANH BAO] Loi: Khong doc duoc DHT22! Ma loi: ");
      Serial.println(dht.getStatusString());
      return;
    }

    float t = data.temperature;
    float h = data.humidity;

    Serial.print("[Nhiet Do] "); Serial.print(t);
    Serial.print("°C | [Do Am] "); Serial.print(h); Serial.println("%");

    Blynk.virtualWrite(V1, t);
    Blynk.virtualWrite(V4, h);                 // Gauge hiển thị nhiệt độ
    Blynk.virtualWrite(V3, t > 40 ? 1 : 0);    // LED cảnh báo (T > 40)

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
  
  delay(3000); // Cho DHT khởi động

  // Thực hiện một lần đọc ban đầu để đảm bảo cảm biến sẵn sàng
  dht.getTempAndHumidity();
  delay(100);

  // Wi-Fi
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
    Serial.println("\n[THAT BAI] Ket noi WiFi that bai! Co gang ket nối lại sau.");
  }

  timer.setInterval(2000L, sendData); // Timer 2s
}

void loop() {
  Blynk.run();
  timer.run();
}
