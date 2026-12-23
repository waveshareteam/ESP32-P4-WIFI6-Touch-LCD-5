[简体中文](README_ZH.md) ·
[Repository compatibility note](../../../docs/P4_C6_HOSTED_WIFI.md)

# Wi-Fi station through the onboard ESP32-C6

This first-party ESP-IDF example runs on the ESP32-P4 and uses the onboard
ESP32-C6 wireless coprocessor through Espressif hosted components.

For ESP-IDF v6.1.1, before
changing them or the C6 slave image, read the
[host/slave compatibility contract](../../../docs/P4_C6_HOSTED_WIFI.md).

Build both silicon profiles. Hardware validation is still
required for association, traffic, reconnect, and restart behavior.
