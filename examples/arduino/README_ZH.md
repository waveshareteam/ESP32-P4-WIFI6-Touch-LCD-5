[English](README.md) · [仓库主页](../../README_ZH.md)

# Arduino 设置

安装 Arduino-ESP32 3.3.11，将 Arduino IDE 项目文件夹设为当前 `examples/arduino/` 目录。重启 IDE，使其能同时找到 [board_config](libraries/board_config/)、Arduino_GFX、LVGL 9 和 `lv_conf.h`。

选择 **ESP32P4 Dev Module**，确认芯片修订版后设置以下选项。

| 工具菜单 | 设置 |
| --- | --- |
| Chip Variant | rev3.x 选 `v3.00 or newer`（仓库构建默认值），确认是 rev1.x 时选 `Before v3.00` |
| PSRAM | Enabled |
| Flash Size | 32MB (256Mb) |
| Partition Scheme | 32M Flash (13MB APP/6.75MB SPIFFS) |

[构建配置](../../.github/product.json)采用 QIO、80 MHz 和 USB 转串口。选择匹配的芯片配置后，打开[示例](examples/)并上传。

## 外设说明

- GT911 驱动依次尝试 `0x5D` 和 `0x14` 两个地址，未主动驱动触摸复位线和中断线。
- 摄像头示例需要通过 MIPI-CSI 连接 OV5647。调试草图支持串口命令 `g`、`e`、`a`、`v`、`h`、`t` 和 `s`。
- [音频播放](examples/09_Audio_Playback/README_ZH.md)使用 ES8311，[麦克风采集](examples/10_Mic_Record/README_ZH.md)使用 ES7210。
