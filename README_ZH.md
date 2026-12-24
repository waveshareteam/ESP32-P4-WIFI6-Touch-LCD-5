<div align="center">
  <h1>ESP32-P4-WIFI6-Touch-LCD-5</h1>
  <p><strong>配备 5 英寸 720 × 1280 MIPI-DSI 触摸屏和 Wi-Fi 6 的 ESP32-P4 开发板</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/releases/latest">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.net/ESP32-P4-WIFI6-Touch-LCD-5/">📖 文档</a>
  </p>
  <p><img src="docs/images/ESP32-P4-WIFI6-Touch-LCD-5.jpg" alt="ESP32-P4-WIFI6-Touch-LCD-5 开发板" width="500"></p>
</div>

---

## ✨ 概述

ESP32-P4 负责竖屏显示、音频处理和摄像头采集，板载 ESP32-C6 提供无线连接。-C 款随附 OV5647 摄像头。

| 功能 | 器件或接口 |
| --- | --- |
| 主控 | ESP32-P4NRW32 |
| 存储器 | 32 MB NOR Flash、32 MB PSRAM |
| 显示 | 5 英寸 720 × 1280 IPS 液晶屏，双通道 MIPI-DSI，HX8394 |
| 触摸 | GT911 电容触摸，支持五点触控 |
| 无线 | ESP32-C6-MINI-1，2.4 GHz Wi-Fi 6 和低功耗蓝牙 |
| 音频 | ES7210、ES8311、双麦克风及喇叭接口 |
| 摄像头与存储 | MIPI-CSI、microSD |
| 扩展 | USB 转串口、USB OTG 高速接口及 40 针扩展排针 |
| 板级支持 | `waveshare/waveshare_boards` 0.4.1 · `esp32_p4_wifi6_touch_lcd_5` |

## 📦 快速开始

1. 确认 ESP32-P4 芯片修订版。**rev1.x** 请用 `rev1_3` 配置从源码构建，Arduino 选择 **Before v3.00**。默认示例包适用于 **rev3.x**。
2. rev3.x 可在 [Releases](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/releases) 下载已发布的 `*-combined.zip`。若暂无对应包，可按下方示例说明自行构建。
3. 解压固件包，执行 `python -m pip install esptool`，连接开发板的 USB 转串口接口。
4. 将 `PORT` 换成实际串口。Windows 运行 `flash_combined.bat PORT`，Linux 运行 `./flash_combined.sh PORT`，完成后按需复位。

恢复出厂演示时，请在 [firmware](firmware/) 目录下载与 **V1.3** 或 **V3.2** 匹配的 `FactoryOnly` 文件。日期最新的文件适用于 V1.3。

## 🧪 示例

### ESP-IDF

LCD-5 与 LCD-5-C 使用同一整板定义。按各示例说明在工程目录运行 `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_5`。只有摄像头预览示例需要 OV5647。

| 示例 | 主要功能 |
| --- | --- |
| [01_HowToCreateProject](examples/esp-idf/01_HowToCreateProject/README_ZH.md) | 最小 ESP-IDF 工程 |
| [02_HelloWorld](examples/esp-idf/02_HelloWorld/README_ZH.md) | 芯片信息与重启 |
| [03_i2c_tools](examples/esp-idf/03_i2c_tools/README_ZH.md) | 交互式 I²C 扫描 |
| [04_wifistation](examples/esp-idf/04_wifistation/README_ZH.md) | 通过 ESP32-C6 连接 Wi-Fi |
| [05_sdmmc](examples/esp-idf/05_sdmmc/README_ZH.md) | SDMMC 文件操作 |
| [06_I2SCodec](examples/esp-idf/06_I2SCodec/README_ZH.md) | ES8311 音乐与回声 |
| [07_Displaycolorbar](examples/esp-idf/07_Displaycolorbar/README_ZH.md) | 竖向彩条 |
| [08_lvgl_demo_v9](examples/esp-idf/08_lvgl_demo_v9/README_ZH.md) | LVGL 9 性能测试 |
| [09_video_lcd_display](examples/esp-idf/09_video_lcd_display/README_ZH.md) | OV5647 摄像头预览 |
| [10_mp4_player](examples/esp-idf/10_mp4_player/README_ZH.md) | 从 microSD 卡播放 MP4 |
| [11_esp_brookesia_phone](examples/esp-idf/11_esp_brookesia_phone/README_ZH.md) | ESP-Brookesia 手机界面 |
| [12_usb_extend_screen](examples/esp-idf/12_usb_extend_screen/README_ZH.md) | USB 扩展屏 |

### Arduino

| 示例 | 主要功能 |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/README_ZH.md) | Arduino_GFX 显示测试 |
| [02_AsciiTable](examples/arduino/examples/02_AsciiTable/README_ZH.md) | 字符表 |
| [03_Drawing_board](examples/arduino/examples/03_Drawing_board/README_ZH.md) | GT911 触摸画板 |
| [04_LVGLV9_Arduino](examples/arduino/examples/04_LVGLV9_Arduino/README_ZH.md) | LVGL 9 控件 |
| [05_GFX_ESPWiFiAnalyzer](examples/arduino/examples/05_GFX_ESPWiFiAnalyzer/README_ZH.md) | 图形化 Wi-Fi 扫描 |
| [06_Camera_Preview](examples/arduino/examples/06_Camera_Preview/README_ZH.md) | 摄像头预览 |
| [07_Camera_ISP_Tuning](examples/arduino/examples/07_Camera_ISP_Tuning/README_ZH.md) | 摄像头 ISP 调试 |
| [08_SD_Card](examples/arduino/examples/08_SD_Card/README_ZH.md) | microSD 读写 |
| [09_Audio_Playback](examples/arduino/examples/09_Audio_Playback/README_ZH.md) | ES8311 旋律播放 |
| [10_Mic_Record](examples/arduino/examples/10_Mic_Record/README_ZH.md) | ES7210 麦克风采集 |

参见 [Arduino IDE 设置](examples/arduino/README_ZH.md)，了解[随附库](examples/arduino/libraries/)的使用方法和芯片选项。

## 🛠️ 开发环境

| 开发框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 12 |
| Arduino-ESP32 | `3.3.11` | 10 |

## 📚 资料

- [原理图](hardware/schematic/)
- [机械资料（尺寸图和 3D 模型）](hardware/mechanical/)
- [产品页](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm)
- [Wiki](https://docs.waveshare.net/ESP32-P4-WIFI6-Touch-LCD-5/)

## 🤝 支持

- 产品使用、硬件或订单问题：[微雪技术支持](https://docs.waveshare.net/ESP32-P4-WIFI6-Touch-LCD-5/Technical-Support/)。

## 📄 许可证

Apache License 2.0，详见 [LICENSE](LICENSE)。
