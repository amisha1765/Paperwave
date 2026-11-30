
#include <stdio.h>
#include "pico/stdlib.h"
#include "buttons.h"

int main() {

    stdio_init_all();

    sleep_ms(2000);

    printf("Push Button Test\n");

    buttons_init();

    ButtonEvent event;

    while (true) {

        if (buttons_get_event(&event)) {

            switch (event) {

                case BUTTON_UP:
                    printf("UP pressed\n");
                    break;

                case BUTTON_DOWN:
                    printf("DOWN pressed\n");
                    break;

                case BUTTON_LEFT:
                    printf("LEFT pressed\n");
                    break;

                case BUTTON_RIGHT:
                    printf("RIGHT pressed\n");
                    break;

                case BUTTON_SELECT:
                    printf("SELECT pressed\n");
                    break;
            }
        }
    }

    return 0;
}
