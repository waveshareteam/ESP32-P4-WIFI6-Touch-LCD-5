# 摄像头预览

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 ESP_Video 采集 RGB565 图像并送至屏幕。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 连接到 CSI 接口的 OV5647 摄像头

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`06_Camera_Preview.ino`](06_Camera_Preview.ino)，以 115200 波特率打开串口监视器。

## 预期现象

启动提示消失后，屏幕显示实时预览。

## 常见问题

出现 `Camera init failed` 时检查 OV5647 连接和 PSRAM 设置。
