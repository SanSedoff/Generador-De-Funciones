#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "math.h"

#define WAVE_SINE     0x2000
#define WAVE_SQUARE   0x2028
#define WAVE_TRIANGLE 0x2002
#define CS_AD9833 19 //pin FNC del modulo

void ad9833_init(spi_device_handle_t *spi_handler);
bool ad9833_write(uint8_t *data, size_t len,spi_device_handle_t *spi_handler);
int ad9833_reset(spi_device_handle_t *spi_handler);
int ad9833_set_frequency(long int frequency, int16_t waveform, spi_device_handle_t *spi_handler);
