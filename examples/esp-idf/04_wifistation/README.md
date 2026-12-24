# Wi-Fi station via ESP32-C6

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Connect the ESP32-P4 to an access point through the onboard ESP32-C6.

## Hardware Required

- ESP32-P4-WIFI6-Touch-LCD-5 development board
- A 2.4 GHz access point

## How to Run

Use the full image with the larger app partition table on the first flash.

Activate ESP-IDF v6.1.1 and run these commands here. Use `rev1_3` only for confirmed rev1.x silicon and `rev3_x` for rev3.x.

```bash
profile=rev3_x
python -m pip install --upgrade esp-bmgr-assist
IDF_TARGET=esp32p4 idf.py -B "build/$profile" bmgr -b esp32_p4_wifi6_touch_lcd_5
idf.py -B "build/$profile" -D "SDKCONFIG=$PWD/build/$profile/sdkconfig" \
  -D "SDKCONFIG_DEFAULTS=sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.$profile" menuconfig build flash monitor
```

Set the SSID and password under **Example Configuration** before saving.

## Expected Result

The monitor shows the assigned IP address or reports a connection failure after retries.

## Troubleshooting

The log prints credentials. Redact them before sharing and check [host and C6 compatibility](../../../docs/P4_C6_HOSTED_WIFI.md) before changing firmware.
