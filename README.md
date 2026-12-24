<div align="center">
  <h1>ESP32-P4-WIFI6-Touch-LCD-5</h1>
  <p><strong>ESP32-P4 development board with a 5-inch 720 × 1280 MIPI-DSI touchscreen and Wi-Fi 6</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/releases/latest">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.com/ESP32-P4-WIFI6-Touch-LCD-5/">📖 Documentation</a>
  </p>
  <p><img src="docs/images/ESP32-P4-WIFI6-Touch-LCD-5.jpg" alt="ESP32-P4-WIFI6-Touch-LCD-5 development board" width="500"></p>
</div>

---

## ✨ Overview

The ESP32-P4 drives the portrait display and handles audio and camera input. An onboard ESP32-C6 provides wireless connectivity. The -C model includes an OV5647 camera.

| Feature | Device or interface |
| --- | --- |
| MCU | ESP32-P4NRW32 |
| Memory | 32 MB NOR Flash, 32 MB PSRAM |
| Display | 5-inch 720 × 1280 IPS LCD, two-lane MIPI-DSI, HX8394 |
| Touch | GT911 capacitive touch, up to five points |
| Wireless | ESP32-C6-MINI-1, 2.4 GHz Wi-Fi 6 and Bluetooth LE |
| Audio | ES7210, ES8311, dual microphones and speaker connector |
| Camera and storage | MIPI-CSI, microSD |
| Expansion | USB-to-UART, USB OTG High Speed and 40-pin header |
| Board support | `waveshare/waveshare_boards` 0.4.1 · `esp32_p4_wifi6_touch_lcd_5` |

## 📦 Quick Start

1. Confirm the ESP32-P4 silicon revision. For **rev1.x**, build from source using `rev1_3` or select the Arduino **Before v3.00** variant. The default packages target **rev3.x**.
2. For rev3.x, download a matching `*-combined.zip` from [Releases](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/releases) when available, or follow an example below to build it.
3. Extract the package, run `python -m pip install esptool` and connect the USB-to-UART port.
4. Replace `PORT` with the serial port and run `flash_combined.bat PORT` on Windows or `./flash_combined.sh PORT` on Linux. Reset the board if necessary.

To restore the factory demo, select the `FactoryOnly` file for **V1.3** or **V3.2** in [firmware](firmware/). The newest file is for V1.3.

## 🧪 Examples

### ESP-IDF

LCD-5 and LCD-5-C use the same board. Run `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_5` in the example directory as shown in its README. Only the camera preview needs an OV5647.

| Example | Main feature |
| --- | --- |
| [01_HowToCreateProject](examples/esp-idf/01_HowToCreateProject/) | Minimal ESP-IDF project |
| [02_HelloWorld](examples/esp-idf/02_HelloWorld/) | Chip information and restart |
| [03_i2c_tools](examples/esp-idf/03_i2c_tools/) | Interactive I²C scanner |
| [04_wifistation](examples/esp-idf/04_wifistation/) | Wi-Fi station via ESP32-C6 |
| [05_sdmmc](examples/esp-idf/05_sdmmc/) | SDMMC file operations |
| [06_I2SCodec](examples/esp-idf/06_I2SCodec/) | ES8311 music and echo |
| [07_Displaycolorbar](examples/esp-idf/07_Displaycolorbar/) | Vertical color bars |
| [08_lvgl_demo_v9](examples/esp-idf/08_lvgl_demo_v9/) | LVGL 9 benchmark |
| [09_video_lcd_display](examples/esp-idf/09_video_lcd_display/) | OV5647 camera preview |
| [10_mp4_player](examples/esp-idf/10_mp4_player/) | MP4 playback from microSD |
| [11_esp_brookesia_phone](examples/esp-idf/11_esp_brookesia_phone/) | ESP-Brookesia phone interface |
| [12_usb_extend_screen](examples/esp-idf/12_usb_extend_screen/) | USB extended display |

### Arduino

| Example | Main feature |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/) | Arduino_GFX display test |
| [02_AsciiTable](examples/arduino/examples/02_AsciiTable/) | Character table |
| [03_Drawing_board](examples/arduino/examples/03_Drawing_board/) | GT911 drawing board |
| [04_LVGLV9_Arduino](examples/arduino/examples/04_LVGLV9_Arduino/) | LVGL 9 widgets |
| [05_GFX_ESPWiFiAnalyzer](examples/arduino/examples/05_GFX_ESPWiFiAnalyzer/) | Graphical Wi-Fi scanner |
| [06_Camera_Preview](examples/arduino/examples/06_Camera_Preview/) | Camera preview |
| [07_Camera_ISP_Tuning](examples/arduino/examples/07_Camera_ISP_Tuning/) | Camera ISP tuning |
| [08_SD_Card](examples/arduino/examples/08_SD_Card/) | microSD read and write |
| [09_Audio_Playback](examples/arduino/examples/09_Audio_Playback/) | ES8311 melody playback |
| [10_Mic_Record](examples/arduino/examples/10_Mic_Record/) | ES7210 microphone capture |

See [Arduino IDE settings](examples/arduino/README.md) for the [bundled libraries](examples/arduino/libraries/) and chip variants.

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 12 |
| Arduino-ESP32 | `3.3.11` | 10 |

## 📚 Resources

- [Schematic](hardware/schematic/)
- [Mechanical drawings and 3D model](hardware/mechanical/)
- [Product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm)
- [Wiki](https://docs.waveshare.com/ESP32-P4-WIFI6-Touch-LCD-5/)

## 🤝 Support

- Example or repository problem: [open an issue](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-5/issues/new/choose).
- Product usage, hardware or order questions: [Waveshare support](https://service.waveshare.com/).

## 📄 License

Apache License 2.0. See [LICENSE](LICENSE).
