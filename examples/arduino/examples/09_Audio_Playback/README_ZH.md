# ES8311 旋律播放

[English](README.md) | [简体中文](README_ZH.md)

## 功能

生成不同音高的音符并通过 I²S 送至 ES8311。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 连接到扬声器接口的配套喇叭

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`09_Audio_Playback.ino`](09_Audio_Playback.ino)，以 115200 波特率打开串口监视器。

## 预期现象

喇叭重复播放《致爱丽丝》的开头，每轮之间有短暂停顿。

## 常见问题

若未开始播放，请查看串口中的 I²S 或 ES8311 初始化错误。
