/**
 * @file main.c
 * @author your name (santy.sedoff@gmail.com)
 * @brief primeras pruebas Ad9833
 * @version 0.1
 * @date 2025-10-05
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "math.h"
#include "ad9833.h"

#define LED_PIN 22
#define MOSI_PIN 23 //pin DAT del modulo
#define SCK_PIN 18 //pin CLK del modulo


spi_device_handle_t spi_handler;



spi_bus_config_t spi = {
    .mosi_io_num = MOSI_PIN,
    .miso_io_num = -1,
    .sclk_io_num = SCK_PIN,
    .quadwp_io_num = -1,
    .quadhd_io_num = -1,
};

/**
 * @brief Inicializa los pines del ESP32
 * 
 */
void config_gpio(void){
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(CS_AD9833,GPIO_MODE_OUTPUT);
    gpio_pullup_en(MOSI_PIN);
    gpio_set_level(CS_AD9833,1); //asegura que el modulo arranque apagado
}

/**
 * @brief Inicializa la configuración del SPI
 * 
 */
void spi_config(void){
    esp_err_t ret = spi_bus_initialize(VSPI_HOST, &spi, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
    printf("Error inicializando bus SPI: %d\n", ret);
    }
    
}


void app_main() {
    config_gpio();
    spi_config();
    ad9833_init(&spi_handler);
    ad9833_reset(&spi_handler);
    while (1)
    {
        gpio_set_level(LED_PIN,0);
        esp_rom_delay_us(1000000);
        gpio_set_level(LED_PIN,1);
        esp_rom_delay_us(1000000);
        ad9833_set_frequency(1000000,WAVE_SINE,&spi_handler);
    }
}