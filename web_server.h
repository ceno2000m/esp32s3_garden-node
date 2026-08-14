#ifndef WEB_SERVER_H
#define WEB_SERVER_H

// Wi-FiおよびWebサーバーの初期化
void initWiFi();
void initWebServer();

// サーバーのクライアント処理（loop内で毎秒実行するもの）
void handleWebRequests();

#endif // WEB_SERVER_H
