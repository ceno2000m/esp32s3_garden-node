#include "config.h"
#include "sensors.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  Serial.println(F("====================================="));
  Serial.println(F("家庭菜園ガジェット: 分割ファイル構成"));
  Serial.println(F("====================================="));

  delay(500);

  // 各機能の初期化
  initTemperatureSensor();
  initMoistureSensor();
  initWiFi();
  initWebServer();
}

void loop() {
  // Webサーバーへのリクエスト処理を委譲
  handleWebRequests();
}
