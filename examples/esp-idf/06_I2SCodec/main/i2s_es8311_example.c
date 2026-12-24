/*
 * SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "driver/gpio.h"
#include "esp_system.h"
#include "esp_check.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "periph_gpio.h"
#include "periph_i2s.h"
#include "dev_audio_codec.h"
#include "esp_codec_dev.h"
#include "esp_codec_dev_defaults.h"
#include "example_config.h"

static const char *TAG = "i2s_es8311";
static const char err_reason[][30] = {"input param is invalid",
                                      "operation timeout"
                                     };
static i2s_chan_handle_t tx_handle = NULL;
static i2s_chan_handle_t rx_handle = NULL;

/* Import music file as buffer */
#if CONFIG_EXAMPLE_MODE_MUSIC
extern const uint8_t music_pcm_start[] asm("_binary_canon_pcm_start");
extern const uint8_t music_pcm_end[]   asm("_binary_canon_pcm_end");
#endif

// This demo uses ES8311 for both playback and analog microphone input.
// The board's separate ES7210 is used by the USB audio demo instead.
static esp_err_t configure_channel(const char *name, i2s_chan_handle_t *handle)
{
    periph_i2s_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(name, (void **)&defaults), TAG, "I2S config");
    periph_i2s_config_t channel = *defaults;
    channel.port = I2S_NUM_0;
    channel.i2s_cfg.std.clk_cfg = (i2s_std_clk_config_t)I2S_STD_CLK_DEFAULT_CONFIG(EXAMPLE_SAMPLE_RATE);
    channel.i2s_cfg.std.clk_cfg.mclk_multiple = EXAMPLE_MCLK_MULTIPLE;
    channel.i2s_cfg.std.slot_cfg = (i2s_std_slot_config_t)I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(
        I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config(name, &channel, sizeof(channel)), TAG, "I2S override");
    return esp_board_periph_ref_handle(name, (void **)handle);
}

static esp_err_t i2s_driver_init(void)
{
    // Raise PA before enabling the duplex clock, as in the original demo.
    periph_gpio_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("gpio_pa_control", (void **)&defaults), TAG, "PA config");
    periph_gpio_config_t pa = *defaults;
    pa.default_level = 1;
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config("gpio_pa_control", &pa, sizeof(pa)), TAG, "PA override");
    ESP_RETURN_ON_ERROR(esp_board_periph_init("gpio_pa_control"), TAG, "PA init");
    ESP_RETURN_ON_ERROR(configure_channel("i2s_audio_out", &tx_handle), TAG, "I2S TX");
    return configure_channel("i2s_audio_in", &rx_handle);
}

static esp_err_t es8311_codec_init(void)
{
    dev_audio_codec_config_t *dac;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("audio_dac", (void **)&dac), TAG, "ES8311 config");
    i2c_master_bus_config_t *defaults;
    const char *bus_name = dac->i2c_cfg.name;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(bus_name, (void **)&defaults), TAG, "I2C config");
    i2c_master_bus_config_t bus = *defaults;
    bus.i2c_port = I2C_NUM_0;
    bus.flags.enable_internal_pullup = true;
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config(bus_name, &bus, sizeof(bus)), TAG, "I2C override");

    audio_codec_i2c_cfg_t i2c = {
        .addr = dac->i2c_cfg.address,
        .clock_speed_hz = dac->i2c_cfg.frequency,
    };
    ESP_RETURN_ON_ERROR(esp_board_periph_ref_handle(bus_name, &i2c.bus_handle), TAG, "I2C init");
    audio_codec_i2s_cfg_t i2s = {
        .port = I2S_NUM_0,
        .tx_handle = tx_handle,
        .rx_handle = rx_handle,
    };
    // The generated DAC device has no capture channel. Bind its codec to
    // both managed channels and leave PA ownership with gpio_pa_control.
    es8311_codec_cfg_t codec = {
        .ctrl_if = audio_codec_new_i2c_ctrl(&i2c),
        .sys_cfg = dac->codec_sys_cfg,
        .adc_cfg = dac->codec_adc_cfg,
        .dac_cfg = dac->codec_dac_cfg,
        .pa_cfg = {.pa_pin = -1},
    };
    ESP_RETURN_ON_FALSE(codec.ctrl_if, ESP_FAIL, TAG, "I2C control failed");
    esp_codec_dev_cfg_t cfg = {
        .dev_type = ESP_CODEC_DEV_TYPE_IN_OUT,
        .data_if = audio_codec_new_i2s_data(&i2s),
        .codec_if = es8311_codec_new(&codec),
    };
    ESP_RETURN_ON_FALSE(cfg.data_if && cfg.codec_if, ESP_FAIL, TAG, "ES8311 interfaces failed");
    esp_codec_dev_handle_t dev = esp_codec_dev_new(&cfg);
    ESP_RETURN_ON_FALSE(dev, ESP_FAIL, TAG, "ES8311 device failed");
    esp_codec_dev_sample_info_t format = {
        .sample_rate = EXAMPLE_SAMPLE_RATE,
        .bits_per_sample = 16,
        .channel = 2,
        .mclk_multiple = EXAMPLE_MCLK_MULTIPLE,
    };
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(dev, &format), TAG, "ES8311 open");
    // Keep the original linear register scale instead of a new volume curve.
    int volume = EXAMPLE_VOICE_VOLUME ? EXAMPLE_VOICE_VOLUME * 256 / 100 - 1 : 0;
    ESP_RETURN_ON_ERROR(esp_codec_dev_write_reg(dev, 0x32, volume), TAG, "DAC volume");
#if CONFIG_EXAMPLE_MODE_ECHO
    ESP_RETURN_ON_ERROR(esp_codec_dev_set_in_gain(dev, EXAMPLE_MIC_GAIN * 6.0f), TAG, "MIC gain");
#endif
    return ESP_OK;
}

#if CONFIG_EXAMPLE_MODE_MUSIC
static void i2s_music(void *args)
{
    esp_err_t ret = ESP_OK;
    size_t bytes_write = 0;
    uint8_t *data_ptr = (uint8_t *)music_pcm_start;

    /* (Optional) Disable TX channel and preload the data before enabling the TX channel,
     * so that the valid data can be transmitted immediately */
    ESP_ERROR_CHECK(i2s_channel_disable(tx_handle));
    ESP_ERROR_CHECK(i2s_channel_preload_data(tx_handle, data_ptr, music_pcm_end - data_ptr, &bytes_write));
    data_ptr += bytes_write;  // Move forward the data pointer

    /* Enable the TX channel */
    ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));
    while (1) {
        /* Write music to earphone */
        ret = i2s_channel_write(tx_handle, data_ptr, music_pcm_end - data_ptr, &bytes_write, portMAX_DELAY);
        if (ret != ESP_OK) {
            /* Since we set timeout to 'portMAX_DELAY' in 'i2s_channel_write'
               so you won't reach here unless you set other timeout value,
               if timeout detected, it means write operation failed. */
            ESP_LOGE(TAG, "[music] i2s write failed, %s", err_reason[ret == ESP_ERR_TIMEOUT]);
            abort();
        }
        if (bytes_write > 0) {
            ESP_LOGI(TAG, "[music] i2s music played, %d bytes are written.", bytes_write);
        } else {
            ESP_LOGE(TAG, "[music] i2s music play failed.");
            abort();
        }
        data_ptr = (uint8_t *)music_pcm_start;
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    vTaskDelete(NULL);
}

#else
static void i2s_echo(void *args)
{
    int *mic_data = malloc(EXAMPLE_RECV_BUF_SIZE);
    if (!mic_data) {
        ESP_LOGE(TAG, "[echo] No memory for read data buffer");
        abort();
    }
    esp_err_t ret = ESP_OK;
    size_t bytes_read = 0;
    size_t bytes_write = 0;
    ESP_LOGI(TAG, "[echo] Echo start");

    while (1) {
        memset(mic_data, 0, EXAMPLE_RECV_BUF_SIZE);
        /* Read sample data from mic */
        ret = i2s_channel_read(rx_handle, mic_data, EXAMPLE_RECV_BUF_SIZE, &bytes_read, 1000);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "[echo] i2s read failed, %s", err_reason[ret == ESP_ERR_TIMEOUT]);
            abort();
        }
        /* Write sample data to earphone */
        ret = i2s_channel_write(tx_handle, mic_data, EXAMPLE_RECV_BUF_SIZE, &bytes_write, 1000);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "[echo] i2s write failed, %s", err_reason[ret == ESP_ERR_TIMEOUT]);
            abort();
        }
        if (bytes_read != bytes_write) {
            ESP_LOGW(TAG, "[echo] %d bytes read but only %d bytes are written", bytes_read, bytes_write);
        }
    }
    vTaskDelete(NULL);
}
#endif

void app_main(void)
{
    printf("i2s es8311 codec example start\n-----------------------------\n");
    /* Initialize i2s peripheral */
    if (i2s_driver_init() != ESP_OK) {
        ESP_LOGE(TAG, "i2s driver init failed");
        abort();
    } else {
        ESP_LOGI(TAG, "i2s driver init success");
    }
    

    /* Initialize i2c peripheral and config es8311 codec by i2c */
    if (es8311_codec_init() != ESP_OK) {
        ESP_LOGE(TAG, "es8311 codec init failed");
        abort();
    } else {
        ESP_LOGI(TAG, "es8311 codec init success");
    }
#if CONFIG_EXAMPLE_MODE_MUSIC
    /* Play a piece of music in music mode */
    xTaskCreate(i2s_music, "i2s_music", 4096, NULL, 5, NULL);
#else
    /* Echo the sound from MIC in echo mode */
    xTaskCreate(i2s_echo, "i2s_echo", 8192, NULL, 5, NULL);
#endif
}
