// neopixel.h — NeoPixel PIO driver + progress bar
// Author: Sasha Sam

#ifndef NEOPIXEL_H
#define NEOPIXEL_H

#include <stdint.h>

// GPIO pin connected to NeoPixel data-in (via level shifter)
#define NEOPIXEL_PIN    16
// Number of NeoPixels in the strip (ECE shop: 8 units)
#define NEOPIXEL_COUNT   8

// Initialize the NeoPixel PIO driver.
// Must be called once before any other neopixel function.
void neopixel_init(void);

// Set the progress bar to reflect completion (0-100 %).
// In reading mode each lit pixel represents ~12.5 % of the book.
// In audio mode each lit pixel represents ~12.5 % of track playback.
void neopixel_set_progress(uint32_t percent);

// Switch color scheme to blue (default; use for reading).
void neopixel_set_reading_mode(void);

// Switch color scheme to green (use during audio playback).
void neopixel_set_audio_mode(void);

// Turn off all pixels.
void neopixel_clear(void);

#endif // NEOPIXEL_H
