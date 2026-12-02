// main.c — Paperwave integration skeleton
// Author: Sasha Sam

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "neopixel.h"

// ─── TFT (Lisa) ───────────────────────────────────────────────────────────
// TODO (Lisa): delete stubs below and add #include "tft.h" once tft_temp
//              is converted to a proper tft.c / tft.h
//
// Real functions from Lisa's tft_temp:
//   tft_init(), tft_command(), tft_data(), tft_fill(), tft_partial_window()
//   tft_partial_image(), tft_page_sel()
//
// !! PIN CONFLICT: SD card uses SCK=10, Lisa's TFT uses CS=10.
//    Lisa and Amisha need to reconcile pin assignments before this builds. !!

#define TFT_SCK  18
#define TFT_MOSI 19
#define TFT_CS   10
#define TFT_DC   11
#define TFT_RST  12

static void tft_spi_init(void) {
    spi_init(spi0, 10 * 1000 * 1000);
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(TFT_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(TFT_MOSI, GPIO_FUNC_SPI);
    gpio_init(TFT_CS);  gpio_set_dir(TFT_CS,  GPIO_OUT); gpio_put(TFT_CS,  1);
    gpio_init(TFT_DC);  gpio_set_dir(TFT_DC,  GPIO_OUT);
    gpio_init(TFT_RST); gpio_set_dir(TFT_RST, GPIO_OUT);
}

static inline void tft_init(void)                                         {}
static inline void tft_fill(uint16_t color)                               {}
static inline void tft_page_sel(void)                                     {}
// TODO (Lisa): add tft_show_reading(page, total) for text display
// TODO (Lisa): add tft_show_audio(elapsed_s, total_s, paused) for audio screen
static inline void tft_show_reading(int page, int total)                  {}
static inline void tft_show_audio(int elapsed_s, int total_s, int paused) {}
// ──────────────────────────────────────────────────────────────────────────

// ─── Audio (Amisha) ───────────────────────────────────────────────────────
// TODO (Amisha): delete stubs below and add #include "audio.h"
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

// ─── Buttons (Youngeun) ───────────────────────────────────────────────────
// Pins confirmed from youngeun_work/buttons.h
// Youngeun's buttons.c uses a debounced event queue — when merging, replace
// the ISR + flag approach below with buttons_init() + buttons_get_event()
#define BTN_UP      2
#define BTN_DOWN    3
#define BTN_LEFT    4
#define BTN_RIGHT   5
#define BTN_SELECT  6
// ──────────────────────────────────────────────────────────────────────────

// ─── SD card ──────────────────────────────────────────────────────────────
// TODO: confirm file names once Amisha's driver is complete
#define AUDIO_FILE  "audio.mp3"
#define TOTAL_PAGES 10  // placeholder; real value comes from parsing book file
// ──────────────────────────────────────────────────────────────────────────

typedef enum {
    STATE_MENU,
    STATE_READING,
    STATE_AUDIO,
} AppState;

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
    uint btns[] = { BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_SELECT };
    for (int i = 0; i < 5; i++) {
        gpio_init(btns[i]);
        gpio_set_dir(btns[i], GPIO_IN);
        gpio_pull_up(btns[i]);
        gpio_set_irq_enabled_with_callback(btns[i], GPIO_IRQ_EDGE_FALL, true, &gpio_isr);
    }
}

int main(void) {
    stdio_init_all();
    tft_spi_init();   // SPI0: TFT on pins 18/19/10/11/12 (from Lisa's code)
    tft_init();
    buttons_init();
    neopixel_init();
    audio_init();

    AppState state     = STATE_MENU;
    int menu_selection = 0;    // 0 = reading, 1 = audio
    int current_page   = 0;
    bool audio_loaded  = false;

    // Boot: show book cover selection, bar off
    tft_page_sel();
    neopixel_clear();

    while (1) {
        switch (state) {

        // ── MENU ──────────────────────────────────────────────────────────
        case STATE_MENU:
            tft_page_sel();   // Lisa's book cover grid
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
            // TODO (Youngeun): btn_up / btn_down -> brightness or font size
            if (btn_select) {
                btn_select = false;
                state = STATE_MENU;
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
