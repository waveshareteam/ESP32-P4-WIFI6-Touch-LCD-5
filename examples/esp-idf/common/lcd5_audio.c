#include "lcd5_audio.h"
#include "dev_audio_codec.h"
#include "esp_board_device.h"
#include "esp_board_periph.h"
#include "esp_check.h"

static const char *TAG = "lcd5_audio";

static esp_err_t codec_init(const char *name, esp_codec_dev_handle_t *codec)
{
    dev_audio_codec_handles_t *handles;
    ESP_RETURN_ON_ERROR(esp_board_device_init(name), TAG, "Codec init");
    ESP_RETURN_ON_ERROR(esp_board_device_get_handle(name, (void **)&handles), TAG, "Codec handle");
    *codec = handles->codec_dev;
    return ESP_OK;
}

esp_err_t lcd5_speaker_init(esp_codec_dev_handle_t *speaker)
{
    dev_audio_codec_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("audio_dac", (void **)&defaults), TAG, "DAC config");
    dev_audio_codec_config_t dac = *defaults;
    // Keep the LCD5 speaker gain calibration and the original duplex clock.
    dac.codec_pa_cfg.hw_gain.pa_voltage = 5.0f;
    dac.codec_pa_cfg.hw_gain.codec_dac_voltage = 3.3f;
    ESP_RETURN_ON_ERROR(esp_board_device_override_config("audio_dac", &dac, sizeof(dac)), TAG, "DAC gain");
    ESP_RETURN_ON_ERROR(esp_board_periph_init(dac.i2c_cfg.name), TAG, "Codec control");
    ESP_RETURN_ON_ERROR(esp_board_periph_init(dac.i2s_cfg.name), TAG, "I2S TX");
    ESP_RETURN_ON_ERROR(esp_board_periph_init("i2s_audio_in"), TAG, "I2S RX");
    return codec_init("audio_dac", speaker);
}

esp_err_t lcd5_microphone_init(esp_codec_dev_handle_t *microphone)
{
    return codec_init("audio_adc", microphone);
}
