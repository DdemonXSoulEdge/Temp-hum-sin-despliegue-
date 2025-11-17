#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "dht22.h"

static const char *TAG = "TEST_DHT22";

void app_main(void) {
    ESP_LOGI(TAG, "Inicializando DHT22...");
    dht22_init(GPIO_NUM_4);

    while (1) {
        float temp, hum;

        if (dht22_read(&temp, &hum) == 0) {
            ESP_LOGI(TAG, "Temp: %.1f°C  Hum: %.1f%%", temp, hum);
        } else {
            ESP_LOGE(TAG, "Error leyendo el DHT22");
        }

        vTaskDelay(pdMS_TO_TICKS(2000));  // DHT22 requiere 2 segundos mínimos
    }
}
