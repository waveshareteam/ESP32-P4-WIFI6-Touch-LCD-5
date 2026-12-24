# LVGL 9 性能测试

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在液晶屏上运行 LVGL 9 性能测试。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板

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

屏幕依次展示各个测试场景。

## 常见问题

默认只运行 `lv_demo_benchmark()`，控件和音乐演示的调用已被注释。
