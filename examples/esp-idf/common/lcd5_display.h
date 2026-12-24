#pragma once

#include "esp_err.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

// The USB descriptor and Brookesia theme require this exact panel geometry.
// Check the selected display against it before using either framebuffer.
#define LCD5_WIDTH  720
#define LCD5_HEIGHT 1280

esp_err_t lcd5_panel_init(unsigned buffers, esp_lcd_panel_handle_t *panel,
                          esp_lcd_panel_io_handle_t *io);
esp_err_t lcd5_backlight_on(void);
esp_err_t lcd5_touch_init(esp_lcd_touch_handle_t *touch);

#ifdef __cplusplus
}
#endif
