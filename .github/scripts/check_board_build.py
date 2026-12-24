"""Check the resolved board and effective settings inside an IDF build."""

import json
import sys
from pathlib import Path

from check_component_contracts import BOARD_COMPONENT, BOARD_NAME, BOARD_VERSION, LEGACY_BSP


def verify(project, description, config, dependencies, profile):
    settings = {
        "rev1_3": (100, 199, 200),
        "rev3_x": (300, 399, 250),
    }
    minimum, maximum, speed = settings[profile]
    v2 = bool(config.get("LCD5_PANEL_V2"))
    expected = {
        "ESP_BOARD_NAME": BOARD_NAME,
        "ESP32P4_REV_MIN_FULL": minimum,
        "ESP32P4_REV_MAX_FULL": maximum,
        "SPIRAM_SPEED": speed,
        "ESPTOOLPY_FLASHSIZE": "32MB",
        "ESP_LCD_HX8394_SKIP_I2C_INIT": True,
        "ESP_LCD_HX8394_DSI_LANE_BITRATE_MBPS": 800 if v2 else 700,
    }
    if project == "09_video_lcd_display":
        expected["CAMERA_OV5647_MIPI_DEFAULT_FMT_RAW8_800X1280_50FPS"] = True
    if v2:
        expected["ESP_LCD_HX8394_PANEL_V2"] = True
    for key, value in expected.items():
        if config.get(key) != value:
            raise ValueError(f"{project}: expected {key}={value}, got {config.get(key)}")
    components = set(description["build_components"])
    required = {"gen_bmgr_codes", "espressif__esp_board_manager", "waveshare__waveshare_boards"}
    if missing := required - components:
        raise ValueError(f"{project}: missing board components {sorted(missing)}")
    if dependencies[BOARD_COMPONENT]["version"] != BOARD_VERSION or LEGACY_BSP in dependencies:
        raise ValueError(f"{project}: expected only {BOARD_COMPONENT} {BOARD_VERSION} for board support")
    uses_lvgl = project in {"08_lvgl_demo_v9", "09_video_lcd_display", "11_esp_brookesia_phone"}
    lvgl = dependencies.get("lvgl/lvgl", {}).get("version")
    if ("lvgl__lvgl" in components) != uses_lvgl or lvgl != ("9.5.0" if uses_lvgl else None):
        raise ValueError(f"{project}: unexpected LVGL resolution {lvgl}")


if __name__ == "__main__":
    # Run inside the ESP-IDF environment where Board Manager installs PyYAML.
    import yaml

    project, build = map(Path, sys.argv[1:3])
    verify(project.resolve().name,
           json.loads((build / "project_description.json").read_text()),
           json.loads((build / "config/sdkconfig.json").read_text()),
           yaml.safe_load((project / "dependencies.lock").read_text())["dependencies"],
           sys.argv[3])
