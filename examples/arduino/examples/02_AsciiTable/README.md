# Character table

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Draw a grid of font glyphs with row and column numbers.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`02_AsciiTable.ino`](02_AsciiTable.ino) and open the serial monitor at 115200 baud.

## Expected Result

The grid has green column numbers, blue row numbers and white glyphs on black.

## Troubleshooting

The sketch draws once in `setup()`. The empty `loop()` leaves the image in place.
