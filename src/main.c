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
#include <string.h>
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "math.h"
#include "ad9833.h"
// #include "ssd1306.h"
//#include "font8x8_basic.h"
#include "font8x8_horizontal.h"
#include "esp_adc/adc_oneshot.h"
#include "ssd1306_pro.h"
#include "driver/i2c_master.h"
#include "string.h"


#define LED_PIN 10
#define MOSI_PIN 23 //pin DAT del modulo
#define SCK_PIN 18 //pin CLK del modulo
#define I2C_MASTER_SDA_IO 21
#define I2C_MASTER_SCL_IO 22
#define I2C_MASTER_RESET_IO -1
#define YPIN 34
#define XPIN 35
#define SW_PIN 15
spi_device_handle_t spi_handler;
ssd1306_t dev;
adc_oneshot_unit_handle_t adc1_handle;

typedef enum{
    SELECT_WAVEFORM,
    SELECT_FREQ,
    SELECT_STEP,
    SELECT_SWEEP,
}menu_options_t;

// Arrays convertidos a formato BMP completo (Header + Info + ColorTable + Data con padding)
// Tamaño total: 126 bytes cada uno.
const uint8_t sine_wave_bmp[] = {
    0x42, 0x4D, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00, // Header
    0x28, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00, // Info Header
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, // Color Table
    // Data (Bottom-up, padded to 4 bytes)
    0xFF, 0xF7, 0xFF, 0xFF, 0xFF, 0xEB, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xBE, 0xFF, 0xFF,
    0xFF, 0xBE, 0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0x7F, 0x7F, 0xFF, 0xFF,
    0x7F, 0xFF, 0xFF, 0xFF, 0xBE, 0xFF, 0xFF, 0xFF, 0xBE, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF,
    0xDD, 0xFF, 0xFF, 0xFF, 0xEB, 0xFF, 0xFF, 0xFF, 0xF7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

const uint8_t triangular_bmp[] = {
    0x42, 0x4D, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00,
    0x28, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
    // Data
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xF7, 0xFF, 0xFF, 0xFF, 0xEB, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xBE, 0xFF, 0xFF,
    0x7F, 0x7F, 0xFF, 0xFF, 0xBE, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xEB, 0xFF, 0xFF, 0xFF,
    0xF7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

const uint8_t square_bmp[] = {
    0x42, 0x4D, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00, 0x00,
    0x28, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
    // Data
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x18, 0x30, 0xFF, 0xFF,
    0xDB, 0xB7, 0xFF, 0xFF, 0xDB, 0xB7, 0xFF, 0xFF, 0xDB, 0xB7, 0xFF, 0xFF, 0xDB, 0xB7, 0xFF, 0xFF,
    0xDB, 0xB7, 0xFF, 0xFF, 0xDB, 0xB7, 0xFF, 0xFF, 0xDB, 0xB7, 0xFF, 0xFF, 0xDB, 0xB7, 0xFF, 0xFF,
    0xC3, 0x87, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

spi_bus_config_t spi = {
    .mosi_io_num = MOSI_PIN,
    .miso_io_num = -1,
    .sclk_io_num = SCK_PIN,
    .quadwp_io_num = -1,
    .quadhd_io_num = -1,
};

// void ssd1306_draw_square(SSD1306_t *p, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
//     for(uint32_t i=0; i<width; ++i)
//         for(uint32_t j=0; j<height; ++j)
//             _ssd1306_pixel(p, x+i, y+j, true);
// }

// void ssd1306_draw_char_with_font(SSD1306_t *p, uint32_t x, uint32_t y, uint32_t scale, const uint8_t *font, char c) {
//     if(c<font[3]||c>font[4])
//         return;

//     uint32_t parts_per_line=(font[0]>>3)+((font[0]&7)>0);
//     for(uint8_t w=0; w<font[1]; ++w) { // width
//         uint32_t pp=(c-font[3])*font[1]*parts_per_line+w*parts_per_line+5;
//         for(uint32_t lp=0; lp<parts_per_line; ++lp) {
//             uint8_t line=font[pp];

//             for(int8_t j=0; j<8; ++j, line>>=1) {
//                 if(line & 1)
//                     ssd1306_draw_square(p, x+w*scale, y+((lp<<3)+j)*scale, scale, scale);
//             }

//             ++pp;
//         }
//     }
// }

/**
 * @brief Inicializa los pines del ESP32
 * 
 */
void config_gpio(void){

    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(CS_AD9833,GPIO_MODE_OUTPUT);
    gpio_set_direction(SW_PIN,GPIO_MODE_INPUT);
    gpio_pullup_en(MOSI_PIN);
    gpio_pullup_en(SW_PIN);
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
void i2c_config(void){
   i2c_master_init(&dev, I2C_MASTER_SDA_IO, I2C_MASTER_SCL_IO, I2C_MASTER_RESET_IO); 
}

/**
 * @brief Configura el ADC para el Joystick (Pines 34 y 35)
 * 
 */
void config_adc(void){
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc1_handle));

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12, // Rango completo de voltaje (aprox 0 - 3.3V)
    };

    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_6, &config)); // YPIN (GPIO 34)
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_7, &config)); // XPIN (GPIO 35)
}

/**
 * @brief Actualiza un contador basado en la posición del joystick (Eje X)
 * 
 * @param counter Puntero al contador a modificar
 * @param min Valor mínimo del contador
 * @param max Valor máximo del contador
 */
void update_counter_from_joystick(int *counter, int min, int max, int joystick_value) {
    if (joystick_value > 3000) {
        (*counter)++;
        if (*counter > max) *counter = min;
        esp_rom_delay_us(200000); // Pequeño retardo para controlar la velocidad
    } else if (joystick_value < 1000) {
        (*counter)--;
        if (*counter < min) *counter = max;
        esp_rom_delay_us(200000);
    }
}

typedef struct {
    int x;
    int y;
    int x_count;
    int y_count;
}joystick_t;

void get_axis_pos(joystick_t *joystick){
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_7, &(joystick->x)));
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_6, &(joystick->y)));
}

void app_main() {
    menu_options_t menu_option = SELECT_WAVEFORM;
    char frequency_value_char[64];
    config_gpio();
    spi_config();
    i2c_config();
    config_adc();
    ad9833_init(&spi_handler);
    ad9833_reset(&spi_handler);
    ssd1306_init(&dev, 128, 64, 0x3C);

    ssd1306_clear(&dev);

    //ssd1306_draw_string(&dev, 10, 10, 1, "Holoool");
    // ssd1306_bmp_show_image(&dev, image_data,image_size); // Comentado para probar tus iconos
    ssd1306_show(&dev);

    const uint8_t * icon_list[3] = {sine_wave_bmp, triangular_bmp, square_bmp};
    int icon_index = 0;
    int last_index = -1;

    joystick_t joystick;

    get_axis_pos(&joystick);

    int offset = 16;
    int freq = 0;
    
    uint16_t waveforms[3] = {WAVE_SINE, WAVE_TRIANGLE, WAVE_SQUARE};
    int freq_index = 0;
    int accept_change = 0;
    int step_index = 0;
    int step_freq[4] = {1000,10000,100000,1000000};
    char step_freq_char[64];
    while(1){
        get_axis_pos(&joystick);
        update_counter_from_joystick((int*)&menu_option, 0, 2, joystick.x);
        
         // Limpia la pantalla antes de dibujar el nuevo icono
        ssd1306_clear(&dev);

         // 126 es el tamaño del BMP

        ssd1306_draw_empty_square(&dev, 3, 3 + offset*menu_option, 122, 16);
        
        ssd1306_clear_square(&dev, 104, 3, 16, 16);
        ssd1306_bmp_show_image_with_offset(&dev, icon_list[icon_index%3], 126, 104, 3);

        ssd1306_draw_string(&dev, 5, 5, 1, "Wave: ");
        ssd1306_draw_string(&dev, 5, 53, 1, "from:     To:    " );
        sprintf(frequency_value_char, "Freq: %d", freq);
        ssd1306_draw_string(&dev, 5, 21, 1, frequency_value_char); 
        sprintf(step_freq_char, "Step: %d", step_freq[step_index]);
        ssd1306_draw_string(&dev, 5, 37, 1, step_freq_char);
        accept_change = gpio_get_level(SW_PIN);
        esp_rom_delay_us(50000);
        if(!accept_change) ad9833_set_frequency(freq,waveforms[icon_index%3],&spi_handler);
          
        switch(menu_option){
            case SELECT_WAVEFORM:
                update_counter_from_joystick(&icon_index, 0, 12000, joystick.y);
                break;
            case SELECT_FREQ:
                update_counter_from_joystick(&freq_index, 0, 12000, joystick.y);
                freq=step_freq[step_index]*freq_index;  
                break;
            case SELECT_STEP:
                update_counter_from_joystick(&step_index, 0, 3, joystick.y);
                break;    
            case SELECT_SWEEP:
                break;        
        }
        ssd1306_show(&dev);

        esp_rom_delay_us(16000);
    }
   
    
    // while (1)
    // {
    //     gpio_set_level(LED_PIN,0);
    //     esp_rom_delay_us(1000000);
    //     gpio_set_level(LED_PIN,1);
    //     esp_rom_delay_us(1000000);
    //     ad9833_set_frequency(1000000,WAVE_SINE,&spi_handler);
    // }
}