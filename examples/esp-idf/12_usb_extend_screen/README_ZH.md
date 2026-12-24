# USB 扩展屏

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 USB 接收画面，默认启用 HID 触摸和 USB 音频。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- USB 数据线和运行兼容扩展屏软件的主机

## 怎么运行

默认使用 V1 屏。若屏幕为 V2，在下方 `build` 前加入 `menuconfig`，启用 **Use HX8394 V2 panel timing (65 MHz)**。

激活 ESP-IDF v6.1.1，在本目录执行以下命令。确认芯片为 rev1.x 时将 `rev3_x` 改为 `rev1_3`，rev3.x 保持默认。

```bash
profile=rev3_x
python -m pip install --upgrade esp-bmgr-assist
IDF_TARGET=esp32p4 idf.py -B "build/$profile" bmgr -b esp32_p4_wifi6_touch_lcd_5
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## 预期现象

枚举成功后串口输出 `USB Mount`，主机开始传输后屏幕显示画面。

## 常见问题

主机需连接 USB OTG 接口，仅连接串口无法传输画面。
