[简体中文](README_ZH.md) · [Repository home](../../README.md)

# Arduino setup

Install Arduino-ESP32 3.3.11 and set the Arduino IDE sketchbook location to this `examples/arduino/` folder. Restart the IDE so it can find [board_config](libraries/board_config/), Arduino_GFX, LVGL 9 and `lv_conf.h` together.

Select **ESP32P4 Dev Module** and set the following options for the chip you have. Confirm the silicon revision before choosing a variant.

| Tools menu | Setting |
| --- | --- |
| Chip Variant | `v3.00 or newer` for rev3.x (build default), `Before v3.00` for confirmed rev1.x |
| PSRAM | Enabled |
| Flash Size | 32MB (256Mb) |
| Partition Scheme | 32M Flash (13MB APP/6.75MB SPIFFS) |

The [build configuration](../../.github/product.json) uses QIO, 80 MHz and the USB-to-UART bridge. Open an [example](examples/) and upload it with the matching variant.

## Peripherals

- The GT911 driver tries both `0x5D` and `0x14` without driving the touch reset or interrupt lines.
- The camera sketches need the OV5647 on the MIPI-CSI connector. The tuning sketch accepts `g`, `e`, `a`, `v`, `h`, `t` and `s` over serial.
- Playback uses the ES8311 and microphone capture uses the ES7210. See the [audio examples](examples/09_Audio_Playback/) and [microphone measurements](examples/10_Mic_Record/).
