# ESP32 DHT22 Temperature & Humidity Monitor (Blynk + Wokwi)

Dự án IoT giám sát **nhiệt độ và độ ẩm** theo thời gian thực sử dụng **ESP32**, cảm biến **DHT22**, nền tảng **Blynk Cloud** và mô phỏng trên **Wokwi** (quản lý build bằng **PlatformIO**).

## Tính năng chính

- Đọc dữ liệu nhiệt độ (°C) và độ ẩm (%) từ cảm biến DHT22 mỗi **2 giây**.
- Gửi dữ liệu lên Blynk Cloud và kiểm tra trạng thái lỗi khi đọc cảm biến.
- Tự động bật cảnh báo trên Virtual Pin `V3` khi nhiệt độ vượt ngưỡng **40°C**.
- Hỗ trợ nhận tín hiệu điều khiển từ ứng dụng Blynk qua Virtual Pin `V2` (BẬT/TẮT).
- Sơ đồ mạch sẵn sàng để chạy mô phỏng trên Wokwi (`diagram.json`, `wokwi.toml`).

## Sơ đồ nối dây (`diagram.json`)

| Chân ESP32 | Chân DHT22 | Mô tả |
|---|---|---|
| `3V3` | `VCC` | Nguồn 3.3V |
| `GND.2` | `GND` | Mass |
| `GPIO 15` | `SDA` | Tín hiệu dữ liệu (có `INPUT_PULLUP`) |

## Cấu hình Blynk Virtual Pins

| Virtual Pin | Chức năng | Kiểu dữ liệu |
|---|---|---|
| `V1` | Hiển thị nhiệt độ (°C) | Float |
| `V2` | Công tắc điều khiển từ Blynk App | Int (`0` / `1`) |
| `V3` | LED cảnh báo quá nhiệt (`T > 40°C`) | Int (`0` / `1`) |
| `V4` | Hiển thị độ ẩm (%) | Float |

## Cấu trúc thư mục

```text
.
├── .gitignore
├── README.md
└── Blynk_DHT_ESP32/
    ├── diagram.json             # Sơ đồ mạch mô phỏng Wokwi
    ├── wokwi.toml               # Cấu hình chạy Wokwi
    ├── platformio.ini           # Cấu hình board ESP32 & thư viện PlatformIO
    ├── include/
    │   └── secrets.h.example    # Mẫu cấu hình Blynk & Wi-Fi
    └── src/
        └── main.cpp             # Firmware ESP32 + DHT22 + Blynk
```

## Hướng dẫn cài đặt & chạy

1. Mở thư mục `Blynk_DHT_ESP32/` bằng **VS Code** với extension **PlatformIO IDE** (và **Wokwi Simulator** nếu chạy mô phỏng).
2. Sao chép file mẫu `include/secrets.h.example` thành `include/secrets.h`:

   ```bash
   cp Blynk_DHT_ESP32/include/secrets.h.example Blynk_DHT_ESP32/include/secrets.h
   ```

3. Điền thông tin thực tế của bạn vào `Blynk_DHT_ESP32/include/secrets.h` (`BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, `BLYNK_AUTH_TOKEN`, `WIFI_SSID`, `WIFI_PASS`).
4. Build firmware bằng PlatformIO (`pio run`) hoặc chạy mô phỏng trực tiếp bằng Wokwi.

> **Bảo mật:** `include/secrets.h` đã được thêm vào `.gitignore` để tránh đẩy token/mật khẩu thật lên GitHub. Nếu trước đó token đã từng xuất hiện trong lịch sử commit, hãy **thu hồi và tạo lại Auth Token mới** trong Blynk Console.
