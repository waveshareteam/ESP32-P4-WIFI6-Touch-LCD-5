#pragma once

#include "lcd5_display.h"
#include "esp_lv_adapter.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t lcd5_lvgl_start(lv_display_t **display, esp_lcd_panel_handle_t *panel);

#ifdef __cplusplus
}
#endif
