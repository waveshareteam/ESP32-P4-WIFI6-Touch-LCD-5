# 最小 ESP-IDF 工程

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用最小工程读取所选板名，无需启动任何外设。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

## 怎么运行

激活 ESP-IDF v6.1.1，在本目录执行以下命令。确认芯片为 rev1.x 时将 `rev3_x` 改为 `rev1_3`，rev3.x 保持默认。

```bash
profile=rev3_x
python -m pip install --upgrade esp-bmgr-assist
IDF_TARGET=esp32p4 idf.py -B "build/$profile" bmgr -b esp32_p4_wifi6_touch_lcd_5
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## 预期现象

串口输出 `Board: esp32_p4_wifi6_touch_lcd_5`，随后主任务返回。

## 常见问题

此示例不会点亮屏幕。可用 [Hello World](../02_HelloWorld/README_ZH.md) 检查串口。
