# Arduino_GFX 显示测试

[English](README.md) | [简体中文](README_ZH.md)

## 功能

检查 DSI 屏幕的纯色显示和文字绘制。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`01_HelloWorld.ino`](01_HelloWorld.ino)，以 115200 波特率打开串口监视器。

## 预期现象

屏幕依次显示红、绿、蓝三色，随后在不同位置显示 `Hello World!`。

## 常见问题

屏幕无显示时检查串口是否输出 `gfx->begin() failed!`。
