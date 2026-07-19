# ATS_EX Custom Firmware for ATS-20

[English](#english) | [日本語](#日本語)

This repository is a custom development fork of
[goshante/ats20_ats_ex](https://github.com/goshante/ats20_ats_ex), firmware for
ATS-20 receivers based on Arduino Nano and the Si473x DSP receiver.

The original feature description, flashing instructions, user manual, settings
reference, hardware notes, and images remain available in the
[upstream README](https://github.com/goshante/ats20_ats_ex/blob/master/README.md).
This README documents only the differences and development plans for this fork.

---

# English

## Project status

This fork starts from upstream ATS_EX v1.18 and is currently identified as
v1.19. Development focuses on safer operation, reproducible builds, freeing
flash space, and adding fixed frequency presets with station-name display.

The ATmega328P has 30,720 bytes of usable program storage, so every feature is
built and measured against that limit.

## Changes from upstream

### Reliability fixes

- Corrected invalid button callback usage and removed uninitialized callback
  paths.
- Made RDS text handling null-safe and prevented stale RDS pointers. The code is
  retained, although RDS is disabled in the current build.
- Sequenced multi-byte EEPROM reads to avoid undefined expression ordering.
- Made encoder interrupt state volatile and consumed it atomically in the main
  loop.
- Removed an erroneous RDS configuration change from BFO calibration.
- Validated persisted EEPROM values before using them as band, mode, step,
  bandwidth, frequency, or settings indices.
- Removed firmware-side compiler warnings and corrected string constness,
  duplicate default arguments, fallthrough documentation, and initialization
  issues.

### Build and capacity changes

- Added a reproducible Arduino CLI build script with fixed board and library
  versions.
- Recorded the unmodified upstream build in [BASELINE.md](BASELINE.md).
- Disabled RDS to recover flash space for new features.
- Replaced the custom 14x24 frequency font with the standard 8x16 font.
- Increased the EEPROM application version to 119 so an incompatible saved
  layout is safely reinitialized after upgrading.

## Features added by this fork

### Fixed frequency presets

- FM and AM presets are compiled into flash from
  [`ATS_EX/presets.h`](ATS_EX/presets.h).
- A station name is shown on the bottom display line when band, mode, and
  frequency exactly match a preset.
- The battery indicator remains visible beside the station name.
- S-meter and active BAND/STEP adjustments take priority over the station name.
- Preset data stays in program memory and does not consume SRAM.

Preset selection controls:

- Hold the encoder button to open preset selection.
- Rotate the encoder to browse without tuning immediately.
- Press the encoder button to tune to the selected preset.
- Hold the encoder button again to cancel.
- Other buttons are ignored while preset selection is open.

See [PRESETS.md](PRESETS.md) for the data format and editing instructions.

## Planned work

- Verify the preset UI, encoder long-press behavior, station-name redraw, AM/FM
  switching, EEPROM persistence, and existing controls on real hardware.
- Validate and refine the regional station list in `ATS_EX/presets.h`.
- Continue flash-size optimization while retaining a safe reserve.
- Consider a second preset phase with receiver-side registration, deletion, and
  EEPROM storage. Station-name editing on the receiver is not yet designed.
- Add a firmware-only elapsed-time sleep timer that powers down the receiver,
  display, and controller as far as practical without a hardware power cut
  ([#16](https://github.com/keach/ats20_ats_ex/issues/16)).
- Investigate scheduled power on/off using a DS3231 RTC and a MOSFET load switch
  or power-latch circuit
  ([#17](https://github.com/keach/ats20_ats_ex/issues/17)).
- After the sleep timer is available, enter a safe low-power state when the
  battery falls below the calibrated low-voltage threshold, display `BATT LOW`
  at startup, and block reception until the battery reaches a stable recovery
  voltage ([#18](https://github.com/keach/ats20_ats_ex/issues/18)).

## Build

The supported build path uses Arduino CLI, not PlatformIO:

```sh
./scripts/build.sh
```

Reference environment:

- Arduino Nano, ATmega328P (Old Bootloader)
- Arduino AVR Boards 1.8.6
- PU2CLR SI4735 2.1.8
- Tiny4kOLED 2.3.0
- TinyOLED-Fonts 1.2.0

See [BUILDING.md](BUILDING.md) for setup details and path overrides.

## Repository relationship

- `upstream`: original repository used to obtain upstream updates.
- `origin`: this custom fork.
- `master`: tracks `upstream/master`.
- `custom/main`: integration branch for this fork.
- Feature and fix branches are retained for review and comparison.

---

# 日本語

## プロジェクトの状態

このフォークはupstreamのATS_EX v1.18を起点とし、現在の識別バージョンは
v1.19です。安全性の改善、再現可能なビルド、Flash容量の確保、固定周波数
プリセットと放送局名表示の追加を目的として開発しています。

ATmega328Pで利用できるプログラム領域は30,720 bytesのため、機能追加ごとに
ビルド容量を計測します。

オリジナルの機能説明、書き込み手順、操作マニュアル、設定項目、ハードウェア
改造方法、画面画像については
[upstream README](https://github.com/goshante/ats20_ats_ex/blob/master/README.md)
を参照してください。このREADMEでは、このフォーク固有の差分だけを説明します。

## upstreamから修正した内容

### 信頼性の修正

- ボタンコールバックの不正な使用と未初期化経路を修正しました。
- RDS文字列のNULL処理と古いポインターの保持を修正しました。現在のビルドでは
  RDSを無効化していますが、条件付きコードは残しています。
- EEPROMの複数バイト読み込みを順序が確定した処理へ修正しました。
- エンコーダー割り込み状態を`volatile`化し、メインループで原子的に取得するよう
  修正しました。
- BFO校正時にRDS設定を誤って変更していた処理を削除しました。
- EEPROMから復元したバンド、モード、ステップ、帯域幅、周波数、設定値を検証し、
  不正値による配列範囲外参照を防止しました。
- 文字列のconst化、既定引数の重複、フォールスルー、未初期化など、ファームウェア
  側のコンパイラ警告を解消しました。

### ビルドと容量の変更

- ボードと依存ライブラリのバージョンを固定したArduino CLIビルドスクリプトを
  追加しました。
- 未変更upstreamのビルド結果を[BASELINE.md](BASELINE.md)に記録しました。
- 新機能用のFlash容量を確保するためRDSを無効化しました。
- 周波数表示を独自14x24フォントから標準8x16フォントへ変更しました。
- 保存形式が異なる旧EEPROMデータを誤読しないよう、アプリケーションバージョンを
  119へ更新しました。

## このフォークで追加した機能

### 固定周波数プリセット

- FM/AMプリセットを[`ATS_EX/presets.h`](ATS_EX/presets.h)からFlashへ組み込みます。
- バンド、モード、周波数が完全一致すると、画面下段に放送局名を表示します。
- 局名表示中も右端の電池残量表示を維持します。
- SメーターおよびBAND/STEP調整中の表示を局名より優先します。
- プリセットデータはプログラム領域に置かれ、SRAMを消費しません。

プリセットの操作方法：

- エンコーダーボタン長押し：プリセット選択を開く
- エンコーダー回転：すぐに選局せず候補を移動
- エンコーダーボタン短押し：選択したプリセットへ選局
- エンコーダーボタン再長押し：キャンセル
- プリセット選択中は他のボタンを無効化

データ形式と編集方法は[PRESETS.md](PRESETS.md)を参照してください。

## これから追加・改善する予定の内容

- 実機でプリセット画面、エンコーダー長押し、局名再描画、AM/FM切り替え、EEPROM
  保存、既存ボタン操作の回帰確認を行います。
- `ATS_EX/presets.h`の地域別放送局データを検証・調整します。
- 安全な空き容量を維持しながら、Flash使用量を引き続き最適化します。
- 第2段階として、本体上でのプリセット登録・削除・EEPROM保存を検討します。
  本体上での局名編集方法は未設計です。
- ハードウェアで給電を遮断せず、受信機、画面、コントローラーを可能な範囲で
  低消費電力状態へ移行する経過時間式スリープタイマーを追加します
  ([#16](https://github.com/keach/ats20_ats_ex/issues/16))。
- DS3231 RTCとMOSFETロードスイッチまたは電源ラッチ回路を使った、指定時刻での
  電源ON/OFFを調査・設計します
  ([#17](https://github.com/keach/ats20_ats_ex/issues/17))。
- スリープタイマーの実装後、校正済みの低電圧閾値を下回った場合に安全な
  低消費電力状態へ移行し、起動時に`BATT LOW`を表示して、安定した復帰電圧へ
  回復するまで受信を禁止する機能を追加します
  ([#18](https://github.com/keach/ats20_ats_ex/issues/18))。

## ビルド方法

このプロジェクトの標準ビルドはPlatformIOではなくArduino CLIを使用します。

```sh
./scripts/build.sh
```

基準環境：

- Arduino Nano、ATmega328P（Old Bootloader）
- Arduino AVR Boards 1.8.6
- PU2CLR SI4735 2.1.8
- Tiny4kOLED 2.3.0
- TinyOLED-Fonts 1.2.0

環境構築とパス指定の詳細は[BUILDING.md](BUILDING.md)を参照してください。

## リポジトリの関係

- `upstream`：更新取得元となるオリジナルリポジトリ
- `origin`：このカスタムフォーク
- `master`：`upstream/master`を追跡
- `custom/main`：このフォークの統合ブランチ
- 機能・修正ブランチ：差分確認とレビューのため保持
