#include "driver/gpio.h"
#include "esp_rom_sys.h"
#define LED_PIN 22
void app_main() {
    // gpio_config_t led;
    // led.mode=GPIO_MODE_OUTPUT;
    // gpio_config(&led);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    while (1)
    {
        gpio_set_level(LED_PIN,0);
        esp_rom_delay_us(1000000);
        gpio_set_level(LED_PIN,1);
        esp_rom_delay_us(1000000);
    }
    
}