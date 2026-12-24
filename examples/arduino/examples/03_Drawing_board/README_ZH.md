# GT911 触摸画板

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取多个触摸点并在对应坐标绘制圆点。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`03_Drawing_board.ino`](03_Drawing_board.ino)，以 115200 波特率打开串口监视器。

## 预期现象

手指滑过白色画布时留下蓝色点迹。

## 常见问题

若日志出现 `GT911 unavailable`，程序无法读取触摸输入，画布会保持空白。
