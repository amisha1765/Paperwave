// main.c — Paperwave integration skeleton
// Author: Sasha Sam

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "neopixel.h"

// ─── TODO (Lisa): replace with #include "tft.h" ───────────────────────────
static inline void tft_init(void)                        {}
static inline void tft_show_boot_screen(void)            {}
static inline void tft_show_menu(int selected)           {}
static inline void tft_show_reading(int page, int total) {}
static inline void tft_show_audio(int time_s, int total_s, int paused) {}
// ──────────────────────────────────────────────────────────────────────────

// ─── TODO (Amisha): replace with #include "audio.h" ───────────────────────
static inline bool audio_init(void)             { return true; }
static inline bool audio_load(const char *path) { return true; }
static inline void audio_play(void)             {}
static inline void audio_pause(void)            {}
static inline bool audio_is_paused(void)        { return false; }
static inline int  audio_get_time_ms(void)      { return 0; }
static inline int  audio_get_total_ms(void)     { return 1; }  // avoid div/0
static inline void audio_seek_ms(int delta_ms)  {}
static inline void audio_set_volume(int delta)  {}
// ──────────────────────────────────────────────────────────────────────────

// ─── TODO (Youngeun): confirm actual GPIO pins for buttons ─────────────────
#define BTN_LEFT    2
#define BTN_RIGHT   3
#define BTN_UP      4
#define BTN_DOWN    5
#define BTN_SELECT  6
// ──────────────────────────────────────────────────────────────────────────

// ─── TODO: confirm file names once SD card driver is complete ──────────────
#define BOOK_FILE   "book.txt"
#define AUDIO_FILE  "audio.mp3"
#define TOTAL_PAGES 10   // placeholder; real value comes from parsing the file
// ──────────────────────────────────────────────────────────────────────────

typedef enum {
    STATE_BOOT,
    STATE_MENU,
    STATE_READING,
    STATE_AUDIO,
} AppState;

// Button flags set by interrupt handler
static volatile bool btn_left   = false;
static volatile bool btn_right  = false;
static volatile bool btn_up     = false;
static volatile bool btn_down   = false;
static volatile bool btn_select = false;

static void gpio_isr(uint gpio, uint32_t events) {
    if (gpio == BTN_LEFT)   btn_left   = true;
    if (gpio == BTN_RIGHT)  btn_right  = true;
    if (gpio == BTN_UP)     btn_up     = true;
    if (gpio == BTN_DOWN)   btn_down   = true;
    if (gpio == BTN_SELECT) btn_select = true;
}

static void buttons_init(void) {
    uint btns[] = { BTN_LEFT, BTN_RIGHT, BTN_UP, BTN_DOWN, BTN_SELECT };
    for (int i = 0; i < 5; i++) {
        gpio_init(btns[i]);
        gpio_set_dir(btns[i], GPIO_IN);
        gpio_pull_up(btns[i]);
        gpio_set_irq_enabled_with_callback(btns[i], GPIO_IRQ_EDGE_FALL, true, &gpio_isr);
    }
}

int main(void) {
    stdio_init_all();
    buttons_init();
    neopixel_init();
    tft_init();
    audio_init();

    AppState state      = STATE_BOOT;
    int menu_selection  = 0;  // 0 = reading, 1 = audio
    int current_page    = 0;
    bool audio_loaded   = false;

    tft_show_boot_screen();
    sleep_ms(1500);
    state = STATE_MENU;

    while (1) {
        switch (state) {

        // ── MENU ──────────────────────────────────────────────────────────
        case STATE_MENU:
            tft_show_menu(menu_selection);
            neopixel_clear();

            if (btn_up || btn_down) {
                menu_selection = !menu_selection;
                btn_up = btn_down = false;
            }
            if (btn_select) {
                btn_select = false;
                if (menu_selection == 0) {
                    current_page = 0;
                    neopixel_set_reading_mode();
                    state = STATE_READING;
                } else {
                    if (!audio_loaded) {
                        audio_load(AUDIO_FILE);
                        audio_loaded = true;
                    }
                    neopixel_set_audio_mode();
                    audio_play();
                    state = STATE_AUDIO;
                }
            }
            break;

        // ── READING ───────────────────────────────────────────────────────
        case STATE_READING:
            tft_show_reading(current_page, TOTAL_PAGES);
            neopixel_set_progress(current_page * 100 / TOTAL_PAGES);

            if (btn_right && current_page < TOTAL_PAGES - 1) {
                current_page++;
                btn_right = false;
            }
            if (btn_left && current_page > 0) {
                current_page--;
                btn_left = false;
            }
            // TODO (Youngeun): btn_up / btn_down -> font size or brightness
            if (btn_select) {
                btn_select = false;
                state = STATE_MENU;  // save spot and return to menu
            }
            break;

        // ── AUDIO ─────────────────────────────────────────────────────────
        case STATE_AUDIO: {
            int elapsed = audio_get_time_ms();
            int total   = audio_get_total_ms();

            tft_show_audio(elapsed / 1000, total / 1000, audio_is_paused());
            neopixel_set_progress((elapsed * 100) / total);

            if (btn_select) {
                btn_select = false;
                if (audio_is_paused()) audio_play();
                else                   audio_pause();
            }
            if (btn_right) { audio_seek_ms(+10000); btn_right = false; }
            if (btn_left)  { audio_seek_ms(-10000); btn_left  = false; }
            if (btn_up)    { audio_set_volume(+1);  btn_up    = false; }
            if (btn_down)  { audio_set_volume(-1);  btn_down  = false; }

            // TODO: detect end of track and return to menu automatically
            break;
        }

        default:
            break;
        }

        sleep_ms(50);  // ~20 Hz poll
    }

    return 0;
}
