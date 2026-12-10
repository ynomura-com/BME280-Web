# BME280_Web

ESP32 に BME280 / BMP280 を接続し、**温度・湿度・気圧**を同じネットワーク内の他の PC・スマホのブラウザーから確認できる環境モニターです。推移グラフと CSV 出力にも対応しています。

**対応ボード**

- MH-ET LIVE(ESP32 MiniKit)
- M5Stack ATOM Lite

PlatformIO(VS Code)でビルドします。ボードごとの違いは I2C ピンの設定だけで、`platformio.ini` の環境を選ぶだけで切り替えられます。

## 特長

- 温度・湿度・気圧をリアルタイム表示(2秒ごとに自動更新)
- 推移グラフ(温度・湿度・気圧)。外部ライブラリ不要で、インターネットに出られない LAN 内でも動作
- 表示期間の切り替え(1時間 / 6時間 / 12時間 / 24時間 / すべて)
- 履歴の CSV ダウンロード(日時は日本時間)
- BME280 と BMP280 を自動判別(BMP280 の場合、湿度は N/A)
- I2C アドレス(0x76 / 0x77)を自動検出
- NTP で時刻同期、`esp32-env.local` でのアクセスに対応(mDNS)
- JSON API(`/api`、`/history`)

## 必要なもの

- 対応ボード(上記いずれか)
- BME280 または BMP280 モジュール(I2C 接続)
- VS Code + PlatformIO

ライブラリ(Adafruit BME280 / BMP280 / Unified Sensor)は PlatformIO が自動でインストールします。

## 配線

### MH-ET LIVE

| センサー | MH-ET LIVE |
|----------|------------|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

### M5Stack ATOM Lite

Grove ポートに接続する場合の初期設定です。

| センサー | ATOM Lite |
|----------|-----------|
| SDA | G26(Grove 白) |
| SCL | G32(Grove 黄) |
| GND | GND |
| VCC | **3V3**(底面端子) |

> **注意**: ATOM Lite の Grove ポートの電源ピンは **5V** です。3.3V 専用のセンサー基板(レギュレーターなし)を接続すると故障する恐れがあります。不明な場合は、VCC を底面端子の 3V3 から給電してください。

底面端子の G21(SDA) / G22(SCL) に配線する場合は、`platformio.ini` の `[env:atom-lite]` にある次の2行のコメントを外します。

```ini
-DI2C_SDA_PIN=21
-DI2C_SCL_PIN=22
```

## 使い方

1. このリポジトリをクローンし、VS Code の PlatformIO で開きます。
2. `include/secrets.h.example` を `include/secrets.h` にコピーし、Wi-Fi の SSID とパスワードを書き換えます。`secrets.h` は `.gitignore` に含まれており、GitHub には公開されません。
3. ボードに合わせてビルド・書き込みをします。

   ```bash
   # MH-ET LIVE
   pio run -e mhetlive -t upload

   # M5Stack ATOM Lite
   pio run -e atom-lite -t upload
   ```

4. シリアルモニター(115200bps)に表示される IP アドレス、または `http://esp32-env.local/` にブラウザーでアクセスします。

   ```bash
   pio device monitor
   ```

## 設定

`include/config.h` で設定を変更できます。

| 項目 | 内容 | 初期値 |
|------|------|--------|
| `MDNS_HOST_NAME` | mDNS のホスト名 | `esp32-env` |
| `GMT_OFFSET_SEC` | 時差(秒) | `9 * 3600`(日本時間) |
| `RECORD_INTERVAL_SEC` | 履歴の記録間隔(秒) | `60` |
| `RECORD_HOURS` | 履歴の保持時間(時間) | `24` |

### 履歴の記録間隔と保持期間

記録点数は自動計算され、1点あたり 12 バイトを RAM に保存します。

| 記録間隔 | 保持期間 | 記録点数 | 使用 RAM |
|----------|----------|----------|----------|
| 60秒 | 24時間 | 1440点 | 約17KB(初期値) |
| 300秒 | 7日 | 2016点 | 約24KB |
| 600秒 | 30日 | 4320点 | 約52KB |

記録点数の上限は 5000 点です。超えるとコンパイルエラーになります。

> **注意**: 履歴は RAM に保存されるため、リセットや電源断で消えます。必要なデータは CSV で保存してください。保持期間を過ぎた古いデータは、新しいデータで順に上書きされます。

## エンドポイント

| パス | 内容 |
|------|------|
| `/` | Web ページ(現在値 + グラフ) |
| `/api` | 現在値(JSON) |
| `/history` | 履歴(JSON) |
| `/history.csv` | 履歴(CSV ダウンロード) |

`/api` の例:

```json
{"sensor":"BME280","temperature":24.31,"humidity":45.20,"pressure":1012.80}
```

## トラブルシューティング

- **ビルド時に `include/secrets.h not found` と出る**: `include/secrets.h.example` を `include/secrets.h` にコピーしてください。
- **「センサーが見つかりません」と表示される**: 配線と、モジュールの I2C アドレス(0x76 / 0x77)を確認してください。
- **`.local` で開けない**: Android の一部環境では mDNS が使えません。IP アドレスで直接アクセスしてください。
- **グラフの時刻が「-◯分」表示になる**: NTP 同期に失敗しています。Wi-Fi のインターネット接続を確認してください。
- **温度が少し高めに出る**: 基板の自己発熱の影響があります。ESP32 から離して設置すると改善します。

## ディレクトリ構成

```
BME280_Web/
├── platformio.ini          # ビルド設定(mhetlive / atom-lite)
├── include/
│   ├── config.h            # ピン・間隔などの設定
│   └── secrets.h.example   # Wi-Fi設定のひな形
├── src/
│   └── main.cpp            # 本体
├── LICENSE
└── README.md
```

## ライセンス

[MIT License](LICENSE)
