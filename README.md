# MXChip AZ3166 Embedded HTTP REST API Server

An embedded **HTTP/1.1 REST API Server** running on the **MXChip AZ3166 IoT DevKit**, exposing JSON sensor endpoints (`HTS221` temperature/humidity, `LPS22HB` pressure) and `POST` actuator control endpoints (RGB LED color/brightness + OLED display text), verified with **Postman**.

---

## Problem Statement
Configure the MXChip AZ3166 as an HTTP server over Wi-Fi:
1. Implement **GET** endpoints (`/`, `/temperature`, `/humidity`, `/pressure`, `/sensors`, `/status`) returning structured **JSON** telemetry.
2. Implement **POST** endpoints to control the onboard **RGB LED** (color & brightness) and **OLED** display text, returning proper HTTP status codes (`200 OK`, `400 Bad Request`, `404 Not Found`, `405 Method Not Allowed`).

---

## Verification Screenshots
![Postman GET Sensors](docs/images/postman-get-sensors.png)
![Postman POST LED](docs/images/postman-post-led.png)
![MXChip OLED IP](docs/images/mxchip-oled-ip.jpg)
![MXChip RGB Control](docs/images/mxchip-rgb-control.jpg)

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- Bundled Sensor Drivers: [`lib/`](lib/)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
