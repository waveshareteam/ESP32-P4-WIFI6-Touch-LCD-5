#include "lcd5_lvgl.h"
#include "esp_check.h"

static const char *TAG = "lcd5_lvgl";

esp_err_t lcd5_lvgl_start(lv_display_t **display, esp_lcd_panel_handle_t *panel)
{
    esp_lv_adapter_config_t adapter = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    ESP_RETURN_ON_ERROR(esp_lv_adapter_init(&adapter), TAG, "LVGL init");

    esp_lcd_panel_handle_t lcd;
    esp_lcd_panel_io_handle_t io;
    ESP_RETURN_ON_ERROR(lcd5_panel_init(3, &lcd, &io), TAG, "Panel init");
    esp_lv_adapter_display_config_t config = {
        .panel = lcd,
        .panel_io = io,
        .profile = {
            .interface = ESP_LV_ADAPTER_PANEL_IF_MIPI_DSI,
            .rotation = ESP_LV_ADAPTER_ROTATE_0,
            .hor_res = LCD5_WIDTH,
            .ver_res = LCD5_HEIGHT,
            .buffer_height = 50,
            .use_psram = true,
            .enable_ppa_accel = false,
            .require_double_buffer = false,
        },
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
    };
    lv_display_t *disp = esp_lv_adapter_register_display(&config);
    ESP_RETURN_ON_FALSE(disp, ESP_FAIL, TAG, "Display registration");
    esp_lcd_touch_handle_t touch;
    ESP_RETURN_ON_ERROR(lcd5_touch_init(&touch), TAG, "Touch init");
    esp_lv_adapter_touch_config_t input = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(disp, touch);
    ESP_RETURN_ON_FALSE(esp_lv_adapter_register_touch(&input), ESP_FAIL, TAG, "Touch registration");
    ESP_RETURN_ON_ERROR(esp_lv_adapter_start(), TAG, "LVGL start");
    if (display) {
        *display = disp;
    }
    if (panel) {
        *panel = lcd;
    }
    return lcd5_backlight_on();
}
