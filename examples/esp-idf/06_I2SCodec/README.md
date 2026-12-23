# ES8311 music and echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play the embedded `canon.pcm` over I²S or select echo mode under **Example Configuration** in menuconfig.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A compatible speaker connected to the speaker output

## How to Run

Activate ESP-IDF v6.1.1 and run these commands here. Use `rev1_3` only for confirmed rev1.x silicon and `rev3_x` for rev3.x.

```bash
profile=rev3_x
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## Expected Result

Music mode plays a repeating clip and reports the byte count. Echo mode plays back captured audio.

## Troubleshooting

Check the codec initialization log and the selected mode if the speaker is silent.
