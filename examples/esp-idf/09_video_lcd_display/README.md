# OV5647 camera preview

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Capture frames over MIPI-CSI and show them on the LCD.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- An OV5647 camera on the CSI connector, included with the -C model

## How to Run

For a V2 panel, insert `menuconfig` before `build` and enable **Use HX8394 V2 panel timing (65 MHz)**. V1 is the default.

Activate ESP-IDF v6.1.1 and run these commands here. Use `rev1_3` only for confirmed rev1.x silicon and `rev3_x` for rev3.x.

```bash
profile=rev3_x
python -m pip install --upgrade esp-bmgr-assist
IDF_TARGET=esp32p4 idf.py -B "build/$profile" bmgr -b esp32_p4_wifi6_touch_lcd_5
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## Expected Result

The monitor reports the capture dimensions and `Video Stream Start` while the LCD shows the live image.

## Troubleshooting

The sensor defaults to portrait RAW8 at 800 × 1280. Check the connected sensor if initialization fails.
