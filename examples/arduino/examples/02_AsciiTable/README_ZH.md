# 字符表

[English](README.md) | [简体中文](README_ZH.md)

## 功能

绘制带行列编号的字形表。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`02_AsciiTable.ino`](02_AsciiTable.ino)，以 115200 波特率打开串口监视器。

## 预期现象

黑底表格中列号为绿色，行号为蓝色，字符为白色。

## 常见问题

程序只在 `setup()` 中绘制一次，空的 `loop()` 会使画面保持静止。
