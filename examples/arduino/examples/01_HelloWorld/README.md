# Arduino_GFX display test

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Check solid colors and text rendering on the DSI panel.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`01_HelloWorld.ino`](01_HelloWorld.ino) and open the serial monitor at 115200 baud.

## Expected Result

Red, green and blue screens appear in sequence, then `Hello World!` appears at changing positions.

## Troubleshooting

Look for `gfx->begin() failed!` in the serial monitor if the screen stays blank.
