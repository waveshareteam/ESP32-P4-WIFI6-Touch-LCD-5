# LVGL 9 控件

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 Arduino_GFX 和 GT911 运行 LVGL 控件演示。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`04_LVGLV9_Arduino.ino`](04_LVGLV9_Arduino.ino)，以 115200 波特率打开串口监视器。

## 预期现象

屏幕显示可触摸操作的控件。

## 常见问题

请使用随附的 `lv_conf.h`。GT911 初始化失败时界面仍能显示，但无法触控。
