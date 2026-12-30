# ESP32 DHT22 Temperature & Humidity Monitor (Blynk + Wokwi)

Dự án IoT giám sát **nhiệt độ và độ ẩm** theo thời gian thực sử dụng **ESP32**, cảm biến **DHT22**, nền tảng **Blynk Cloud** và mô phỏng trên **Wokwi** (build với **PlatformIO**, có **unit test C++** và **GitHub Actions CI**).

## Tính năng & cơ chế độ tin cậy

- Đọc dữ liệu nhiệt độ (°C) và độ ẩm (%) từ DHT22 mỗi **2 giây**, kiểm tra lỗi thư viện và lọc giá trị bất thường/ngoài dải (`isValidReading`: `-40..80°C`, `0..100%`, loại `NaN`/`Inf`).
- **Cảnh báo quá nhiệt có Hysteresis (`AlertController`):** bật cảnh báo (`V3`) khi `T >= 40.0°C` và chỉ tắt khi `T <= 38.0°C` để tránh nhấp nháy liên tục quanh ngưỡng.
- **Tự kết nối lại Wi-Fi & Blynk không chặn (non-blocking)** với thuật toán **Exponential Backoff** (`2s → 4s → 8s → ... → tối đa 60s`).
- **Hardware Watchdog Timer (`esp_task_wdt`, 30s)** tự khởi động lại nếu firmware bị treo.
- **Vận hành offline an toàn:** tiếp tục đo, cập nhật cảnh báo và ghi log cấu trúc `[uptime] [LEVEL] ...` ngay cả khi mất kết nối cloud.
- **Tách cấu hình bí mật (`secrets.h`)** khỏi mã nguồn và tách hằng số phần cứng/ngưỡng ra `include/config.h`.
- **Unit test C++ thuần** (`sensor_logic.h`) + **CI tự động** chạy cả unit test `g++` lẫn biên dịch firmware ESP32 trên PlatformIO.

## Sơ đồ nối dây (`diagram.json`)

| Chân ESP32 | Chân DHT22 | Mô tả |
|---|---|---|
| `3V3` | `VCC` | Nguồn 3.3V |
| `GND.2` | `GND` | Mass |
| `GPIO 15` | `SDA` | Tín hiệu dữ liệu (`INPUT_PULLUP`) |

## Cấu hình Blynk Virtual Pins

| Virtual Pin | Chức năng | Kiểu dữ liệu |
|---|---|---|
| `V1` | Hiển thị nhiệt độ (°C) | Float |
| `V2` | Công tắc điều khiển từ Blynk App | Int (`0` / `1`) |
| `V3` | LED cảnh báo quá nhiệt (hysteresis `40°C / 38°C`) | Int (`0` / `1`) |
| `V4` | Hiển thị độ ẩm (%) | Float |

## Cấu trúc thư mục

```text
.
├── .github/workflows/ci.yml           # CI: chạy unit test g++ & build ESP32 PlatformIO
├── .gitignore
├── README.md
└── Blynk_DHT_ESP32/
    ├── diagram.json                   # Sơ đồ mạch mô phỏng Wokwi
    ├── wokwi.toml                     # Cấu hình chạy Wokwi
    ├── platformio.ini                 # Cấu hình PlatformIO (esp32dev + native)
    ├── include/
    │   ├── config.h                   # Hằng số chân GPIO, ngưỡng hysteresis, backoff, WDT
    │   ├── sensor_logic.h             # Logic thuần C++ (dễ kiểm thử độc lập)
    │   └── secrets.h.example          # Mẫu cấu hình Blynk & Wi-Fi
    ├── src/
    │   └── main.cpp                   # Firmware ESP32
    └── test/
        └── test_sensor_logic.cpp      # Unit test cho validation, hysteresis, backoff
```

## Hướng dẫn cài đặt, chạy & kiểm thử

### 1. Cấu hình secrets & build firmware

```bash
cp Blynk_DHT_ESP32/include/secrets.h.example Blynk_DHT_ESP32/include/secrets.h
# Điền BLYNK_TEMPLATE_ID, BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS thật vào secrets.h

pio run -d Blynk_DHT_ESP32 -e esp32dev
```

### 2. Chạy unit test C++

```bash
g++ -std=c++17 -Wall -Wextra -Werror -IBlynk_DHT_ESP32/include \
  Blynk_DHT_ESP32/test/test_sensor_logic.cpp -o /tmp/test_sensor_logic
/tmp/test_sensor_logic
```

> **Bảo mật:** `include/secrets.h` đã được thêm vào `.gitignore` để tránh commit token/mật khẩu thật. Nếu trước đó token đã từng nằm trong lịch sử commit, hãy **thu hồi và tạo lại Auth Token mới** trong Blynk Console.

## Lộ trình nâng cấp tiếp theo

- Thêm ring buffer cục bộ (LittleFS/NVS) để lưu đệm và đồng bộ lại dữ liệu khi mạng khôi phục.
- Hỗ trợ OTA update và provisioning qua BLE/Wi-Fi Captive Portal.
- Hỗ trợ TLS / MQTT broker riêng cho triển khai quy mô nhiều thiết bị.
