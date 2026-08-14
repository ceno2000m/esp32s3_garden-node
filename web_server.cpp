#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DallasTemperature.h> // DEVICE_DISCONNECTED_C の判定用
#include "config.h"
#include "sensors.h"
#include "web_server.h"

// 実際のWi-Fi接続情報（config.hのextern実体）
const char* WIFI_SSID     = "YOUR_WIFI_SSID";     // ★ご自身のWi-FiのSSIDに書き換えてください
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD"; // ★ご自身のWi-Fiのパスワードに書き換えてください
const char* HOST_NAME     = "garden-node";

// 80番ポートでWebサーバーを定義
static WebServer server(80);

// --- エンドポイントハンドラ ---

static void handleGetData() {
  float temp = readTemperature();
  int moist = readMoisturePercent();

  String json = "{";
  if (temp == DEVICE_DISCONNECTED_C) {
    json += "\"temperature\": null,";
  } else {
    json += "\"temperature\": " + String(temp, 1) + ",";
  }
  json += "\"moisture\": " + String(moist) + ",";
  json += "\"status\": \"ok\"";
  json += "}";

  server.send(200, "application/json", json);
  Serial.println(F("[HTTP] GET /api/data -> JSON送信完了"));
}

static void handleReset() {
  Serial.println(F("[HTTP] GET /reset -> リモートリセットを受信"));
  server.send(200, "text/plain; charset=utf-8", "ESP32C3を再起動します...");
  delay(1000); 
  ESP.restart();
}

static void handleNotFound() {
  server.send(404, "text/plain", "404 Not Found");
}

// --- 公開関数 ---

void initWiFi() {
  Serial.print(F("[INFO] Wi-Fi接続中: "));
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(F("."));
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.print(F("[SUCCESS] Wi-Fi接続成功! IP: "));
    Serial.println(WiFi.localIP());

    if (MDNS.begin(HOST_NAME)) {
      Serial.print(F("[SUCCESS] mDNS有効化: http://"));
      Serial.print(HOST_NAME);
      Serial.println(F(".local/"));
    }
  } else {
    Serial.println();
    Serial.println(F("[⚠️WARN] Wi-Fi接続失敗"));
  }
}

void initWebServer() {
  server.on("/api/data", HTTP_GET, handleGetData);
  server.on("/reset", HTTP_GET, handleReset);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println(F("[SUCCESS] HTTP Webサーバーが起動しました。"));
}

void handleWebRequests() {
  server.handleClient();
}
