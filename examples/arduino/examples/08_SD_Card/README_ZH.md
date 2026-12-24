# microSD 读写

[English](README.md) | [简体中文](README_ZH.md)

## 功能

挂载存储卡，写入测试文件并列出根目录。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 已备份的 FAT32 格式 microSD 卡

## 怎么运行

将 Arduino 项目文件夹设为 `examples/arduino/`，按芯片修订版选择 [ESP32P4 Dev Module 设置](../../README_ZH.md)。上传 [`08_SD_Card.ino`](08_SD_Card.ino)，以 115200 波特率打开串口监视器。

## 预期现象

串口显示容量、`/hello_lcd5.txt` 的内容和根目录文件列表。

## 常见问题

草图会覆盖测试文件。挂载失败时请检查卡是否为 FAT32 格式。
