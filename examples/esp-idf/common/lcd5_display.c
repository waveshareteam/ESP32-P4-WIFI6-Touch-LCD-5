#include "lcd5_display.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "dev_ledc_ctrl.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "esp_check.h"
#include "periph_ledc.h"

static const char *TAG = "lcd5";

esp_err_t lcd5_panel_init(unsigned buffers, esp_lcd_panel_handle_t *panel,
                          esp_lcd_panel_io_handle_t *io)
{
    dev_display_lcd_config_t *cfg;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("display_lcd", (void **)&cfg), TAG, "LCD config");
    ESP_RETURN_ON_FALSE(cfg->lcd_width == LCD5_WIDTH && cfg->lcd_height == LCD5_HEIGHT &&
                        cfg->frame_format == DEV_DISPLAY_LCD_FRAME_FORMAT_RGB565_LE,
                        ESP_ERR_INVALID_ARG, TAG, "Expected the 720 x 1280 LCD5 RGB565 panel");

    // MP4 uses two buffers. Never change the read-only generated descriptor.
    if (buffers != cfg->sub_cfg.dsi.dpi_config.num_fbs) {
        dev_display_lcd_config_t custom = *cfg;
        custom.sub_cfg.dsi.dpi_config.num_fbs = buffers;
        ESP_RETURN_ON_ERROR(esp_board_device_override_config("display_lcd", &custom, sizeof(custom)),
                            TAG, "LCD buffers");
    }
    // The generated LEDC device starts at zero. Leave the panel dark until
    // the caller has finished bringing up the panel or LVGL and touch.
    ESP_RETURN_ON_ERROR(esp_board_device_init("lcd_brightness"), TAG, "Backlight init");
    ESP_RETURN_ON_ERROR(esp_board_device_init("display_lcd"), TAG, "LCD init");
    dev_display_lcd_handles_t *lcd;
    ESP_RETURN_ON_ERROR(esp_board_device_get_handle("display_lcd", (void **)&lcd), TAG, "LCD handle");
    *panel = lcd->panel_handle;
    if (io) {
        *io = lcd->io_handle;
    }
    return ESP_OK;
}

esp_err_t lcd5_backlight_on(void)
{
    periph_ledc_handle_t *ledc;
    periph_ledc_config_t *cfg;
    ESP_RETURN_ON_ERROR(esp_board_device_get_handle("lcd_brightness", (void **)&ledc), TAG, "Backlight");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("ledc_backlight", (void **)&cfg), TAG, "LEDC config");
    uint32_t duty = (1U << cfg->duty_resolution) - 1;
    ESP_RETURN_ON_ERROR(ledc_set_duty(ledc->speed_mode, ledc->channel, duty), TAG, "Set duty");
    return ledc_update_duty(ledc->speed_mode, ledc->channel);
}

esp_err_t lcd5_touch_init(esp_lcd_touch_handle_t *touch)
{
    dev_lcd_touch_handles_t *handles;
    ESP_RETURN_ON_ERROR(esp_board_device_init("lcd_touch"), TAG, "Touch init");
    ESP_RETURN_ON_ERROR(esp_board_device_get_handle("lcd_touch", (void **)&handles), TAG, "Touch handle");
    *touch = handles->touch_handle;
    return ESP_OK;
}
