# Minimal ESP-IDF project

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Build a project with an empty `app_main()` as a starting point.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Activate ESP-IDF v6.1.1 and run these commands here. Use `rev1_3` only for confirmed rev1.x silicon and `rev3_x` for rev3.x.

```bash
profile=rev3_x
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.$profile" build flash monitor
```

## Expected Result

The boot log ends with the main task returning.

## Troubleshooting

The application prints nothing. Use [Hello World](../02_HelloWorld/) to test serial output.
