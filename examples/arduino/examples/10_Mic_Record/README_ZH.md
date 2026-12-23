# ES7210 麦克风采集

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 I²S 采集麦克风音频，计算峰值和均方根值。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`10_Mic_Record.ino`](10_Mic_Record.ino)，以 115200 波特率打开串口监视器。

## 预期现象

串口输出 `peak`、`rms` 和部分 PCM 样本。对着麦克风说话可观察数值变化。

## 常见问题

草图通过串口输出测量值，不会保存录音文件。
