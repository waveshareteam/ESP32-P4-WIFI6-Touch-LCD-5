# USB extended display

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receive display frames over USB and provide HID touch and USB audio by default.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A USB data cable and a host with compatible display software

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

The console reports `USB Mount` on enumeration. After the host starts streaming, frames appear on the LCD.

## Troubleshooting

Connect the host to the USB OTG port. A serial connection alone cannot carry the display stream.
