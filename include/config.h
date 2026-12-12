// SPDX-License-Identifier: MIT
// BME280_Web 設定ファイル
#pragma once
#include <stdint.h>

// ===== I2C ピン(ボード別の初期値) =====
// platformio.ini の build_flags で -DI2C_SDA_PIN=xx -DI2C_SCL_PIN=xx を指定すると上書きできます
#if defined(BOARD_ATOM_LITE)
  // M5Stack ATOM Lite の Grove ポート
  #ifndef I2C_SDA_PIN
  #define I2C_SDA_PIN 26
  #endif
  #ifndef I2C_SCL_PIN
  #define I2C_SCL_PIN 32
  #endif
#else
  // MH-ET LIVE (ESP32 MiniKit) ほか標準的なESP32
  #ifndef I2C_SDA_PIN
  #define I2C_SDA_PIN 21
  #endif
  #ifndef I2C_SCL_PIN
  #define I2C_SCL_PIN 22
  #endif
#endif

// ===== ネットワーク動作モード =====
//  NET_MODE_STA  : Wi-Fi親機(ルーター)に接続する(接続できるまで待つ)
//  NET_MODE_AP   : 本機がWi-Fi親機(アクセスポイント)になる。ルーターのない場所向け
//  NET_MODE_AUTO : まず親機への接続を試み、時間内に接続できなければ親機モードで起動(初期値)
// platformio.ini の build_flags で -DNET_MODE=NET_MODE_AP のように上書きできます
#define NET_MODE_STA  0
#define NET_MODE_AP   1
#define NET_MODE_AUTO 2
#ifndef NET_MODE
#define NET_MODE NET_MODE_AUTO
#endif

// 親機への接続を待つ時間(NET_MODE_AUTO のとき)
constexpr unsigned long STA_CONNECT_TIMEOUT_MS = 15000;

// 親機モード(アクセスポイント)の設定
// secrets.h で AP_SSID / AP_PASS を定義すると、そちらが優先されます
// パスワードは8文字以上。8文字未満にするとパスワードなし(オープン)になります
#ifndef AP_SSID
#define AP_SSID "BME280-Monitor"
#endif
#ifndef AP_PASS
#define AP_PASS "bme280web"
#endif

// 親機モードのWi-Fiチャネル(1〜13)。周囲の電波と干渉しにくい 1 / 6 / 11 がおすすめ
#ifndef AP_CHANNEL
#define AP_CHANNEL 1
#endif
static_assert(AP_CHANNEL >= 1 && AP_CHANNEL <= 13, "AP_CHANNEL must be between 1 and 13");

// ===== そのほか =====
constexpr const char* MDNS_HOST_NAME = "esp32-env";   // http://esp32-env.local/
constexpr long GMT_OFFSET_SEC = 9 * 3600;             // 日本時間

// ===== 現在値の更新間隔 =====
constexpr unsigned long READ_INTERVAL_MS = 2000;

// ===== 履歴設定 =====
// 記録点数 = RECORD_HOURS * 3600 / RECORD_INTERVAL_SEC (1点 12バイト)
//   60秒 x 24時間  = 1440点 (約17KB)  ← 初期値
//  300秒 x 168時間 = 2016点 (約24KB)  (7日)
//  600秒 x 720時間 = 4320点 (約52KB)  (30日)
constexpr uint32_t RECORD_INTERVAL_SEC = 60;   // 記録間隔(秒)
constexpr uint32_t RECORD_HOURS        = 24;   // 保持時間(時間)
constexpr uint32_t HISTORY_SIZE = RECORD_HOURS * 3600UL / RECORD_INTERVAL_SEC;
static_assert(HISTORY_SIZE >= 2 && HISTORY_SIZE <= 5000,
              "HISTORY_SIZE must be between 2 and 5000");
