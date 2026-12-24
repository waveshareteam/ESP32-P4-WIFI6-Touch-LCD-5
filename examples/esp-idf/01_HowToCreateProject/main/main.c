#include <stdio.h>
#include "esp_board_manager.h"

void app_main(void)
{
    // Read the generated board identity without powering up any devices.
    esp_board_info_t board;
    ESP_ERROR_CHECK(esp_board_manager_get_board_info(&board));
    printf("Board: %s\n", board.name);
}
