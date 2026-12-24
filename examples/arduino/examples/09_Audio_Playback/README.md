# ES8311 melody playback

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Generate notes and send them to the ES8311 over I²S.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A compatible speaker on the speaker output

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`09_Audio_Playback.ino`](09_Audio_Playback.ino) and open the serial monitor at 115200 baud.

## Expected Result

The speaker repeats the opening of Für Elise with a short pause.

## Troubleshooting

If playback does not start, check for I²S or ES8311 initialization errors in the monitor.
