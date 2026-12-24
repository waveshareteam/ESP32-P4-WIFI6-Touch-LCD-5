# ES8311 music and echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play the embedded `canon.pcm` over I²S or select echo mode under **Example Configuration** in menuconfig.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A compatible speaker connected to the speaker output

## How to Run

Use the full image with the larger app partition table on the first flash.

Activate ESP-IDF v6.1.1 and run these commands here. Use `rev1_3` only for confirmed rev1.x silicon and `rev3_x` for rev3.x.

```bash
profile=rev3_x
python -m pip install --upgrade esp-bmgr-assist
IDF_TARGET=esp32p4 idf.py -B "build/$profile" bmgr -b esp32_p4_wifi6_touch_lcd_5
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## Expected Result

Music mode plays a repeating clip and reports the byte count. Echo mode plays back captured audio.

## Troubleshooting

Echo uses the ES8311 analog input on I²S0. The separate ES7210 microphone capture path belongs to the USB audio example.
