// main.c — Paperwave integration skeleton
// Author: Sasha Sam
// Updated to match Lisa's catalog/AV flow from lisa_work/src/main.c

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "neopixel.h"

// ─── TFT (Lisa) ───────────────────────────────────────────────────────────
// TODO (Lisa): replace stubs with #include "all_declare.h" once merged
//
// Functions confirmed from lisa_work:
//   tft_init(), tft_page_sel(), tft_highlight_cover(int x)
//   tft_av_show(int cover), tft_highlight_av(int x)   ← tft_highlight_av still TODO in Lisa's code
//   tft_fill(), tft_partial_image(), tft_fill_window()
//
// !! PIN CONFLICT: SD card SCK=GPIO10, Lisa's TFT CS=GPIO10 — must resolve !!
#define PIN_SCK  18
#define PIN_MOSI 19
#define PIN_CS   10
#define PIN_DC   11
#define PIN_RST  12

static void tft_spi_init(void) {
    spi_init(spi0, 40 * 1000 * 1000);   // 40 MHz — matches Lisa's main.c
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    gpio_init(PIN_CS);  gpio_set_dir(PIN_CS,  GPIO_OUT); gpio_put(PIN_CS, 1);
    gpio_init(PIN_DC);  gpio_set_dir(PIN_DC,  GPIO_OUT);
    gpio_init(PIN_RST); gpio_set_dir(PIN_RST, GPIO_OUT);
}

static inline void tft_init(void)                    {}
static inline void tft_page_sel(void)                {}
static inline void tft_highlight_cover(int x)        {}
static inline void tft_av_show(int cover)            {}
static inline void tft_highlight_av(int x)           {}  // TODO (Lisa): not yet in her code
// ──────────────────────────────────────────────────────────────────────────

// ─── Buttons (Youngeun + Lisa) ────────────────────────────────────────────
// Pins from youngeun_work/buttons.h (confirmed)
// Lisa also wrote buttonpress.c with the same event-queue approach —
// team needs to pick one file; interface is identical so either works.
// TODO: replace stub enum + functions below with #include "buttons.h"
#define BTN_UP     2
#define BTN_DOWN   3
#define BTN_LEFT   4
#define BTN_RIGHT  5
#define BTN_SELECT 6
#define NUM_BUTTONS 5

typedef enum { BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_RIGHT, BUTTON_SELECT } ButtonEvent;

static volatile ButtonEvent event_queue[16];
static volatile uint8_t eq_head = 0, eq_tail = 0;

static void button_isr(uint gpio, uint32_t events) {
    ButtonEvent e;
    if      (gpio == BTN_UP)     e = BUTTON_UP;
    else if (gpio == BTN_DOWN)   e = BUTTON_DOWN;
    else if (gpio == BTN_LEFT)   e = BUTTON_LEFT;
    else if (gpio == BTN_RIGHT)  e = BUTTON_RIGHT;
    else if (gpio == BTN_SELECT) e = BUTTON_SELECT;
    else return;
    uint8_t next = (eq_head + 1) % 16;
    if (next != eq_tail) { event_queue[eq_head] = e; eq_head = next; }
}

static bool buttons_get_event(ButtonEvent *e) {
    if (eq_head == eq_tail) return false;
    *e = event_queue[eq_tail];
    eq_tail = (eq_tail + 1) % 16;
    return true;
}

static void buttons_init(void) {
    uint pins[] = { BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_SELECT };
    for (int i = 0; i < NUM_BUTTONS; i++) {
        gpio_init(pins[i]);
        gpio_set_dir(pins[i], GPIO_IN);
        gpio_pull_up(pins[i]);
        if (i == 0) gpio_set_irq_enabled_with_callback(pins[i], GPIO_IRQ_EDGE_FALL, true, &button_isr);
        else        gpio_set_irq_enabled(pins[i], GPIO_IRQ_EDGE_FALL, true);
    }
}
// ──────────────────────────────────────────────────────────────────────────

// ─── Audio (Amisha) ───────────────────────────────────────────────────────
// TODO (Amisha): no audio code pushed yet — replace stubs with #include "audio.h"
static inline bool audio_init(void)             { return true; }
static inline bool audio_load(const char *path) { return true; }
static inline void audio_play(void)             {}
static inline void audio_pause(void)            {}
static inline bool audio_is_paused(void)        { return false; }
static inline int  audio_get_time_ms(void)      { return 0; }
static inline int  audio_get_total_ms(void)     { return 1; }
static inline void audio_seek_ms(int delta_ms)  {}
static inline void audio_set_volume(int delta)  {}
// ──────────────────────────────────────────────────────────────────────────

#define AUDIO_FILE  "audio.mp3"
#define TOTAL_PAGES 10   // placeholder — real value from book parser

int main(void) {
    stdio_init_all();
    tft_spi_init();
    tft_init();
    buttons_init();
    neopixel_init();
    audio_init();

    // ── State variables (from Lisa's main.c) ──────────────────────────────
    int page      = 0;   // 0 = catalog, 1 = AV selection screen
    int sel_cover = 1;   // which book cover is highlighted (1–5)
    int ave       = 1;   // which AV option is highlighted (1=read, 2=audio, 3=exit)
    int cur_page  = 0;   // current reading page
    bool audio_loaded = false;

    // Boot: show catalog, highlight first cover, LEDs off
    tft_page_sel();
    tft_highlight_cover(sel_cover);
    neopixel_clear();

    ButtonEvent event;

    while (1) {

        if (!buttons_get_event(&event)) {
            sleep_ms(10);
            continue;
        }

        // ── PAGE 0: Catalog — pick a book ─────────────────────────────────
        if (page == 0) {

            if (event == BUTTON_LEFT) {
                sel_cover--;
                if (sel_cover < 1) sel_cover = 1;
                tft_highlight_cover(sel_cover);
                neopixel_clear();
            }
            else if (event == BUTTON_RIGHT) {
                sel_cover++;
                if (sel_cover > 5) sel_cover = 1;
                tft_highlight_cover(sel_cover);
                neopixel_clear();
            }
            else if (event == BUTTON_SELECT) {
                // Enter AV selection screen for this book
                page = 1;
                ave  = 1;
                tft_av_show(sel_cover);
                tft_highlight_av(ave);
                neopixel_clear();
            }
        }

        // ── PAGE 1: AV selection — pick read / audio / exit ───────────────
        else if (page == 1) {

            if (event == BUTTON_UP) {
                ave--;
                if (ave < 1) ave = 1;
                tft_highlight_av(ave);
            }
            else if (event == BUTTON_DOWN) {
                ave++;
                if (ave > 3) ave = 3;
                tft_highlight_av(ave);
            }
            else if (event == BUTTON_SELECT) {

                if (ave == 3) {
                    // Exit — back to catalog
                    page = 0;
                    tft_page_sel();
                    tft_highlight_cover(sel_cover);
                    neopixel_clear();
                }

                else if (ave == 1) {
                    // ── READING mode ──────────────────────────────────────
                    cur_page = 0;
                    neopixel_set_reading_mode();
                    neopixel_set_progress(0);

                    // Inner reading loop
                    while (1) {
                        // Update display + progress bar every tick
                        // TODO (Lisa): call tft_show_reading(cur_page, TOTAL_PAGES) here
                        neopixel_set_progress(cur_page * 100 / TOTAL_PAGES);

                        if (!buttons_get_event(&event)) { sleep_ms(10); continue; }

                        if (event == BUTTON_RIGHT && cur_page < TOTAL_PAGES - 1) cur_page++;
                        else if (event == BUTTON_LEFT && cur_page > 0)           cur_page--;
                        else if (event == BUTTON_SELECT) {
                            // Back to catalog
                            page = 0;
                            tft_page_sel();
                            tft_highlight_cover(sel_cover);
                            neopixel_clear();
                            break;
                        }
                    }
                }

                else if (ave == 2) {
                    // ── AUDIO mode ────────────────────────────────────────
                    if (!audio_loaded) { audio_load(AUDIO_FILE); audio_loaded = true; }
                    audio_play();
                    neopixel_set_audio_mode();

                    // Inner audio loop
                    while (1) {
                        int elapsed = audio_get_time_ms();
                        int total   = audio_get_total_ms();
                        // TODO (Lisa): call tft_show_audio(elapsed/1000, total/1000, audio_is_paused())
                        neopixel_set_progress((elapsed * 100) / total);

                        if (!buttons_get_event(&event)) { sleep_ms(10); continue; }

                        if      (event == BUTTON_SELECT) {
                            if (audio_is_paused()) audio_play(); else audio_pause();
                        }
                        else if (event == BUTTON_RIGHT)  audio_seek_ms(+10000);
                        else if (event == BUTTON_LEFT)   audio_seek_ms(-10000);
                        else if (event == BUTTON_UP)     audio_set_volume(+1);
                        else if (event == BUTTON_DOWN)   audio_set_volume(-1);
                        // TODO: auto-exit when track ends
                    }
                }
            }
        }
    }

    return 0;
}
