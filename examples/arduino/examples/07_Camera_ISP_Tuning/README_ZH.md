# 摄像头 ISP 调试

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过串口调节增益、曝光、测光目标、翻转和测试图案。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 连接到 CSI 接口的 OV5647 摄像头

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`07_Camera_ISP_Tuning.ino`](07_Camera_ISP_Tuning.ino)，以 115200 波特率打开串口监视器。

## 预期现象

预览时发送 `s` 查看参数，或发送 `g 128` 调节增益。

## 常见问题

每条命令需要以回车或换行结束，参数范围见草图开头的说明。
