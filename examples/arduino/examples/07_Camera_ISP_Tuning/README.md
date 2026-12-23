# Camera ISP tuning

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Change gain, exposure, metering target, orientation and the test pattern from the serial monitor.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- An OV5647 camera on the CSI connector

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`07_Camera_ISP_Tuning.ino`](07_Camera_ISP_Tuning.ino) and open the serial monitor at 115200 baud.

## Expected Result

Send `s` to read the current settings or `g 128` to change gain during preview.

## Troubleshooting

End each command with a carriage return or newline. See the sketch header for valid ranges.
