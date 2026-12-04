
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "all_declare.h"
#include "buttonpress.h"

int main()
{
    stdio_init_all();

    spi_init(spi0, 40 * 1000 * 1000);
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);

    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);

    gpio_init(PIN_DC);
    gpio_set_dir(PIN_DC, GPIO_OUT);

    gpio_init(PIN_RST);
    gpio_set_dir(PIN_RST, GPIO_OUT);

    tft_init();


    buttons_init();

    int sel_cover = 1;
    int ave = 1;
    int page = 0;

    tft_highlight_cover(sel_cover);

    ButtonEvent event;

    while (1)
    {
        if (buttons_get_event(&event))
        {
            if (page == 0)
            {
                if (event == BUTTON_LEFT && sel_cover > 1)
                {
                    sleep_ms(200);
                    sel_cover--;
                    tft_highlight_cover(sel_cover);
                }
                else if (event == BUTTON_RIGHT)
                {
                    sleep_ms(200);
                    sel_cover++;
                    if (sel_cover > 5)
                        sel_cover = 1;

                    tft_highlight_cover(sel_cover);
                }
                else if (event == BUTTON_SELECT)
                {
                    ave = 1;
                    page = 1;
                    sleep_ms(200);

                    tft_av_show(sel_cover);
                    tft_highlight_av(ave);
                }
            }
            else if (page == 1)
            {
                sleep_ms(100);
                if (event == BUTTON_UP && ave > 1)
                {
                    //printf("UP PRESSED\n");
                    sleep_ms(200);
                    ave--;
                    tft_highlight_av(ave);
                }
                else if (event == BUTTON_DOWN && ave < 3)
                {
                    sleep_ms(200);
                    ave++;
                    tft_highlight_av(ave);
                }
                else if (event == BUTTON_SELECT)
                {
                    if (ave == 3)
                    {
                        page = 0;
                        tft_page_sel();
                        tft_highlight_cover(sel_cover);
                        sleep_ms(200);
                    }
                    else if (ave == 2)
                    {
                        // Display cover
                        tft_audio_show(sel_cover);
                        sleep_ms(200);

                    }
                    else if (ave == 1)
                    {
                        tft_fill(0xFFFF);
                        tft_set_orientation(0x88);
                        tft_draw_string(10, 20, "HELLO WORLD", 0x0000, 0xFFFF);
                        tft_draw_string(10, 40, "Hello, this is a test!",0x0000, 0xFFFF);
                        // Read function
                    }
                }
            }
        }

        sleep_ms(10);
    }
}
