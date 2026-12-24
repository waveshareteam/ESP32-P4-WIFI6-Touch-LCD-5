import unittest

from check_board_build import verify


class BoardBuildTests(unittest.TestCase):
    def setUp(self):
        self.description = {"build_components": [
            "gen_bmgr_codes", "espressif__esp_board_manager", "waveshare__waveshare_boards"
        ]}
        self.config = {
            "ESP_BOARD_NAME": "esp32_p4_wifi6_touch_lcd_5",
            "ESP32P4_REV_MIN_FULL": 100, "ESP32P4_REV_MAX_FULL": 199, "SPIRAM_SPEED": 200,
            "ESPTOOLPY_FLASHSIZE": "32MB", "ESP_LCD_HX8394_SKIP_I2C_INIT": True,
            "ESP_LCD_HX8394_DSI_LANE_BITRATE_MBPS": 700,
        }
        self.deps = {"waveshare/waveshare_boards": {"version": "0.4.1"}}

    def check(self, project="07_Displaycolorbar"):
        verify(project, self.description, self.config, self.deps, "rev1_3")

    def test_direct_panel_without_lvgl(self):
        self.check()

    def test_v2_needs_driver_timing_and_lane_rate(self):
        self.config["LCD5_PANEL_V2"] = True
        with self.assertRaisesRegex(ValueError, "BITRATE"):
            self.check()
        self.config["ESP_LCD_HX8394_DSI_LANE_BITRATE_MBPS"] = 800
        with self.assertRaisesRegex(ValueError, "PANEL_V2"):
            self.check()
        self.config["ESP_LCD_HX8394_PANEL_V2"] = True
        self.check()

    def test_revision_defaults_must_not_override_profile(self):
        self.config["SPIRAM_SPEED"] = 250
        with self.assertRaisesRegex(ValueError, "SPIRAM_SPEED"):
            self.check()

    def test_board_code_must_be_built(self):
        self.description["build_components"].remove("gen_bmgr_codes")
        with self.assertRaisesRegex(ValueError, "gen_bmgr_codes"):
            self.check()

    def test_wrong_board_release(self):
        self.deps["waveshare/waveshare_boards"]["version"] = "0.4.0"
        with self.assertRaisesRegex(ValueError, "0.4.1"):
            self.check()

    def test_camera_requires_portrait_mode_and_lvgl9(self):
        project = "09_video_lcd_display"
        with self.assertRaisesRegex(ValueError, "OV5647"):
            self.check(project)
        self.config["CAMERA_OV5647_MIPI_DEFAULT_FMT_RAW8_800X1280_50FPS"] = True
        self.description["build_components"].append("lvgl__lvgl")
        self.deps["lvgl/lvgl"] = {"version": "8.4.0"}
        with self.assertRaisesRegex(ValueError, "LVGL"):
            self.check(project)
        self.deps["lvgl/lvgl"]["version"] = "9.5.0"
        self.check(project)


if __name__ == "__main__":
    unittest.main()
