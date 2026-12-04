#include "all_declare.h"


volatile bool next_pressed = false;
volatile bool prev_pressed = false;

// Button interrupt callback
void button_inc(uint gpio, uint32_t events)
{
    if (gpio == NEXT) {
        next_pressed = true;
    }
    else if (gpio == PREV) {
        prev_pressed = true;
    }
}

// Set up button interrupt
void setup_button(void)
{
    gpio_init(NEXT);
    gpio_set_dir(NEXT, GPIO_IN);
    gpio_pull_up(NEXT);
    gpio_init(PREV);
    gpio_set_dir(PREV, GPIO_IN);
    gpio_pull_up(PREV);

    gpio_set_irq_enabled_with_callback(
        NEXT,
        GPIO_IRQ_EDGE_RISE,
        true,
        &button_inc
    );
    gpio_set_irq_enabled(PREV, GPIO_IRQ_EDGE_RISE, true);
}