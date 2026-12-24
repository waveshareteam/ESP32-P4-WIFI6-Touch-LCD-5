/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include "lcd5_display.h"
#include "esp_lcd_touch.h"
#include "app_usb.h"
#include "usb_descriptors.h"
#include "esp_log.h"
#if CONFIG_HID_TOUCH_ENABLE
#include "app_touch.h"
#endif
#include "app_lcd.h"

static const char *TAG = "usb_extend_screen";

_Static_assert(USB_EXTEND_SCREEN_H_RES == LCD5_WIDTH, "USB display width must match the LCD5 panel");
_Static_assert(USB_EXTEND_SCREEN_V_RES == LCD5_HEIGHT, "USB display height must match the LCD5 panel");

void app_main(void)
{
    ESP_LOGI(TAG, "USB extend screen example");
    app_usb_init();
    app_lcd_init();
#if CONFIG_HID_TOUCH_ENABLE
    app_touch_init();
#endif
    app_uac_init();
}
