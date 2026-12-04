// main.c — NeoPixel test harness for sasha's-work branch
// Author: Sasha Sam
// Tests: progress bar sweep, reading mode, audio mode, clear

#include "pico/stdlib.h"
#include "neopixel.h"
#include <stdio.h>

int main(void)
{
    stdio_init_all();
    sleep_ms(2000);  // give USB serial time to connect

    printf("\n=== NeoPixel Test Start ===\n");

    neopixel_init();
    printf("[PASS] neopixel_init()\n");
    sleep_ms(500);

    // --- Test 1: progress bar sweep 0 → 100% ---
    // Sets reading mode (blue) then steps through 0-100% in increments of 12.
    // Expected: LEDs light up one by one left to right, all blue.
    // Each step holds for 400ms so you can count the LEDs visually.
    printf("\n[TEST 1] Progress bar sweep 0->100%%\n");
    neopixel_set_reading_mode();
    for (uint32_t pct = 0; pct <= 100; pct += 12) {
        neopixel_set_progress(pct);
        printf("  progress = %lu%%\n", pct);
        sleep_ms(400);
    }
    neopixel_set_progress(100);
    printf("  progress = 100%%\n");
    sleep_ms(600);

    // --- Test 2: clear ---
    // Turns all 8 LEDs off.
    // Expected: strip goes completely dark.
    printf("\n[TEST 2] Clear\n");
    neopixel_clear();
    printf("[PASS] neopixel_clear()\n");
    sleep_ms(600);

    // --- Test 3: reading mode (blue) ---
    // Simulates the e-reader being halfway through a book (50%).
    // Expected: first 4 LEDs blue, last 4 off.
    printf("\n[TEST 3] Reading mode (blue)\n");
    neopixel_set_reading_mode();
    neopixel_set_progress(50);
    printf("[PASS] reading mode at 50%%\n");
    sleep_ms(1000);

    // --- Test 4: audio mode (green) ---
    // Simulates audio playback at 75% through the track.
    // Expected: first 6 LEDs green, last 2 off.
    printf("\n[TEST 4] Audio mode (green)\n");
    neopixel_set_audio_mode();
    neopixel_set_progress(75);
    printf("[PASS] audio mode at 75%%\n");
    sleep_ms(1000);

    // --- Test 5: edge cases ---
    // 0%: no LEDs should be lit.
    // 101%: over 100 — should clamp to 100% so all 8 LEDs are on.
    printf("\n[TEST 5] Edge cases\n");
    neopixel_set_progress(0);
    printf("  0%% -> all off\n");
    sleep_ms(500);
    neopixel_set_progress(101);   // should clamp to 100
    printf("  101%% -> clamped to 100%% (all on)\n");
    sleep_ms(500);

    printf("\n=== All tests done. Check LEDs matched expected. ===\n");

    // Hold last state
    while (1) tight_loop_contents();

    return 0;
}
