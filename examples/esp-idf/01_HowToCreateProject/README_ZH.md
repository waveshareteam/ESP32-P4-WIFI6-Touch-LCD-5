# 最小 ESP-IDF 工程

[English](README.md) | [简体中文](README_ZH.md)

## 功能

从空的 `app_main()` 开始创建应用。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

激活 ESP-IDF v6.1.1，在本目录执行以下命令。确认芯片为 rev1.x 时将 `rev3_x` 改为 `rev1_3`，rev3.x 保持默认。

```bash
profile=rev3_x
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## 预期现象

启动日志显示主任务返回。

## 常见问题

应用本身没有输出。可用 [Hello World](../02_HelloWorld/README_ZH.md) 检查串口。
