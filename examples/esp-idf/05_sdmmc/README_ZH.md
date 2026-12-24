# SDMMC 文件操作

[English](README.md) | [简体中文](README_ZH.md)

## 功能

挂载 FAT 文件系统，写入、重命名和回读文件，最后卸载存储卡。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-5 开发板
- 已备份的 FAT 格式 microSD 卡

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

串口显示卡信息、`Hello` 和 `Nihao` 问候语，最后输出 `Card unmounted`。

## 常见问题

测试会覆盖 `hello.txt`、`foo.txt` 和 `nihao.txt`。启用格式化选项会清除数据。
