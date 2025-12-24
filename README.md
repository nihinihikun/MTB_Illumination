# MTB_Illumination

XIAO ESP32C3 と ESP-NOW を使用して，マウンテンバイク（MTB）のフレームと前後輪を無線同期して発光させるイルミネーションシステムです．
フレーム側を Master，ホイール側を Slave として，回転する車輪に対してワイヤレスで LED の制御を行います．

![](https://storage.googleapis.com/zenn-user-upload/bb2106ded86b-20251225.jpg)

## 特徴

- **完全無線同期**: ESP-NOW を使用し，回転体（ホイール）とフレーム間で低遅延の通信を実現．
- **高耐久設計**: 3D プリンタ製マウントにより，MTB の振動や衝撃に耐える設計．
- **スマホ制御**: Master 機（フレーム）に有線接続したスマホや PC からシリアル通信で発光パターンを制御可能．
- **拡張性**: WS2814 等の LED テープに対応．

## ディレクトリ構成

- `master/`: フレーム側（制御親機）のコード
- `slave/`: ホイール側（制御子機）のコード
- `searchMac/`: ESP32 の MAC アドレス確認用ツール

## 必要ハードウェア

- **マイコン**: Seeed Studio XIAO ESP32C3 x3 (Master x1, Slave x2)
- **LED**: WS2814 RGB LED テープ (または互換性のある NeoPixel 系 LED)
- **電源**: 単 4 電池 x4 本 (各ユニットにつき) + 3.3V/5V レギュレータ構成
- **その他**: 固定用 3D プリント部品，配線材など

詳細な BOM や組み立て方法は[Zenn の記事]([https://zenn.dev/](https://zenn.dev/nihinihikun/articles/68ab5131759ccf))を参照してください．

## 開発環境

- Arduino IDE
- **Board**: ESP32C3 Dev Module (or XIAO ESP32C3)
- **Library**:
  - `Adafruit_NeoPixel`
  - `WiFi` (Standard)
  - `esp_now` (Standard)

## セットアップ手順

本システムは MAC アドレス指定で通信を行うため，以下の手順で書き込みを行ってください．

### 1. MAC アドレスの取得 (`searchMac.ino`)

Slave（前輪・後輪）として使用する XIAO ESP32C3 の MAC アドレスを事前に知る必要があります．

1.  `searchMac.ino` を Slave 用の XIAO に書き込みます．
2.  シリアルモニタを開き（BaudRate: 115200），表示される MAC アドレスをメモします．
    - 例: `10:91:A8:01:D3:98` → コード記載用: `{0x10, 0x91, 0xA8, 0x01, 0xD3, 0x98}`

これを前輪用・後輪用の 2 台分行います．

### 2. Master の書き込み (`master.ino`)

1.  `master.ino` を開きます．
2.  先ほど調べた MAC アドレスを以下の行に反映させます．

```cpp
// スレーブのMACアドレス (環境に合わせて書き換え)
uint8_t slaveOneAddress[] = {0x10, 0x91, 0xA8, 0xxx, 0xxx, 0xxx}; // 前輪のMACアドレス
uint8_t slaveTwoAddress[] = {0x10, 0x91, 0xA8, 0xxx, 0xxx, 0xxx}; // 後輪のMACアドレス
```

# MTB Wireless Illumination System

XIAO ESP32C3 と ESP-NOW を使用して，マウンテンバイク（MTB）のフレームと前後輪を無線同期して発光させるイルミネーションシステムです．
フレーム側を Master，ホイール側を Slave として，回転する車輪に対してワイヤレスで LED の制御を行います．

![](<[https://storage.googleapis.com/zenn-user-upload/bb2106ded86b-20251225.jpg](https://storage.googleapis.com/zenn-user-upload/bb2106ded86b-20251225.jpg)>)

## 特徴

- **完全無線同期**: ESP-NOW を使用し，回転体（ホイール）とフレーム間で低遅延の通信を実現．
- **高耐久設計**: 3D プリンタ製マウントにより，MTB の振動や衝撃に耐える設計．
- **スマホ制御**: Master 機（フレーム）に有線接続したスマホや PC からシリアル通信で発光パターンを制御可能．
- **拡張性**: WS2814 等の LED テープに対応．

## ディレクトリ構成

- `master/`: フレーム側（制御親機）のコード
- `slave/`: ホイール側（制御子機）のコード
- `searchMac/`: ESP32 の MAC アドレス確認用ツール

## 必要ハードウェア

- **マイコン**: Seeed Studio XIAO ESP32C3 x3 (Master x1, Slave x2)
- **LED**: WS2814 RGB LED テープ (または互換性のある NeoPixel 系 LED)
- **電源**: 単 4 電池 x4 本 (各ユニットにつき) + 3.3V/5V レギュレータ構成
- **その他**: 固定用 3D プリント部品，配線材など

詳細な BOM や組み立て方法は[Zenn の記事(公開予定)](https://zenn.dev/)を参照してください．

## 開発環境

- Arduino IDE
- **Board**: ESP32C3 Dev Module (or XIAO ESP32C3)
- **Library**:
  - `Adafruit_NeoPixel`
  - `WiFi` (Standard)
  - `esp_now` (Standard)

## セットアップ手順

本システムは MAC アドレス指定で通信を行うため，以下の手順で書き込みを行ってください．

### 1. MAC アドレスの取得 (`searchMac.ino`)

Slave（前輪・後輪）として使用する XIAO ESP32C3 の MAC アドレスを事前に知る必要があります．

1.  `searchMac.ino` を Slave 用の XIAO に書き込みます．
2.  シリアルモニタを開き（BaudRate: 115200），表示される MAC アドレスをメモします．
    - 例: `10:91:A8:01:D3:98` → コード記載用: `{0x10, 0x91, 0xA8, 0x01, 0xD3, 0x98}`

これを前輪用・後輪用の 2 台分行います．

### 2. Master の書き込み (`master.ino`)

1.  `master.ino` を開きます．
2.  先ほど調べた MAC アドレスを以下の行に反映させます．

```cpp
// スレーブのMACアドレス (環境に合わせて書き換え)
uint8_t slaveOneAddress[] = {0x10, 0x91, 0xA8, 0xxx, 0xxx, 0xxx}; // 前輪のMACアドレス
uint8_t slaveTwoAddress[] = {0x10, 0x91, 0xA8, 0xxx, 0xxx, 0xxx}; // 後輪のMACアドレス
```

3.  Master 用の XIAO に書き込みます．

### 3. Slave の書き込み (`slave.ino`)

1.  `slave.ino` を開きます．
2.  書き込む対象（前輪または後輪）に合わせて，`#define` のコメントアウトを切り替えます．

```cpp
// 前輪に書き込む場合
#define SLAVE_ONE
// #define SLAVE_TWO

// 後輪に書き込む場合
// #define SLAVE_ONE
#define SLAVE_TWO
```

3.  それぞれの XIAO に書き込みます．

## 使い方

1.  全てのユニットの電源を入れます．
2.  Master 機とスマホ（または PC）を USB ケーブルで接続します．
3.  シリアル通信アプリ（USB Serial Terminal など）を使用し，以下のフォーマットでコマンドを送信します．

**コマンド形式:** `target,mode,param`

- `target`: `master`, `slave1` (前輪), `slave2` (後輪)
- `mode`: 発光モード (0: Rainbow, 1: Manual, etc...)
- `param`: 速度や待機時間などのパラメータ

**例:**

- `slave1,0,100` : 前輪を Rainbow モード，速度 100 に設定
- `slave2,1,0` : 後輪を特定モードに設定

## License

MIT License
