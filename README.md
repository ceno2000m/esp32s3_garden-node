# 家庭菜園モニタリング IoT ノード (`garden-node`)

Seeed Studio XIAO ESP32C3 を使用した、家庭菜園向けの土壌環境（温度・水分量）計測用 Web API サーバーです。  
自宅サーバーやスマートホームシステムから定期的に API を叩くことで、高頻度なデータトラッキングと可視化を行うことができます。

---

## 🛠 ハードウェア仕様 & ピン結線

### 1. 必要なパーツ一覧
- **マイコン**: Seeed Studio XIAO ESP32C3
- **土壌温度センサー**: Elecrow STH01102S / DS18B20 (防水1-Wireデジタル温度センサー)
- **土壌水分センサー**: Cytron Maker Soil Moisture Sensor (静電容量式アナログ水分センサー)
- **プルアップ抵抗**: 4.7kΩ 抵抗器 × 1本 (温度センサー用)

---

### 2. ピン結線表

| XIAO ESP32C3 ピン | GPIOピン番号 | 接続先パーツ / ピン名 | 信号種別 | 備考 |
| :--- | :--- | :--- | :--- | :--- |
| **3V3** | - | 各センサーの VCC / 電源線 (赤) | 電源 (+3.3V) | ※4.7kΩ抵抗の一端も接続 |
| **GND** | - | 各センサーの GND / グランド線 (黒) | GND (0V) | |
| **D0** | GPIO2 | 土壌水分センサー (**AOUT / 信号線**) | アナログ入力 | ADC (0〜4095) |
| **D1** | GPIO3 | 土壌温度センサー (**DATA / 信号線 (黄/青)**) | 1-Wire デジタル | ※3V3との間に **4.7kΩプルアップ抵抗** を接続 |

> **⚠️ 注意事項**  
> DS18B20 安定動作のため、**3V3** と **D1(GPIO3)** の間に必ず **4.7kΩ のプルアップ抵抗** を配線してください。

---

## 📚 依存ライブラリ

本プロジェクトで使用しているライブラリとそれぞれの役割一覧です。

### 1. 外部ライブラリ（Arduino IDE のライブラリマネージャから要インストール）

- **OneWire** (by Paul Stoffregen)
  - **役割**: DS18B20 温度センサーとマイコン間で 1-Wire 通信を行うための低レイヤライブラリ。
- **DallasTemperature** (by Miles Burton)
  - **役割**: `OneWire` 上で動作し、DS18B20 の温度計測・摂氏（℃）データの変換・分解能（精度）設定などを容易にする高機能ライブラリ。

### 2. ESP32 コア標準ライブラリ（ボードパッケージに含まれるため追加インストール不要）

- **WiFi.h**
  - **役割**: ESP32C3 の Wi-Fi 機能を制御し、指定されたアクセスポイント（SSID）への接続や IP アドレスの取得・管理を行います。
- **WebServer.h**
  - **役割**: マイコン上で HTTP Web サーバーを起動し、クライアントからのリクエスト（`GET /api/data` や `GET /reset`）を受け取って処理結果や JSON データを返却します。
- **ESPmDNS.h**
  - **役割**: mDNS (Multicast DNS) 機能を提供し、IP アドレスを直接指定する代わりに `http://garden-node.local/` のようなホスト名でアクセスできるようにします。

---

## 📂 プロジェクト構成

garden-node/
├── garden-node.ino    # メインエントリーポイント (setup / loop)
├── config.h           # Wi-Fi設定、ピン配置、キャリブレーション値
├── sensors.h          # センサーモジュールのインターフェース宣言
├── sensors.cpp        # DS18B20およびアナログ水分センサーの制御ロジック
├── web_server.h       # Web APIおよびWi-Fiモジュールのインターフェース宣言
├── web_server.cpp     # REST APIエンドポイントとmDNSの設定
└── README.md          # 本ドキュメント

---

## 🌐 Web API 仕様

`http://<IPアドレス>/` または `http://garden-node.local/` でアクセス可能です。

### 1. 観測データ取得 API
- **Endpoint**: `GET /api/data`
- **Content-Type**: `application/json`
- **Response Example**:
  {
    "temperature": 24.5,
    "moisture": 42,
    "status": "ok"
  }
  *(温度取得失敗時は `"temperature": null` となります)*

---

### 2. リモートリセット API
- **Endpoint**: `GET /reset`
- **Content-Type**: `text/plain`
- **Description**: リクエストを受信後、1秒後にマイコン本体（ESP32C3）をハードウェア再起動します。

---

## ⚙️ セットアップ手順

1. 本リポジトリをクローンまたはダウンロードします。
2. `config.h` および `web_server.cpp` 内の Wi-Fi 設定をご自身の環境に合わせて書き換えます。
   const char* WIFI_SSID     = "YOUR_WIFI_SSID";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
3. Arduino IDE でボードに **`XIAO_ESP32C3`** を選択し、書き込みを行います。
4. シリアルモニタ（通信速度: `115200`）を開き、接続された IP アドレスを確認します。

---

## 🔧 土壌水分センサーのキャリブレーション（校正）

静電容量式水分センサーの個体差に合わせて、`config.h` 内の以下の数値を調整してください。

const int AIR_VALUE   = 3200; // 空気中（完全乾燥時）のアナログRaw値
const int WATER_VALUE = 1300; // 水中（完全浸水時）のアナログRaw値

1. センサーを乾燥させた状態で `analogRead(D0)` の Raw 値を取得 -> `AIR_VALUE` に設定
2. センサー下部を水に浸けた状態で Raw 値を取得 -> `WATER_VALUE` に設定
