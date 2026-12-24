/* SD card and FAT filesystem example.
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

// This example uses SDMMC peripheral to communicate with SD card.

#include <string.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_vfs_fat.h"
#include "esp_vfs.h"
#include "sdmmc_cmd.h"
#include "driver/sdmmc_host.h"
#include "sd_test_io.h"
#include "esp_board_device.h"
#include "dev_fs_fat.h"

#define EXAMPLE_MAX_CHAR_SIZE    64

static const char *TAG = "example";

#ifdef CONFIG_EXAMPLE_DEBUG_PIN_CONNECTIONS
const char* names[] = {"CLK", "CMD", "D0", "D1", "D2", "D3"};
static int pins[6];
#ifdef CONFIG_EXAMPLE_SDMMC_BUS_WIDTH_4
const int pin_count = 6;
#else
const int pin_count = 3;
#endif

#if CONFIG_EXAMPLE_ENABLE_ADC_FEATURE
const int adc_channels[] = {CONFIG_EXAMPLE_ADC_PIN_CLK,
                            CONFIG_EXAMPLE_ADC_PIN_CMD,
                            CONFIG_EXAMPLE_ADC_PIN_D0
                            #ifdef CONFIG_EXAMPLE_SDMMC_BUS_WIDTH_4
                            ,CONFIG_EXAMPLE_ADC_PIN_D1,
                            CONFIG_EXAMPLE_ADC_PIN_D2,
                            CONFIG_EXAMPLE_ADC_PIN_D3
                            #endif
                            };
#endif //CONFIG_EXAMPLE_ENABLE_ADC_FEATURE

pin_configuration_t config = {
    .names = names,
    .pins = pins,
#if CONFIG_EXAMPLE_ENABLE_ADC_FEATURE
    .adc_channels = adc_channels,
#endif
};
#endif //CONFIG_EXAMPLE_DEBUG_PIN_CONNECTIONS

static esp_err_t s_example_write_file(const char *path, char *data)
{
    ESP_LOGI(TAG, "Opening file %s", path);
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        ESP_LOGE(TAG, "Failed to open file for writing");
        return ESP_FAIL;
    }
    fprintf(f, data);
    fclose(f);
    ESP_LOGI(TAG, "File written");

    return ESP_OK;
}

static esp_err_t s_example_read_file(const char *path)
{
    ESP_LOGI(TAG, "Reading file %s", path);
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        ESP_LOGE(TAG, "Failed to open file for reading");
        return ESP_FAIL;
    }
    char line[EXAMPLE_MAX_CHAR_SIZE];
    fgets(line, sizeof(line), f);
    fclose(f);

    // strip newline
    char *pos = strchr(line, '\n');
    if (pos) {
        *pos = '\0';
    }
    ESP_LOGI(TAG, "Read from file: '%s'", line);

    return ESP_OK;
}

void app_main(void)
{
    esp_err_t ret;

    ESP_LOGI(TAG, "Initializing SD card");
    ESP_LOGI(TAG, "Using SDMMC peripheral");
    dev_fs_fat_config_t *board;
    ESP_ERROR_CHECK(esp_board_device_get_config("fs_sdcard", (void **)&board));
    dev_fs_fat_config_t cfg = *board;
    // Keep the standalone SD test on slot 1, unlike MP4 playback on slot 0.
    cfg.frequency = SDMMC_FREQ_DEFAULT;
    cfg.vfs_config.allocation_unit_size = 16 * 1024;
#ifdef CONFIG_EXAMPLE_FORMAT_IF_MOUNT_FAILED
    cfg.vfs_config.format_if_mount_failed = true;
#endif
    dev_fs_fat_sdmmc_sub_config_t *slot = &cfg.sub_cfg.sdmmc;
    slot->slot = SDMMC_HOST_SLOT_1;
    slot->slot_flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;
#if !CONFIG_EXAMPLE_SD_PWR_CTRL_LDO_INTERNAL_IO
    slot->ldo_chan_id = -1;
#elif CONFIG_EXAMPLE_SD_PWR_CTRL_LDO_IO_ID >= 0
    slot->ldo_chan_id = CONFIG_EXAMPLE_SD_PWR_CTRL_LDO_IO_ID;
#endif
    // Explicit wiring overrides are still available for pin diagnostics.
#define OVERRIDE_PIN(pin, value) do { if ((value) >= 0) slot->pins.pin = (value); } while (0)
    OVERRIDE_PIN(clk, CONFIG_EXAMPLE_PIN_CLK);
    OVERRIDE_PIN(cmd, CONFIG_EXAMPLE_PIN_CMD);
    OVERRIDE_PIN(d0, CONFIG_EXAMPLE_PIN_D0);
#ifdef CONFIG_EXAMPLE_SDMMC_BUS_WIDTH_4
    OVERRIDE_PIN(d1, CONFIG_EXAMPLE_PIN_D1);
    OVERRIDE_PIN(d2, CONFIG_EXAMPLE_PIN_D2);
    OVERRIDE_PIN(d3, CONFIG_EXAMPLE_PIN_D3);
#else
    slot->bus_width = 1;
    slot->pins.d1 = slot->pins.d2 = slot->pins.d3 = -1;
#endif
#undef OVERRIDE_PIN
#ifdef CONFIG_EXAMPLE_DEBUG_PIN_CONNECTIONS
    pins[0] = slot->pins.clk;
    pins[1] = slot->pins.cmd;
    pins[2] = slot->pins.d0;
    pins[3] = slot->pins.d1;
    pins[4] = slot->pins.d2;
    pins[5] = slot->pins.d3;
#endif
    ESP_ERROR_CHECK(esp_board_device_override_config("fs_sdcard", &cfg, sizeof(cfg)));
    ESP_LOGI(TAG, "Mounting filesystem");
    ret = esp_board_device_init("fs_sdcard");

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SD card mount failed (%s). Check the card and pull-ups.", esp_err_to_name(ret));
#ifdef CONFIG_EXAMPLE_DEBUG_PIN_CONNECTIONS
        check_sd_card_pins(&config, pin_count);
#endif
        return;
    }
    dev_fs_fat_handle_t *sd;
    ESP_ERROR_CHECK(esp_board_device_get_handle("fs_sdcard", (void **)&sd));
    sdmmc_card_t *card = sd->card;
    ESP_LOGI(TAG, "Filesystem mounted");

    // Card has been initialized, print its properties
    sdmmc_card_print_info(stdout, card);

    // Use POSIX and C standard library functions to work with files:

    // First create a file.
    char file_hello[ESP_VFS_PATH_MAX + sizeof("/hello.txt")];
    snprintf(file_hello, sizeof(file_hello), "%s/hello.txt", sd->mount_point);
    char data[EXAMPLE_MAX_CHAR_SIZE];
    snprintf(data, EXAMPLE_MAX_CHAR_SIZE, "%s %s!\n", "Hello", card->cid.name);
    ret = s_example_write_file(file_hello, data);
    if (ret != ESP_OK) {
        return;
    }

    char file_foo[ESP_VFS_PATH_MAX + sizeof("/foo.txt")];
    snprintf(file_foo, sizeof(file_foo), "%s/foo.txt", sd->mount_point);
    // Check if destination file exists before renaming
    struct stat st;
    if (stat(file_foo, &st) == 0) {
        // Delete it if it exists
        unlink(file_foo);
    }

    // Rename original file
    ESP_LOGI(TAG, "Renaming file %s to %s", file_hello, file_foo);
    if (rename(file_hello, file_foo) != 0) {
        ESP_LOGE(TAG, "Rename failed");
        return;
    }

    ret = s_example_read_file(file_foo);
    if (ret != ESP_OK) {
        return;
    }

    // Format FATFS
#ifdef CONFIG_EXAMPLE_FORMAT_SD_CARD
    ret = esp_vfs_fat_sdcard_format(sd->mount_point, card);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to format FATFS (%s)", esp_err_to_name(ret));
        return;
    }

    if (stat(file_foo, &st) == 0) {
        ESP_LOGI(TAG, "file still exists");
        return;
    } else {
        ESP_LOGI(TAG, "file doesn't exist, formatting done");
    }
#endif // CONFIG_EXAMPLE_FORMAT_SD_CARD

    char file_nihao[ESP_VFS_PATH_MAX + sizeof("/nihao.txt")];
    snprintf(file_nihao, sizeof(file_nihao), "%s/nihao.txt", sd->mount_point);
    memset(data, 0, EXAMPLE_MAX_CHAR_SIZE);
    snprintf(data, EXAMPLE_MAX_CHAR_SIZE, "%s %s!\n", "Nihao", card->cid.name);
    ret = s_example_write_file(file_nihao, data);
    if (ret != ESP_OK) {
        return;
    }

    //Open file for reading
    ret = s_example_read_file(file_nihao);
    if (ret != ESP_OK) {
        return;
    }

    // All done, unmount partition and disable SDMMC peripheral
    ESP_ERROR_CHECK(esp_board_device_deinit("fs_sdcard"));
    ESP_LOGI(TAG, "Card unmounted");
}
