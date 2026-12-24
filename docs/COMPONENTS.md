[简体中文](COMPONENTS_ZH.md) · [Documentation index](README.md)

# Component ownership and dependency policy

Directories named `components` are classified by behavior and ownership before
any migration decision. Their location alone does not make them removable.

## Retained local surfaces

| Surface | Classification | Why it remains local |
| --- | --- | --- |
| `sd_card` in 05_sdmmc | Example test support | Performs board-specific SD pin, pull-up, voltage, and crosstalk checks |
| `bsp_extra` in 08 and 12 | Product board glue | Composes board audio, file iteration, playback, and recording behavior |
| `esp_extractor` in 10 | Precompiled media adapter | Carries a target-specific static library and format registration; replacement requires ABI, source, and license evidence |
| `brookesia_app_squareline_demo` | Product demo feature | Implements the checked-in Brookesia application rather than reusable board support |
| `brookesia_core` | Embedded upstream integration | Uses the release/v0.6 architecture with repository compatibility changes |

The two `bsp_extra` copies are candidates for a future deduplication, but only
after their call sites and USB/audio behavior are proven equivalent.

## Board Manager

All 12 ESP-IDF projects pin [waveshare/waveshare_boards 0.4.1](https://components.espressif.com/components/waveshare/waveshare_boards/versions/0.4.1).
The [LCD-5 definition](https://github.com/waveshareteam/waveshare_boards/tree/v0.4.1/boards/esp32_p4_wifi6_touch_lcd_5) covers both kits.
The -C kit includes the OV5647. Only 09 starts the camera, sharing the display PHY supply and the touch bus.

The HX8394 V1 panel uses RGB565, 720 × 1280 at 58 MHz and two DSI lanes at 700 Mbit/s each.
For a confirmed V2 panel, enable `LCD5_PANEL_V2` in menuconfig to select the original 65 MHz timing and 800 Mbit/s per lane. Panel version is independent of the chip revision and camera kit.
The PHY clock source remains zero for revision-aware selection. The board disables the standalone HX8394 I²C sequence.
The application enables the backlight after panel initialization. The GT911 driver probes 0x5D then 0x14, with no reset or interrupt GPIO.

| Examples | Application settings |
| --- | --- |
| 01–02 | Read the generated board identity without initializing unused devices. |
| 03–04 | The I²C console keeps its reconfigurable port 0. The station checks the ESP-Hosted SDIO link against the board before connecting. |
| 05 | SDMMC slot 1, 20 MHz, internal pull-ups, 16 KiB allocation units. The diagnostic settings can override board pins. |
| 06 | ES8311 duplex on I²S0, 16 kHz stereo, 16 bits, 384× MCLK and I²C0 with pull-ups. |
| 07, 12 | Direct panel access with three buffers. USB also uses GT911 HID and the ES8311/ES7210 audio pair. |
| 08, 09, 11 | LVGL 9.5.0, triple buffering and GT911 input. |
| 10 | Two buffers, SDMMC slot 0, high speed and 64 KiB allocation units. A speaker initialization failure leaves video available. |

## ESP32-P4 revision defaults

All 12 first-party example defaults target ESP32-P4 rev3.x silicon with the
`CONFIG_ESP32P4_REV_MIN_300` symbol and 250 MHz PSRAM. The USB extended-screen
ESP32-P4 overlay carries the same default. The explicit `rev1_3` profile remains
available for rev1.x compatibility with 200 MHz PSRAM; CI builds and publishes
both profiles, and the firmware flasher selects the matching profile after its
read-only silicon probe.

## Brookesia dependency contract

The checked-in Brookesia core identifies itself as release/v0.6 integration.
It uses esp-boost 0.6.0 on ESP-IDF v6.1.1. LVGL remains fixed at 9.5.0 because the repository's ESP-IDF 6
compatibility changes target that version.

The legacy AI framework is intentionally hidden and disabled because its
dependency stack is not included in this product integration. Re-enabling it
requires an explicit Brookesia architecture upgrade and a successful complete
IDF matrix; it is not a menuconfig-only change.

## MP4 audio codec boundary

The MP4 example fixes `espressif/esp_audio_codec` at 2.5.0. Version 2.6.0 and
later require ESP32-P4 revision 3 or newer, while the explicit `rev1_3` profile
retains rev1.x support. Changing this pin requires hardware-revision evidence
and a successful complete IDF matrix.

## Review rules

- Do not edit embedded upstream documentation or license files as product-local translations.
- Component manifests intended for Registry publication must depend only on already published Registry versions; do not ship temporary Git or path dependencies.
- Treat source-level initialization selection and successful CI as compile evidence only; require HIL for display behavior.
- Keep version-range rationale and its revisit condition beside the manifest.
