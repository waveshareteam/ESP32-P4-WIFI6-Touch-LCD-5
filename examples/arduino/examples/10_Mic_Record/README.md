# ES7210 microphone capture

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Capture microphone audio over I²S and calculate peak and RMS levels.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`10_Mic_Record.ino`](10_Mic_Record.ino) and open the serial monitor at 115200 baud.

## Expected Result

The monitor prints `peak`, `rms` and selected PCM samples. Speak near the microphones to see the values change.

## Troubleshooting

The sketch prints measurements over serial and does not save a recording.
