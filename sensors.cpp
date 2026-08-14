#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"
#include "sensors.h"

// 内部インスタンスの生成
static OneWire oneWire(TEMP_SENSOR_PIN);
static DallasTemperature tempSensors(&oneWire);

void initTemperatureSensor() {
  Serial.print(F("[INFO] 温度センサー初期化中..."));
  tempSensors.begin();
  delay(100);
  int deviceCount = tempSensors.getDeviceCount();
  if (deviceCount == 0) {
    delay(200);
    tempSensors.begin();
    deviceCount = tempSensors.getDeviceCount();
  }
  Serial.print(F(" 検出数: "));
  Serial.println(deviceCount);
  if (deviceCount > 0) {
    tempSensors.setResolution(12);
  }
}

void initMoistureSensor() {
  Serial.println(F("[INFO] 土壌水分センサー設定中..."));
  analogReadResolution(12);
}

float readTemperature() {
  tempSensors.requestTemperatures(); 
  return tempSensors.getTempCByIndex(0);
}

int readMoisturePercent() {
  int rawValue = analogRead(MOIST_SENSOR_PIN);
  int moisturePercent = map(rawValue, AIR_VALUE, WATER_VALUE, 0, 100);
  if (moisturePercent > 100) moisturePercent = 100;
  if (moisturePercent < 0)   moisturePercent = 0;
  return moisturePercent;
}
