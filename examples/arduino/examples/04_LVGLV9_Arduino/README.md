# LVGL 9 widgets

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the LVGL widget demo with Arduino_GFX and GT911 input.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`04_LVGLV9_Arduino.ino`](04_LVGLV9_Arduino.ino) and open the serial monitor at 115200 baud.

## Expected Result

The LCD shows interactive widgets that respond to touch.

## Troubleshooting

Use the bundled `lv_conf.h`. The interface still renders if GT911 initialization fails, but touch is unavailable.
