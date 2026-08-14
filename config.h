#ifndef CONFIG_H
#define CONFIG_H

// --- Wi-Fi設定 ---
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;
extern const char* HOST_NAME;

// --- ピン配置の定義 ---
const int TEMP_SENSOR_PIN  = 3; // D1 (GPIO3): 温度センサー
const int MOIST_SENSOR_PIN = 2; // D0 (GPIO2): 水分センサー

// --- キャリブレーション値 ---
const int AIR_VALUE   = 3200;
const int WATER_VALUE = 1300;

#endif // CONFIG_H
