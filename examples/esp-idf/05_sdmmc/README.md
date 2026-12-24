# SDMMC file operations

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mount a FAT volume, write and rename files, read them back and unmount the card.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A backed-up FAT microSD card

## How to Run

Activate ESP-IDF v6.1.1 and run these commands here. Use `rev1_3` only for confirmed rev1.x silicon and `rev3_x` for rev3.x.

```bash
profile=rev3_x
python -m pip install --upgrade esp-bmgr-assist
IDF_TARGET=esp32p4 idf.py -B "build/$profile" bmgr -b esp32_p4_wifi6_touch_lcd_5
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## Expected Result

The monitor shows the card details, the `Hello` and `Nihao` greetings, then `Card unmounted`.

## Troubleshooting

The test replaces `hello.txt`, `foo.txt` and `nihao.txt`. The optional format settings erase data.
