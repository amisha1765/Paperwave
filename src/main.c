#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "all_declare.h"


// // void button_inc(uint gpio, uint32_t events) {
// //     static int x = 1;

// //     if (gpio == NEXT) {
// //         tft_highlight_cover(x);

// //         x++;
// //         if (x > 5) x = 1;
// //     }
// // }
// void button_inc(uint gpio, uint32_t events) {
//     printf("Button interrupt! GPIO: %d\n", gpio);
// }
// void setup_button() {
//     gpio_init(NEXT);
//     gpio_set_dir(NEXT, GPIO_IN);
  

//     gpio_set_irq_enabled_with_callback(
//         NEXT,
//         GPIO_IRQ_EDGE_RISE,
//         true,
//         &button_inc
//     );
// }
int main()
{
    stdio_init_all();

    spi_init(spi0, 40 * 1000 * 1000);
    spi_set_format(spi0,8,SPI_CPOL_0,SPI_CPHA_0,SPI_MSB_FIRST);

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

     // Red screen
    tft_init();
   // tft_page_sel();

    int x = 1;
    tft_highlight_cover(x);
    setup_button();
   
ButtonEvent event;
int sel_cover =1;
int ave = 1;
int page =0;
while (1)
{
    if(buttons_get_event(&event)){
        if(event ==BTN_LEFT){
            sel_cover --;
            if(sel_cover <1){
                sel_cover =1;
            }
            tft_highlight_cover(sel_cover);
        }
        else if(event == BTN_RIGHT)
        {
            sel_cover ++;
            if(sel_cover>5){
                sel_cover =1;
            }
            tft_highlight_cover(sel_cover);
        }
        else if(event == BTN_SELECT)
        {
            ave= 1;
            page = 1;
            tft_av_show(sel_cover);
            tft_highlight_av(ave);
                    
        }
    }
    else if (page == 1) {
        if (event == BTN_UP) {
            ave--;
            if (ave < 1) {
                ave = 1;
            }
            tft_highlight_av(ave);
            }
            else if (event == BTN_DOWN) {
                ave++;
                if (ave > 3) {
                    ave = 3;
                }
                tft_highlight_av(ave);
            }
            else if (event == BTN_SELECT) {
                if (ave == 3) {
                    // Exit AV page
                    page = 0;
                    tft_page_sel();
                    tft_highlight_cover(sel_cover);
                }
                else if (ave == 2) {
                    // Display cover
                }
                else if (ave == 1) {
                    // Read function
                }
            }
        }
    }

            }
            
        }
        
    }
    // if (next_pressed)
    // {
    //     next_pressed = false;

    //     x++;
    //     if (x > 5) x = 1;

    //     tft_highlight_cover(x);
    // }

    // if (prev_pressed)
    // {
    //     prev_pressed = false;

    //     x--;
    //     if (x < 1) x = 1;

    //     tft_highlight_cover(x);
    // }

    // sleep_ms(10);
}
    // while (1)
    // {
    //     sleep_ms(100);
    // }
}