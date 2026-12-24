# 交互式 I²C 扫描

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在串口控制台扫描总线并查看器件寄存器。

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

在 `i2c-tools>` 提示符下输入 `i2cdetect`，查看有响应的地址。

## 常见问题

用 `help` 查看命令。运行 `i2cconfig` 切换总线时需同时指定 `--sda` 和 `--scl`。
