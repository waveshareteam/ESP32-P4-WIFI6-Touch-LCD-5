# 图形化 Wi-Fi 扫描

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过板载 ESP32-C6 扫描附近网络并绘制信道占用图。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`05_GFX_ESPWiFiAnalyzer.ino`](05_GFX_ESPWiFiAnalyzer.ino)，以 115200 波特率打开串口监视器。

## 预期现象

屏幕显示信号强度及每个信道的网络数量。

## 常见问题

若扫描不到接入点，屏幕显示 `no networks found`。
