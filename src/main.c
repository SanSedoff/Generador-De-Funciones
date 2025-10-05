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

#define LED_PIN 22
#define CS_AD9833 19 //pin FNC del modulo
#define MOSI_PIN 23 //pin DAT del modulo
#define SCK_PIN 18 //pin CLK del modulo

#define WAVE_SINE     0x2000
#define WAVE_SQUARE   0x2028
#define WAVE_TRIANGLE 0x2002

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

/**
 * @brief Inicializa la comunicación SPI del ad9833
 * @param void
 */
void ad9833_init(void) {
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1000000,       // 1 MHz
        .mode = 2,                       // El AD9833 usa CPOL=1, CPHA=0 (modo 2)
        .spics_io_num = CS_AD9833,       // El ESP-IDF maneja el CS automáticamente
        .queue_size = 1,                 // Número de transacciones en cola
    };

    esp_err_t ret = spi_bus_add_device(VSPI_HOST, &devcfg, &spi_handler);
    if (ret != ESP_OK) {
        printf("Error agregando dispositivo SPI: %d\n", ret);
    }
}

/**
 * @brief Escribe datos en el registro del ad9833
 * 
 * @param data 
 * @param len 
 * @return true 
 * @return false 
 */
bool ad9833_write(uint8_t *data, size_t len){
    spi_transaction_t tx = {
        .length = len * 8,
        .tx_buffer = data,
    };
    esp_err_t ret = spi_device_polling_transmit(spi_handler, &tx);
    if (ret != ESP_OK) {
        printf("SPI TX error: %d\n", ret);
        return false;
    }
    esp_rom_delay_us(10);
    return true;
}
/**
 * @brief Resetea el Ad9833
 * 
 * @return int 
 */
int ad9833_reset(void){
    uint8_t reset[2]={0x01,0x00};
    ad9833_write(reset,2);
    esp_rom_delay_us(10000);
    return 1;
}

/**
 * @brief Setea la frecuencia y la forma de onda de la salida del Ad9833
 * 
 * @param frequency 
 * @param waveform 
 * @return int 
 */
int ad9833_set_frequency(long int frequency, int16_t waveform){
    long int FreqWord = (frequency * pow(2, 28)) / 25.0E6;
    int16_t MSB = (int16_t)((FreqWord & 0xFFFC000) >> 14);
    int16_t LSB = (int16_t)(FreqWord & 0x3FFF);
    LSB |= 0x4000; // FREQ0 write
    MSB |= 0x4000; // FREQ0 write

    uint8_t data_to_send[2];

    // 1️⃣ Reset + B28 = 1 (habilita escritura doble)
    data_to_send[0] = 0x21; // 0x2100 => RESET=1, B28=1
    data_to_send[1] = 0x00;
    ad9833_write(data_to_send, 2);

    // 2️⃣ Enviar LSB y MSB (FREQ0)
    data_to_send[0] = (uint8_t)(LSB >> 8);
    data_to_send[1] = (uint8_t)(LSB & 0xFF);
    ad9833_write(data_to_send, 2);

    data_to_send[0] = (uint8_t)(MSB >> 8);
    data_to_send[1] = (uint8_t)(MSB & 0xFF);
    ad9833_write(data_to_send, 2);

    // 3️⃣ Salir del reset y seleccionar forma de onda
    data_to_send[0] = (uint8_t)(waveform >> 8);
    data_to_send[1] = (uint8_t)(waveform & 0xFF);
    ad9833_write(data_to_send, 2);

    return 1;
}

void app_main() {
    config_gpio();
    spi_config();
    ad9833_init();
    ad9833_reset();
    while (1)
    {
        gpio_set_level(LED_PIN,0);
        esp_rom_delay_us(1000000);
        gpio_set_level(LED_PIN,1);
        esp_rom_delay_us(1000000);
        ad9833_set_frequency(1000000,WAVE_SINE);
    }
}