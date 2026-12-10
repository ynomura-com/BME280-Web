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

// ===== ネットワーク =====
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
