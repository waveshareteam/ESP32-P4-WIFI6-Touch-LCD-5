# GT911 drawing board

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Read multiple touch points and draw a dot at each position.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`03_Drawing_board.ino`](03_Drawing_board.ino) and open the serial monitor at 115200 baud.

## Expected Result

Drag a finger across the white canvas to leave a trail of blue dots.

## Troubleshooting

If the log reports `GT911 unavailable`, the canvas stays blank because the sketch has no touch input.
