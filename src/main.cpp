// #include <Arduino.h>
// #include <OledDisplay.h>

// #define RED_LED   20
// #define GREEN_LED 19
// #define BLUE_LED  39

// void setColor(bool red, bool green, bool blue,
//               const char* colorName) {

//   // Turn OFF all channels first (active HIGH)
//   digitalWrite(RED_LED, LOW);
//   digitalWrite(GREEN_LED, LOW);
//   digitalWrite(BLUE_LED, LOW);

//   digitalWrite(RED_LED, red ? HIGH : LOW);
//   digitalWrite(GREEN_LED, green ? HIGH : LOW);
//   digitalWrite(BLUE_LED, blue ? HIGH : LOW);

//   // OLED
//   Screen.clean();
//   Screen.print(colorName);

//   // Serial Monitor
//   Serial.println(colorName);
// }

// void setup() {
//   Serial.begin(115200);

//   pinMode(RED_LED, OUTPUT);
//   pinMode(GREEN_LED, OUTPUT);
//   pinMode(BLUE_LED, OUTPUT);

//   Screen.init();

//   Serial.println("RGB Sequence Started");
// }

// void loop() {

//   // RED
//   setColor(true, false, false, "RED");
//   delay(1000);

//   // GREEN
//   setColor(false, true, false, "GREEN");
//   delay(1000);

//   // BLUE
//   setColor(false, false, true, "BLUE");
//   delay(1000);

//   // WHITE
//   setColor(true, true, true, "WHITE");
//   delay(1000);

//   // LED OFF - Waiting
//   setColor(false, false, false, "Waiting");
//   delay(3000);
// }

//TASK #01
// #include <Arduino.h>
// #include "AZ3166WiFi.h"
// #include "OledDisplay.h"
// #include "HTS221Sensor.h"
// #include "LPS22HBSensor.h"

// DevI2C sensorBus(D14, D15);
// HTS221Sensor tempHumiditySensor(sensorBus);
// LPS22HBSensor pressureSensor(sensorBus);
// bool tempHumidityReady = false;
// bool pressureReady = false;

// char ssid[] = "YOUR_WIFI_SSID";
// char password[] = "YOUR_WIFI_PASSWORD";

// WiFiServer server(80);

// void setup() {
//   Serial.begin(115200);

//   tempHumidityReady = (tempHumiditySensor.init(NULL) == 0) &&
//                       (tempHumiditySensor.enable() == 0);
//   pressureReady = (pressureSensor.init(NULL) == 0);
//   Serial.println(tempHumidityReady ? "HTS221 ready" : "HTS221 init failed");
//   Serial.println(pressureReady ? "LPS22HB ready" : "LPS22HB init failed");

//   while (WiFi.begin(ssid, password) != WL_CONNECTED) {
//     delay(3000);
//   }

//   IPAddress ip = WiFi.localIP();
//   Serial.println(ip);

//   Screen.clean();
//   Screen.print(0, "HTTP Server");
//   Screen.print(1, ip.get_address());

//   server.begin();
// }

// void loop() {
//   WiFiClient client = server.available();
//   if (!client) return;

//   String request = "";
//   unsigned long start = millis();

//   while (millis() - start < 3000 && request.length() < 4096) {
//     if (client.available()) {
//       request += (char)client.read();
//       if (request.endsWith("\r\n\r\n")) break;
//     } else delay(1);
//   }

//   if (request.endsWith("\r\n\r\n")) {
//     String firstLine = request.substring(0, request.indexOf('\r'));
//     Serial.println(firstLine);
//     int firstSpace = firstLine.indexOf(' ');
//     int secondSpace = firstLine.indexOf(' ', firstSpace + 1);
//     String status = "200 OK";
//     String type = "application/json";
//     String body;

//     if (firstSpace <= 0 || secondSpace <= firstSpace + 1) {
//       status = "400 Bad Request";
//       body = "{\"error\":\"Invalid request line\"}";
//     } else {
//       String method = firstLine.substring(0, firstSpace);
//       String path = firstLine.substring(firstSpace + 1, secondSpace);
//       bool all = (path == "/sensors");
//       bool needTemperature = (path == "/temperature" || all);
//       bool needHumidity = (path == "/humidity" || all);
//       bool needPressure = (path == "/pressure" || all);
//       bool sensorRoute = needTemperature || needHumidity || needPressure;

//       if (path != "/" && !sensorRoute) {
//         status = "404 Not Found";
//         body = "{\"error\":\"Endpoint not found\"}";
//       } else if (method != "GET") {
//         status = "405 Method Not Allowed";
//         body = "{\"error\":\"Use GET for this endpoint\"}";
//       } else if (path == "/") {
//         type = "text/plain";
//         body = "Welcome to MXChip HTTP Server";
//       } else {
//         float temperature = 0, humidity = 0, pressure = 0;
//         bool ok = true;

//         if (needTemperature) {
//           ok = tempHumidityReady &&
//                tempHumiditySensor.getTemperature(&temperature) == 0;
//         }
//         if (ok && needHumidity) {
//           ok = tempHumidityReady &&
//                tempHumiditySensor.getHumidity(&humidity) == 0;
//         }
//         if (ok && needPressure) {
//           ok = pressureReady &&
//                pressureSensor.getPressure(&pressure) == 0;
//         }

//         if (!ok) {
//           status = "503 Service Unavailable";
//           body = "{\"error\":\"Sensor reading unavailable\"}";
//         } else if (all) {
//           body = "{\"temperature\":" + String(temperature, 2);
//           body += ",\"humidity\":" + String(humidity, 2);
//           body += ",\"pressure\":" + String(pressure, 2) + "}";
//         } else if (needTemperature) {
//           body = "{\"temperature\":" + String(temperature, 2) + "}";
//         } else if (needHumidity) {
//           body = "{\"humidity\":" + String(humidity, 2) + "}";
//         } else {
//           body = "{\"pressure\":" + String(pressure, 2) + "}";
//         }
//       }
//     }

//     client.print("HTTP/1.1 ");
//     client.println(status);
//     client.print("Content-Type: ");
//     client.println(type);
//     client.print("Content-Length: ");
//     client.println(body.length());
//     if (status == "405 Method Not Allowed") {
//       client.println("Allow: GET");
//     }
//     client.println("Connection: close");
//     client.println();
//     client.print(body);
//   }

//   delay(10);
//   client.stop();
// }

#include <Arduino.h>
#include <ArduinoJson.h>
#include "AZ3166WiFi.h"
#include "OledDisplay.h"
#include "RGB_LED.h"
#include "HTS221Sensor.h"
#include "LPS22HBSensor.h"

DevI2C sensorBus(D14, D15);
HTS221Sensor tempHumiditySensor(sensorBus);
LPS22HBSensor pressureSensor(sensorBus);
RGB_LED rgbLed;

bool tempHumidityReady = false;
bool pressureReady = false;

char ssid[] = "YOUR_WIFI_SSID";
char password[] = "YOUR_WIFI_PASSWORD";

WiFiServer server(80);

// Device state
bool ledOn = false;
int ledR = 255, ledG = 255, ledB = 255;
int ledBrightness = 100;
String oledText = "";
String ipStr = "";

// ---------- Hardware helpers ----------
void applyLed() {
  if (ledOn) {
    rgbLed.setColor(ledR * ledBrightness / 100,
                    ledG * ledBrightness / 100,
                    ledB * ledBrightness / 100);
  } else {
    rgbLed.turnOff();
  }
}

void refreshOled() {
  Screen.clean();
  Screen.print(0, "HTTP Server");
  Screen.print(1, ipStr.c_str());
  if (oledText.length() > 0) {
    Screen.print(2, oledText.c_str(), true);
  }
}

String buildStatus() {
  StaticJsonDocument<384> doc;
  doc["led"] = ledOn ? "ON" : "OFF";
  JsonObject color = doc.createNestedObject("color");
  color["r"] = ledR;
  color["g"] = ledG;
  color["b"] = ledB;
  doc["brightness"] = ledBrightness;
  doc["oled_text"] = oledText;
  doc["ip"] = ipStr;
  doc["uptime_s"] = millis() / 1000;
  String out;
  serializeJson(doc, out);
  return out;
}

String errorBody(const char* msg) {
  return String("{\"error\":\"") + msg + "\"}";
}

// ---------- HTTP helper ----------
void sendResponse(WiFiClient &client, const String &status, const String &type,
                  const String &body, const char* allow = NULL) {
  client.print("HTTP/1.1 ");
  client.println(status);
  client.print("Content-Type: ");
  client.println(type);
  client.print("Content-Length: ");
  client.println(body.length());
  if (allow) {
    client.print("Allow: ");
    client.println(allow);
  }
  client.println("Connection: close");
  client.println();
  client.print(body);
}

// ---------- POST handler ----------
void handlePost(const String &path, const String &reqBody, String &status, String &body) {
  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, reqBody);
  if (err) {
    status = "400 Bad Request";
    body = errorBody("Invalid JSON");
    return;
  }

  if (path == "/led") {
    if (!doc["state"].is<const char*>()) {
      status = "400 Bad Request";
      body = errorBody("Field 'state' (ON/OFF) required");
      return;
    }
    String s = doc["state"].as<String>();
    s.toUpperCase();
    if (s == "ON") ledOn = true;
    else if (s == "OFF") ledOn = false;
    else {
      status = "400 Bad Request";
      body = errorBody("state must be ON or OFF");
      return;
    }
    applyLed();

  } else if (path == "/led/color") {
    if (!doc["r"].is<int>() || !doc["g"].is<int>() || !doc["b"].is<int>()) {
      status = "400 Bad Request";
      body = errorBody("Integer fields r, g, b required");
      return;
    }
    int r = doc["r"], g = doc["g"], b = doc["b"];
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
      status = "400 Bad Request";
      body = errorBody("r, g, b must be 0-255");
      return;
    }
    ledR = r; ledG = g; ledB = b;
    ledOn = true;
    applyLed();

  } else if (path == "/led/brightness") {
    if (!doc["brightness"].is<int>()) {
      status = "400 Bad Request";
      body = errorBody("Integer field 'brightness' required");
      return;
    }
    int br = doc["brightness"];
    if (br < 0 || br > 100) {
      status = "400 Bad Request";
      body = errorBody("brightness must be 0-100");
      return;
    }
    ledBrightness = br;
    ledOn = true;
    applyLed();

  } else if (path == "/oled") {
    if (!doc["text"].is<const char*>()) {
      status = "400 Bad Request";
      body = errorBody("Field 'text' required");
      return;
    }
    String t = doc["text"].as<String>();
    if (t.length() > 32) {
      status = "400 Bad Request";
      body = errorBody("text max 32 characters");
      return;
    }
    oledText = t;
    refreshOled();
  }

  status = "200 OK";
  body = buildStatus();
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);

  tempHumidityReady = (tempHumiditySensor.init(NULL) == 0) &&
                      (tempHumiditySensor.enable() == 0);
  pressureReady = (pressureSensor.init(NULL) == 0);
  Serial.println(tempHumidityReady ? "HTS221 ready" : "HTS221 init failed");
  Serial.println(pressureReady ? "LPS22HB ready" : "LPS22HB init failed");

  rgbLed.turnOff();

  while (WiFi.begin(ssid, password) != WL_CONNECTED) {
    delay(3000);
  }

  IPAddress ip = WiFi.localIP();
  ipStr = String(ip.get_address());
  Serial.println(ipStr);
  refreshOled();

  server.begin();
}

// ---------- Loop ----------
void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  // 1) Read headers
  String request = "";
  unsigned long start = millis();
  while (millis() - start < 3000 && request.length() < 4096) {
    if (client.available()) {
      request += (char)client.read();
      if (request.endsWith("\r\n\r\n")) break;
    } else delay(1);
  }

  if (request.endsWith("\r\n\r\n")) {
    String firstLine = request.substring(0, request.indexOf('\r'));
    Serial.println(firstLine);
    int firstSpace = firstLine.indexOf(' ');
    int secondSpace = firstLine.indexOf(' ', firstSpace + 1);

    String status = "200 OK";
    String type = "application/json";
    String body;
    const char* allow = NULL;

    if (firstSpace <= 0 || secondSpace <= firstSpace + 1) {
      status = "400 Bad Request";
      body = errorBody("Invalid request line");
    } else {
      String method = firstLine.substring(0, firstSpace);
      String path = firstLine.substring(firstSpace + 1, secondSpace);

      bool all = (path == "/sensors");
      bool needTemperature = (path == "/temperature" || all);
      bool needHumidity = (path == "/humidity" || all);
      bool needPressure = (path == "/pressure" || all);
      bool sensorRoute = needTemperature || needHumidity || needPressure;

      bool getRoute = (path == "/" || sensorRoute || path == "/status");
      bool postRoute = (path == "/led" || path == "/led/color" ||
                        path == "/led/brightness" || path == "/oled");

      if (!getRoute && !postRoute) {
        status = "404 Not Found";
        body = errorBody("Endpoint not found");

      } else if (getRoute && method != "GET") {
        status = "405 Method Not Allowed";
        body = errorBody("Use GET for this endpoint");
        allow = "GET";

      } else if (postRoute && method != "POST") {
        status = "405 Method Not Allowed";
        body = errorBody("Use POST for this endpoint");
        allow = "POST";

      } else if (path == "/") {
        type = "text/plain";
        body = "Welcome to MXChip HTTP Server";

      } else if (path == "/status") {
        body = buildStatus();

      } else if (postRoute) {
        // 2) Read the POST body using Content-Length
        String lower = request;
        lower.toLowerCase();
        int p = lower.indexOf("content-length:");
        int contentLength = (p >= 0) ? lower.substring(p + 15).toInt() : 0;

        if (contentLength <= 0) {
          status = "400 Bad Request";
          body = errorBody("Request body required");
        } else if (contentLength > 512) {
          status = "413 Payload Too Large";
          body = errorBody("Body too large");
        } else {
          String reqBody = "";
          unsigned long bStart = millis();
          while (millis() - bStart < 3000 && (int)reqBody.length() < contentLength) {
            if (client.available()) reqBody += (char)client.read();
            else delay(1);
          }
          if ((int)reqBody.length() < contentLength) {
            status = "400 Bad Request";
            body = errorBody("Incomplete body");
          } else {
            handlePost(path, reqBody, status, body);
          }
        }

      } else {
        // Sensor GET routes
        float temperature = 0, humidity = 0, pressure = 0;
        bool ok = true;

        if (needTemperature) {
          ok = tempHumidityReady &&
               tempHumiditySensor.getTemperature(&temperature) == 0;
        }
        if (ok && needHumidity) {
          ok = tempHumidityReady &&
               tempHumiditySensor.getHumidity(&humidity) == 0;
        }
        if (ok && needPressure) {
          ok = pressureReady &&
               pressureSensor.getPressure(&pressure) == 0;
        }

        if (!ok) {
          status = "503 Service Unavailable";
          body = errorBody("Sensor reading unavailable");
        } else if (all) {
          body = "{\"temperature\":" + String(temperature, 2);
          body += ",\"humidity\":" + String(humidity, 2);
          body += ",\"pressure\":" + String(pressure, 2) + "}";
        } else if (needTemperature) {
          body = "{\"temperature\":" + String(temperature, 2) + "}";
        } else if (needHumidity) {
          body = "{\"humidity\":" + String(humidity, 2) + "}";
        } else {
          body = "{\"pressure\":" + String(pressure, 2) + "}";
        }
      }
    }

    sendResponse(client, status, type, body, allow);
  }

  delay(10);
  client.stop();
}