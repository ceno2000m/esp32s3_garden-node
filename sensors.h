#ifndef SENSORS_H
#define SENSORS_H

// センサーの初期化処理
void initTemperatureSensor();
void initMoistureSensor();

// データの読み取り処理
float readTemperature();
int readMoisturePercent();

#endif // SENSORS_H
