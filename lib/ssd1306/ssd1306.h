#ifndef MAIN_SSD1306_H_
#define MAIN_SSD1306_H_

#include "driver/spi_master.h"
#if (ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 2, 0))
#include "driver/i2c_master.h"
#else
#include "driver/i2c.h"
#endif

// Following definitions are bollowed from 
// http://robotcantalk.blogspot.com/2015/03/interfacing-arduino-with-ssd1306-driven.html

/* Control byte for i2c
Co : bit 8 : Continuation Bit 
 * 1 = no-continuation (only one byte to follow) 
 * 0 = the controller should expect a stream of bytes. 
D/C# : bit 7 : Data/Command Select bit 
 * 1 = the next byte or byte stream will be Data. 
 * 0 = a Command byte or byte stream will be coming up next. 
 Bits 6-0 will be all zeros. 
Usage: 
0x80 : Single Command byte 
0x00 : Command Stream 
0xC0 : Single Data byte 
0x40 : Data Stream
*/
#define OLED_CONTROL_BYTE_CMD_SINGLE    0x80
#define OLED_CONTROL_BYTE_CMD_STREAM    0x00
#define OLED_CONTROL_BYTE_DATA_SINGLE   0xC0
#define OLED_CONTROL_BYTE_DATA_STREAM   0x40

// Fundamental commands (pg.28)
#define OLED_CMD_SET_CONTRAST           0x81    // follow with 0x7F
#define OLED_CMD_DISPLAY_RAM            0xA4
#define OLED_CMD_DISPLAY_ALLON          0xA5
#define OLED_CMD_DISPLAY_NORMAL         0xA6
#define OLED_CMD_DISPLAY_INVERTED       0xA7
#define OLED_CMD_DISPLAY_OFF            0xAE
#define OLED_CMD_DISPLAY_ON             0xAF

// Addressing Command Table (pg.30)
#define OLED_CMD_SET_MEMORY_ADDR_MODE   0x20
#define OLED_CMD_SET_HORI_ADDR_MODE     0x00    // Horizontal Addressing Mode
#define OLED_CMD_SET_VERT_ADDR_MODE     0x01    // Vertical Addressing Mode
#define OLED_CMD_SET_PAGE_ADDR_MODE     0x02    // Page Addressing Mode
#define OLED_CMD_SET_COLUMN_RANGE       0x21    // can be used only in HORZ/VERT mode - follow with 0x00 and 0x7F = COL127
#define OLED_CMD_SET_PAGE_RANGE         0x22    // can be used only in HORZ/VERT mode - follow with 0x00 and 0x07 = PAGE7

// Hardware Config (pg.31)
#define OLED_CMD_SET_DISPLAY_START_LINE 0x40
#define OLED_CMD_SET_SEGMENT_REMAP_0    0xA0    
#define OLED_CMD_SET_SEGMENT_REMAP_1    0xA1    
#define OLED_CMD_SET_MUX_RATIO          0xA8    // follow with 0x3F = 64 MUX
#define OLED_CMD_SET_COM_SCAN_MODE      0xC8    
#define OLED_CMD_SET_DISPLAY_OFFSET     0xD3    // follow with 0x00
#define OLED_CMD_SET_COM_PIN_MAP        0xDA    // follow with 0x12
#define OLED_CMD_NOP                    0xE3    // NOP

// Timing and Driving Scheme (pg.32)
#define OLED_CMD_SET_DISPLAY_CLK_DIV    0xD5    // follow with 0x80
#define OLED_CMD_SET_PRECHARGE          0xD9    // follow with 0xF1
#define OLED_CMD_SET_VCOMH_DESELCT      0xDB    // follow with 0x30

// Charge Pump (pg.62)
#define OLED_CMD_SET_CHARGE_PUMP        0x8D    // follow with 0x14

// Scrolling Command
#define OLED_CMD_HORIZONTAL_RIGHT       0x26
#define OLED_CMD_HORIZONTAL_LEFT        0x27
#define OLED_CMD_CONTINUOUS_SCROLL      0x29
#define OLED_CMD_DEACTIVE_SCROLL        0x2E
#define OLED_CMD_ACTIVE_SCROLL          0x2F
#define OLED_CMD_VERTICAL               0xA3

#define I2C_ADDRESS 0x3C
#define SPI_ADDRESS 0xFF

#define OLED_DRAW_UPPER_RIGHT 0x01
#define OLED_DRAW_UPPER_LEFT  0x02
#define OLED_DRAW_LOWER_LEFT  0x04
#define OLED_DRAW_LOWER_RIGHT 0x08
#define OLED_DRAW_ALL (OLED_DRAW_UPPER_RIGHT|OLED_DRAW_UPPER_LEFT|OLED_DRAW_LOWER_RIGHT|OLED_DRAW_LOWER_LEFT)

typedef enum {
	SCROLL_RIGHT = 1,
	SCROLL_LEFT = 2,
	SCROLL_DOWN = 3,
	SCROLL_UP = 4,
	PAGE_SCROLL_DOWN = 5,
	PAGE_SCROLL_UP = 6,
	SCROLL_STOP = 7
} ssd1306_scroll_type_t;

typedef struct {
	bool _valid; // Not using it anymore
	int _segLen; // Not using it anymore
	uint8_t _segs[128];
} PAGE_t;

typedef struct {
	int _address;
	int _width;
	int _height;
	int _pages;
	int _dc;
	bool _scEnable;
	int _scStart;
	int _scEnd;
	int _scDirection;
	PAGE_t _page[8];
	bool _flip;
	i2c_port_t _i2c_num;
	spi_device_handle_t _spi_device_handle;
#if (ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 2, 0))
	i2c_master_bus_handle_t _i2c_bus_handle;
	i2c_master_dev_handle_t _i2c_dev_handle;
#endif
} SSD1306_t;

#ifdef __cplusplus
extern "C"
{
#endif
void ssd1306_clear_region(SSD1306_t * dev, bool invert, int X, int Y, int width, int height);
/**
 * @brief Inicializa el controlador SSD1306.
 * @param dev Puntero a la estructura del dispositivo.
 * @param width Ancho de la pantalla en píxeles.
 * @param height Alto de la pantalla en píxeles.
 */
void ssd1306_init(SSD1306_t * dev, int width, int height);

/**
 * @brief Obtiene el ancho configurado de la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 * @return Ancho en píxeles.
 */
int ssd1306_get_width(SSD1306_t * dev);

/**
 * @brief Obtiene el alto configurado de la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 * @return Alto en píxeles.
 */
int ssd1306_get_height(SSD1306_t * dev);

/**
 * @brief Obtiene el número de páginas de la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 * @return Número de páginas (Alto / 8).
 */
int ssd1306_get_pages(SSD1306_t * dev);

/**
 * @brief Muestra el contenido del buffer interno en la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 */
void ssd1306_show_buffer(SSD1306_t * dev);

/**
 * @brief Establece el contenido del buffer interno.
 * @param dev Puntero a la estructura del dispositivo.
 * @param buffer Puntero al buffer de datos fuente.
 */
void ssd1306_set_buffer(SSD1306_t * dev, const uint8_t * buffer);

/**
 * @brief Obtiene una copia del buffer interno.
 * @param dev Puntero a la estructura del dispositivo.
 * @param buffer Puntero al buffer de destino.
 */
void ssd1306_get_buffer(SSD1306_t * dev, uint8_t * buffer);

/**
 * @brief Escribe datos en una página específica del buffer interno.
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Número de página (0-7).
 * @param buffer Datos a escribir.
 */
void ssd1306_set_page(SSD1306_t * dev, int page, const uint8_t * buffer);

/**
 * @brief Lee datos de una página específica del buffer interno.
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Número de página (0-7).
 * @param buffer Buffer de destino.
 */
void ssd1306_get_page(SSD1306_t * dev, int page, uint8_t * buffer);

/**
 * @brief Muestra una imagen en la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Página de inicio.
 * @param seg Segmento (columna) de inicio.
 * @param images Puntero a los datos de la imagen.
 * @param width Ancho de la imagen.
 */
void ssd1306_display_image(SSD1306_t * dev, int page, int seg, const uint8_t * images, int width);

/**
 * @brief Muestra texto en la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Página donde se mostrará el texto.
 * @param text Cadena de texto.
 * @param text_len Longitud del texto.
 * @param invert Invertir colores (true/false).
 */
void ssd1306_display_text(SSD1306_t * dev, int page, const char * text, int text_len, bool invert);

/**
 * @brief Muestra texto dentro de una caja (estilo 1).
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Página de inicio.
 * @param seg Segmento de inicio.
 * @param text Texto a mostrar.
 * @param box_width Ancho de la caja.
 * @param text_len Longitud del texto.
 * @param invert Invertir colores.
 * @param delay Retardo para animación.
 */
void ssd1306_display_text_box1(SSD1306_t * dev, int page, int seg, const char * text, int box_width, int text_len, bool invert, int delay);

/**
 * @brief Muestra texto dentro de una caja (estilo 2).
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Página de inicio.
 * @param seg Segmento de inicio.
 * @param text Texto a mostrar.
 * @param box_width Ancho de la caja.
 * @param text_len Longitud del texto.
 * @param invert Invertir colores.
 * @param delay Retardo para animación.
 */
void ssd1306_display_text_box2(SSD1306_t * dev, int page, int seg, const char * text, int box_width, int text_len, bool invert, int delay);

/**
 * @brief Muestra texto escalado x3.
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Página de inicio.
 * @param text Texto a mostrar.
 * @param text_len Longitud del texto.
 * @param invert Invertir colores.
 */
void ssd1306_display_text_x3(SSD1306_t * dev, int page, const char * text, int text_len, bool invert);

/**
 * @brief Limpia la pantalla completa.
 * @param dev Puntero a la estructura del dispositivo.
 * @param invert Invertir color de fondo (true = blanco, false = negro).
 */
void ssd1306_clear_screen(SSD1306_t * dev, bool invert);

/**
 * @brief Limpia una línea (página) específica.
 * @param dev Puntero a la estructura del dispositivo.
 * @param page Número de página a limpiar.
 * @param invert Invertir color.
 */
void ssd1306_clear_line(SSD1306_t * dev, int page, bool invert);

/**
 * @brief Ajusta el contraste de la pantalla.
 * @param dev Puntero a la estructura del dispositivo.
 * @param contrast Valor de contraste (0-255).
 */
void ssd1306_contrast(SSD1306_t * dev, int contrast);

/**
 * @brief Realiza scroll por software.
 * @param dev Puntero a la estructura del dispositivo.
 * @param start Página de inicio.
 * @param end Página final.
 */
void ssd1306_software_scroll(SSD1306_t * dev, int start, int end);

/**
 * @brief Realiza scroll de un texto.
 * @param dev Puntero a la estructura del dispositivo.
 * @param text Texto a desplazar.
 * @param text_len Longitud del texto.
 * @param invert Invertir colores.
 */
void ssd1306_scroll_text(SSD1306_t * dev, const char * text, int text_len, bool invert);

/**
 * @brief Limpia la configuración de scroll.
 * @param dev Puntero a la estructura del dispositivo.
 */
void ssd1306_scroll_clear(SSD1306_t * dev);

/**
 * @brief Configura el scroll por hardware.
 * @param dev Puntero a la estructura del dispositivo.
 * @param scroll Tipo de scroll (enum ssd1306_scroll_type_t).
 */
void ssd1306_hardware_scroll(SSD1306_t * dev, ssd1306_scroll_type_t scroll);

/**
 * @brief Configura scroll con wrap-around.
 * @param dev Puntero a la estructura del dispositivo.
 * @param scroll Tipo de scroll.
 * @param start Página de inicio.
 * @param end Página final.
 * @param delay Retardo.
 */
void ssd1306_wrap_arround(SSD1306_t * dev, ssd1306_scroll_type_t scroll, int start, int end, int8_t delay);

/**
 * @brief Dibuja un bitmap (función interna).
 */
void _ssd1306_bitmaps(SSD1306_t * dev, int xpos, int ypos, const uint8_t * bitmap, int width, int height, bool invert);

/**
 * @brief Dibuja un bitmap en coordenadas específicas.
 * @param dev Puntero a la estructura del dispositivo.
 * @param xpos Posición X.
 * @param ypos Posición Y.
 * @param bitmap Puntero a los datos del bitmap.
 * @param width Ancho del bitmap.
 * @param height Alto del bitmap.
 * @param invert Invertir colores.
 */
void ssd1306_bitmaps(SSD1306_t * dev, int xpos, int ypos, const uint8_t * bitmap, int width, int height, bool invert);

/**
 * @brief Dibuja un píxel.
 * @param dev Puntero a la estructura del dispositivo.
 * @param xpos Posición X.
 * @param ypos Posición Y.
 * @param invert Invertir color (encendido/apagado).
 */
void _ssd1306_pixel(SSD1306_t * dev, int xpos, int ypos, bool invert);

/**
 * @brief Dibuja una línea.
 * @param dev Puntero a la estructura del dispositivo.
 * @param x1 X inicial.
 * @param y1 Y inicial.
 * @param x2 X final.
 * @param y2 Y final.
 * @param invert Invertir color.
 */
void _ssd1306_line(SSD1306_t * dev, int x1, int y1, int x2, int y2,  bool invert);

/**
 * @brief Dibuja un círculo.
 * @param dev Puntero a la estructura del dispositivo.
 * @param x0 Centro X.
 * @param y0 Centro Y.
 * @param r Radio.
 * @param opt Opciones de dibujo.
 * @param invert Invertir color.
 */
void _ssd1306_circle(SSD1306_t * dev, int x0, int y0, int r, unsigned int opt, bool invert);

/**
 * @brief Dibuja un disco (círculo relleno).
 * @param dev Puntero a la estructura del dispositivo.
 * @param x0 Centro X.
 * @param y0 Centro Y.
 * @param r Radio.
 * @param opt Opciones de dibujo.
 * @param invert Invertir color.
 */
void _ssd1306_disc(SSD1306_t * dev, int x0, int y0, int r, unsigned int opt, bool invert);

/**
 * @brief Dibuja un cursor.
 * @param dev Puntero a la estructura del dispositivo.
 * @param x0 Centro X.
 * @param y0 Centro Y.
 * @param r Radio.
 * @param invert Invertir color.
 */
void _ssd1306_cursor(SSD1306_t * dev, int x0, int y0, int r, bool invert);

/**
 * @brief Invierte los bits de un buffer.
 * @param buf Puntero al buffer.
 * @param blen Longitud del buffer.
 */
void ssd1306_invert(uint8_t *buf, size_t blen);

/**
 * @brief Voltea (flip) los bits de un buffer.
 * @param buf Puntero al buffer.
 * @param blen Longitud del buffer.
 */
void ssd1306_flip(uint8_t *buf, size_t blen);

/**
 * @brief Copia bits de un byte a otro.
 */
uint8_t ssd1306_copy_bit(uint8_t src, int srcBits, uint8_t dst, int dstBits);

/**
 * @brief Rota un byte.
 */
uint8_t ssd1306_rotate_byte(uint8_t ch1);

/**
 * @brief Efecto de desvanecimiento (fade out).
 * @param dev Puntero a la estructura del dispositivo.
 */
void ssd1306_fadeout(SSD1306_t * dev);

/**
 * @brief Rota una imagen.
 * @param image Puntero a la imagen.
 * @param flip Si se debe voltear.
 */
void ssd1306_rotate_image(uint8_t *image, bool flip);

/**
 * @brief Muestra texto rotado.
 * @param dev Puntero a la estructura del dispositivo.
 * @param seg Segmento.
 * @param text Texto.
 * @param text_len Longitud.
 * @param invert Invertir.
 */
void ssd1306_display_rotate_text(SSD1306_t * dev, int seg, const char * text, int text_len, bool invert);

/**
 * @brief Vuelca el estado del dispositivo (debug).
 */
void ssd1306_dump(SSD1306_t dev);

/**
 * @brief Vuelca una página (debug).
 */
void ssd1306_dump_page(SSD1306_t * dev, int page, int seg);

/**
 * @brief Inicializa el bus I2C para el SSD1306.
 * @param dev Puntero a la estructura del dispositivo.
 * @param sda Pin SDA.
 * @param scl Pin SCL.
 * @param reset Pin Reset (-1 si no se usa).
 */
void i2c_master_init(SSD1306_t * dev, int16_t sda, int16_t scl, int16_t reset);

/**
 * @brief Añade el dispositivo al bus I2C (para IDF >= 5.2).
 */
void i2c_device_add(SSD1306_t * dev, i2c_port_t i2c_num, int16_t reset, uint16_t i2c_address);

/**
 * @brief Envía comandos de inicialización I2C.
 */
void i2c_init(SSD1306_t * dev, int width, int height);

/**
 * @brief Envía imagen por I2C.
 */
void i2c_display_image(SSD1306_t * dev, int page, int seg, const uint8_t * images, int width);

/**
 * @brief Ajusta contraste por I2C.
 */
void i2c_contrast(SSD1306_t * dev, int contrast);

/**
 * @brief Scroll por hardware I2C.
 */
void i2c_hardware_scroll(SSD1306_t * dev, ssd1306_scroll_type_t scroll);

/**
 * @brief Establece velocidad de reloj SPI.
 */
void spi_clock_speed(int speed);

/**
 * @brief Inicializa el bus SPI para el SSD1306.
 * @param dev Puntero a la estructura.
 * @param mosi Pin MOSI.
 * @param sclk Pin SCLK.
 * @param cs Pin CS.
 * @param dc Pin DC.
 * @param reset Pin Reset.
 */
void spi_master_init(SSD1306_t * dev, int16_t mosi, int16_t sclk, int16_t cs, int16_t dc, int16_t reset);

/**
 * @brief Añade dispositivo al bus SPI.
 */
void spi_device_add(SSD1306_t * dev, int16_t cs, int16_t dc, int16_t reset);

/**
 * @brief Escribe un byte por SPI.
 */
bool spi_master_write_byte(spi_device_handle_t SPIHandle, const uint8_t* Data, size_t DataLength );

/**
 * @brief Escribe comandos por SPI.
 */
bool spi_master_write_commands(SSD1306_t * dev, const uint8_t * Commands, size_t DataLength );

/**
 * @brief Escribe un comando por SPI.
 */
bool spi_master_write_command(SSD1306_t * dev, uint8_t Command );

/**
 * @brief Escribe datos por SPI.
 */
bool spi_master_write_data(SSD1306_t * dev, const uint8_t* Data, size_t DataLength );

/**
 * @brief Envía comandos de inicialización SPI.
 */
void spi_init(SSD1306_t * dev, int width, int height);

/**
 * @brief Envía imagen por SPI.
 */
void spi_display_image(SSD1306_t * dev, int page, int seg, const uint8_t * images, int width);

/**
 * @brief Ajusta contraste por SPI.
 */
void spi_contrast(SSD1306_t * dev, int contrast);

/**
 * @brief Scroll por hardware SPI.
 */
void spi_hardware_scroll(SSD1306_t * dev, ssd1306_scroll_type_t scroll);

#ifdef __cplusplus
}
#endif

#endif /* MAIN_SSD1306_H_ */
