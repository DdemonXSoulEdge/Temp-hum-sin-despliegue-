#include "dht22.h"
#include "esp_log.h"
#include "esp_rom_sys.h"   // Para esp_rom_delay_us()
#include "esp_timer.h"     // Para esp_timer_get_time()

static const char *TAG = "DHT22";
static gpio_num_t dht_gpio;

static int dht22_read_raw(int *humidity, int *temperature) {
    uint8_t data[5] = {0};

    // Condición de inicio
    gpio_set_direction(dht_gpio, GPIO_MODE_OUTPUT);
    gpio_set_level(dht_gpio, 0);
    esp_rom_delay_us(1200);      // Pull-down de inicio
    gpio_set_level(dht_gpio, 1);
    esp_rom_delay_us(30);         // Espera breve
    gpio_set_direction(dht_gpio, GPIO_MODE_INPUT);

    // Espera la respuesta del sensor
    uint32_t start = esp_timer_get_time();
    while (gpio_get_level(dht_gpio) == 1)
        if (esp_timer_get_time() - start > 100) return -1;

    start = esp_timer_get_time();
    while (gpio_get_level(dht_gpio) == 0)
        if (esp_timer_get_time() - start > 100) return -1;

    start = esp_timer_get_time();
    while (gpio_get_level(dht_gpio) == 1)
        if (esp_timer_get_time() - start > 100) return -1;

    // Lectura de 40 bits de datos
    for (int i = 0; i < 40; i++) {
        // Espera la señal alta
        while (gpio_get_level(dht_gpio) == 0);
        uint32_t t = esp_timer_get_time();
        while (gpio_get_level(dht_gpio) == 1);

        // Determinar si el bit es 1 o 0
        if ((esp_timer_get_time() - t) > 50)
            data[i / 8] |= (1 << (7 - (i % 8)));
    }

    // Verificar checksum
    if (data[4] != ((data[0] + data[1] + data[2] + data[3]) & 0xFF))
        return -2;

    *humidity = (data[0] << 8) | data[1];
    *temperature = (data[2] << 8) | data[3];

    return 0;
}

// Inicialización del sensor DHT22
void dht22_init(gpio_num_t gpio) {
    dht_gpio = gpio;
    gpio_set_direction(dht_gpio, GPIO_MODE_OUTPUT);
    gpio_set_level(dht_gpio, 1);
}

// Lectura de temperatura en grados Celsius
int dht22_read(float *temperature, float *humidity) {
    int raw_h = 0, raw_t = 0;

    int res = dht22_read_raw(&raw_h, &raw_t);
    if (res < 0) return res;

    *humidity    = raw_h / 10.0;
    *temperature = raw_t / 10.0;

    return 0;
}

