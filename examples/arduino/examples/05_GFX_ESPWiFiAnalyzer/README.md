# Graphical Wi-Fi scanner

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Scan nearby wireless networks through the onboard ESP32-C6 and plot channel usage.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board

## How to Run

Set the sketchbook to `examples/arduino/` and follow the [ESP32P4 Dev Module settings](../../README.md) for your chip. Upload [`05_GFX_ESPWiFiAnalyzer.ino`](05_GFX_ESPWiFiAnalyzer.ino) and open the serial monitor at 115200 baud.

## Expected Result

The graph shows signal levels and network counts per channel.

## Troubleshooting

The display shows `no networks found` when a scan returns no access points.
