# BATONS MK.11 — DIABLO

TankGun + WildRush の合体形態。

<img src="images/main.jpg" width="420" alt="MK.11">

- 資料の日付: 2022-12-18
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 下半身が [TankGun(MK.9)](https://github.com/Hinata-344/BATONS_MK.9_TankGun)、上半身が [WildRush(MK.10)](https://github.com/Hinata-344/BATONS_MK.10_WildRush)
- 装備: 剣(SWORD)
- 2台それぞれのプログラムを書き込んで使う。放送切換系のキーで合体モードを切り替え

## ハードウェア

| 項目 | 内容 |
|---|---|
| 構成 | TankGun + WildRush(各リポジトリ参照) |

## プログラム

- [`firmware/TankGun_for_Diablo/TankGun_for_Diablo.ino`](firmware/TankGun_for_Diablo/TankGun_for_Diablo.ino) — 下半身側
- [`firmware/WildRush_for_Diablo/WildRush_for_Diablo.ino`](firmware/WildRush_for_Diablo/WildRush_for_Diablo.ino) — 上半身側

使用ライブラリ: IRremote, Servo

> IRremote は `decode(&results)` を使う旧API(2.x系の書き方)。新しい版ではそのままコンパイルできない。

Pagesで保管していたコードを `.ino` に書き出したもの。再ビルドは未確認。

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">
<img src="images/05.jpg" width="420">
<img src="images/06.jpg" width="420">

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / **MK.11** / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
