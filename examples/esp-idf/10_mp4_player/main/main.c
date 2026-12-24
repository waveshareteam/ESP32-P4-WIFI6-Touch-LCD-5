/*
 * SPDX-FileCopyrightText: 2023-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <inttypes.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_memory_utils.h"
#include "esp_private/esp_cache_private.h"
#include "esp_codec_dev.h"
#include "driver/gpio.h"
#include "lcd5_display.h"
#include "lcd5_audio.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_board_device.h"
#include "dev_fs_fat.h"
#include "esp_vfs.h"
#include "app_stream_adapter.h"
#include "sdkconfig.h"

static const char *TAG = "main";

#define DISPLAY_BUFFER_SIZE (LCD5_WIDTH * LCD5_HEIGHT * 2)

#define MP4_BUFFER_COUNT 2

static esp_lcd_panel_handle_t lcd_panel;
static char media_path[sizeof(CONFIG_MP4_FILENAME) + ESP_VFS_PATH_MAX + 1];
static void *lcd_buffer[MP4_BUFFER_COUNT];
static SemaphoreHandle_t trans_sem = NULL;
static app_stream_adapter_handle_t stream_adapter;
static esp_codec_dev_handle_t g_audio_dev = NULL;  // Global audio device handle

static void play_media_file(const char *filename);

static bool flush_dpi_panel_ready_callback(esp_lcd_panel_handle_t panel_io, esp_lcd_dpi_panel_event_data_t *edata, void *user_ctx)
{
    BaseType_t taskAwake = pdFALSE;

    if (trans_sem) {
        xSemaphoreGiveFromISR(trans_sem, &taskAwake);
    }

    return false;
}

static esp_err_t display_decoded_frame(uint8_t *buffer, uint32_t buffer_size,
                                       uint32_t width, uint32_t height,
                                       uint32_t buffer_index, void *user_data)
{
    // user_data can be used to pass context information such as LCD handle or display state
    esp_lcd_panel_draw_bitmap(lcd_panel, 0, 0, width, height, buffer);
    xSemaphoreTake(trans_sem, 0);
    xSemaphoreTake(trans_sem, portMAX_DELAY);

    return ESP_OK;
}

void app_main()
{
    ESP_LOGI(TAG, "Starting LCD5 MP4 Player application");

    // Initialize display
    esp_err_t ret = lcd5_panel_init(MP4_BUFFER_COUNT, &lcd_panel, NULL);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize display: %s", esp_err_to_name(ret));
        return;
    }
    ESP_ERROR_CHECK(lcd5_backlight_on());

    // esp_lcd_panel_mirror(lcd_panel, true, true);

    trans_sem = xSemaphoreCreateBinary();
    esp_lcd_dpi_panel_event_callbacks_t callbacks = {
        .on_refresh_done = flush_dpi_panel_ready_callback,
    };
    esp_lcd_dpi_panel_register_event_callbacks(lcd_panel, &callbacks, NULL);

    ESP_ERROR_CHECK(esp_lcd_dpi_panel_get_frame_buffer(lcd_panel, MP4_BUFFER_COUNT, &lcd_buffer[0], &lcd_buffer[1]));

    ret = esp_board_device_init("fs_sdcard");
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to mount SD card");
        return;
    }

    dev_fs_fat_handle_t *sd;
    ESP_ERROR_CHECK(esp_board_device_get_handle("fs_sdcard", (void **)&sd));
    snprintf(media_path, sizeof(media_path), "%s/%s", sd->mount_point, CONFIG_MP4_FILENAME);

    // Initialize audio codec
    ESP_LOGI(TAG, "Initializing audio codec...");
    esp_codec_dev_handle_t audio_dev = NULL;
    if (lcd5_speaker_init(&audio_dev) != ESP_OK) {
        ESP_LOGW(TAG, "Failed to initialize audio codec, continuing without audio");
        g_audio_dev = NULL;
    } else {
        ESP_LOGI(TAG, "Audio codec initialized successfully");
        esp_codec_dev_set_out_vol(audio_dev, 80);
        g_audio_dev = audio_dev;
    }

    // Initialize stream adapter with unified configuration
    ESP_LOGI(TAG, "Initializing stream adapter...");

    // User data can be any context information needed by the callback
    void *custom_user_data = NULL;  // Can be any struct pointer or data

    app_stream_adapter_config_t adapter_config = {
        .frame_cb = display_decoded_frame,
        .user_data = custom_user_data,
        .decode_buffers = lcd_buffer,
        .buffer_count = MP4_BUFFER_COUNT,
        .buffer_size = DISPLAY_BUFFER_SIZE,
        .audio_dev = audio_dev,
        .jpeg_config = APP_STREAM_JPEG_CONFIG_DEFAULT_RGB565()
    };

    ret = app_stream_adapter_init(&adapter_config, &stream_adapter);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize stream adapter: %d", ret);
        if (audio_dev) {
            esp_codec_dev_close(audio_dev);
        }
        return;
    }

    const char *format_str = (adapter_config.jpeg_config.output_format == APP_STREAM_JPEG_OUTPUT_RGB888) ? "RGB888" : "RGB565";
    ESP_LOGI(TAG, "Stream adapter initialized with %s format%s", format_str,
             audio_dev ? " and audio support" : "");

    FILE *fp = fopen(media_path, "rb");
    if (fp) {
        fclose(fp);

        app_stream_adapter_set_file(stream_adapter, media_path, g_audio_dev != NULL);
        play_media_file(media_path);
    } else {
        ESP_LOGW(TAG, "MP4 file not found: %s", media_path);
    }
}

static void play_media_file(const char *filename)
{
    ESP_LOGI(TAG, "Starting loop playback of %s", filename);

    // Get stream info once
    uint32_t width, height, fps, duration;
    esp_err_t ret = app_stream_adapter_get_info(stream_adapter, &width, &height, &fps, &duration);
    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "Media info: %"PRIu32"x%"PRIu32", %"PRIu32" fps, duration: %"PRIu32" ms",
                 width, height, fps, duration);
    }

    uint32_t loop_count = 0;

    // Continuous playback loop
    while (1) {
        ESP_LOGI(TAG, "Starting playback loop #%" PRIu32, ++loop_count);

        // Start playback
        ret = app_stream_adapter_start(stream_adapter);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "Failed to start playback: %d", ret);
            break;
        }

        // Monitor playback with improved detection
        uint32_t stable_count = 0;
        uint32_t last_frames = 0;

        while (1) {
            app_stream_stats_t stats;
            ret = app_stream_adapter_get_stats(stream_adapter, &stats);

            if (ret == ESP_OK) {
                if (stats.frames_processed == last_frames) {
                    stable_count++;
                    // If frame count hasn't changed for 3 consecutive checks, assume end
                    if (stable_count >= 3) {
                        ESP_LOGI(TAG, "Playback loop #%" PRIu32 " finished (%" PRIu32 " frames), restarting...",
                                 loop_count, stats.frames_processed);
                        break;
                    }
                } else {
                    stable_count = 0;
                    last_frames = stats.frames_processed;
                }
            } else {
                ESP_LOGW(TAG, "Error getting stats, assuming playback ended");
                break;
            }

            vTaskDelay(pdMS_TO_TICKS(500)); // Check every 500ms
        }

        // Stop and reset for next loop
        app_stream_adapter_stop(stream_adapter);
        vTaskDelay(pdMS_TO_TICKS(200)); // Brief pause
        app_stream_adapter_set_file(stream_adapter, filename, g_audio_dev != NULL);
    }
}
