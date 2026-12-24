# microSD read and write

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mount a card, write a test file and list the root directory.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A backed-up FAT32 microSD card

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`08_SD_Card.ino`](08_SD_Card.ino) and open the serial monitor at 115200 baud.

## Expected Result

The monitor shows capacity, the contents of `/hello_lcd5.txt` and a directory listing.

## Troubleshooting

The sketch overwrites the test file. If mounting fails, check that the card uses FAT32.
