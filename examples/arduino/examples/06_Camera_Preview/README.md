# Camera preview

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Use ESP_Video to capture RGB565 frames for the LCD.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- An OV5647 camera on the CSI connector

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`06_Camera_Preview.ino`](06_Camera_Preview.ino) and open the serial monitor at 115200 baud.

## Expected Result

A startup message gives way to a live camera preview.

## Troubleshooting

If `Camera init failed` appears, check the OV5647 connection and PSRAM setting.
