#ifndef TFT_SETUP_H
#define TFT_SETUP_H

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include <stdint.h>

#include "smiley_rgb565.h"
#include "hydrangea_rgb565.h"

#define PIN_SCK  18
#define PIN_MOSI 19
#define PIN_CS   10
#define PIN_DC   11
#define PIN_RST  12

#define WIDTH  480
#define HEIGHT 320

#define HL_COL 0x0000
#define BG_COL 0xF800

#define NEXT 21
#define PREV 26





//tft
void tft_command(uint8_t command);
void tft_data(uint8_t *data, int length);
void tft_init(void);
void tft_partial_window(int x1, int x2, int y1, int y2);
void tft_fill_window(int x1, int x2, int y1, int y2, uint16_t color);
void tft_fill(uint16_t color);
void tft_partial_image(const uint16_t *image, int x1, int x2, int y1, int y2);
void tft_set_orientation(uint8_t orientation);


void tft_page_sel(void);
void tft_highlight_cover(int x);
void tft_page_sel_2();
void tft_av_show(int cover);
void tft_highlight_av(int x);
void tft_audio_show(int cover);

extern volatile bool next_pressed;
extern volatile bool prev_pressed;
void button_inc(uint gpio, uint32_t events);
void setup_button(void);

//void tft_av_show();
void tft_draw_char(int x, int y, char c,
                   uint16_t color, uint16_t bg);

void tft_draw_string(int x, int y, const char *str,
                     uint16_t color, uint16_t bg);

#endif
