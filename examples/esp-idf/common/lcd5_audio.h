#pragma once

#include "esp_codec_dev.h"

esp_err_t lcd5_speaker_init(esp_codec_dev_handle_t *speaker);
esp_err_t lcd5_microphone_init(esp_codec_dev_handle_t *microphone);
