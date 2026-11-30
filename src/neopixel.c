// neopixel.c — NeoPixel PIO driver + progress bar
// Author: Sasha Sam

#include "neopixel.h"
#include "ws2812.pio.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "pico/stdlib.h"
#include <string.h>

#define WS2812_FREQ 800000.0f

static PIO      s_pio;
static uint     s_sm;
static uint32_t s_pixels[NEOPIXEL_COUNT];
static uint32_t s_active_color;  // GRB word for lit pixels

// Pack R, G, B into the 24-bit GRB word the WS2812 expects.
// WS2812 byte order on the wire is G, R, B.
static inline uint32_t make_grb(uint8_t r, uint8_t g, uint8_t b) {
    return ((uint32_t)g << 16) | ((uint32_t)r << 8) | (uint32_t)b;
}

// Clock out one pixel to the PIO FIFO.
static inline void put_pixel(uint32_t grb_val) {
    // WS2812 consumes the top 24 bits; shift the word left by 8.
    pio_sm_put_blocking(s_pio, s_sm, grb_val << 8u);
}

// Flush the pixel buffer to the strip and send a reset pulse.
static void neopixel_show(void) {
    for (uint i = 0; i < NEOPIXEL_COUNT; i++) {
        put_pixel(s_pixels[i]);
    }
    sleep_us(60);  // >50 us reset pulse to latch the data
}

void neopixel_init(void) {
    s_pio = pio0;
    uint offset = pio_add_program(s_pio, &ws2812_program);
    s_sm = pio_claim_unused_sm(s_pio, true);
    ws2812_program_init(s_pio, s_sm, offset, NEOPIXEL_PIN, WS2812_FREQ);

    s_active_color = make_grb(0, 0, 40);  // default: reading mode (blue)
    memset(s_pixels, 0, sizeof(s_pixels));
    neopixel_show();
}

void neopixel_set_reading_mode(void) {
    s_active_color = make_grb(0, 0, 40);  // blue
}

void neopixel_set_audio_mode(void) {
    s_active_color = make_grb(0, 40, 0);  // green
}

void neopixel_clear(void) {
    memset(s_pixels, 0, sizeof(s_pixels));
    neopixel_show();
}

void neopixel_set_progress(uint32_t percent) {
    if (percent > 100) percent = 100;

    // Number of fully-lit pixels (rounds down)
    uint32_t lit = (percent * NEOPIXEL_COUNT) / 100;

    for (uint i = 0; i < NEOPIXEL_COUNT; i++) {
        s_pixels[i] = (i < lit) ? s_active_color : 0;
    }
    neopixel_show();
}
