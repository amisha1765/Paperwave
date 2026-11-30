// push-button functionality
// GPIO, interrupts, debounce, event queue

#include "buttons.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"
#include <stdio.h>

// GPIO pins corresponding to each button
static const uint button_pins[NUM_BUTTONS] = {
    BTN_UP,
    BTN_DOWN,
    BTN_LEFT,
    BTN_RIGHT,
    BTN_SELECT
};

// Button event queue
#define QUEUE_SIZE 16

static volatile ButtonEvent event_queue[QUEUE_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;

// Debouncing
#define DEBOUNCE_US 30000

static uint32_t last_press[NUM_BUTTONS] = {0};

// Push an event into the queue
static void button_push(ButtonEvent event) {

    uint8_t next = (head + 1) % QUEUE_SIZE;

    // Queue full: discard new event
    if (next == tail) {
        return;
    }

    event_queue[head] = event;
    head = next;
}

// Retrieve an event from the queue
bool buttons_get_event(ButtonEvent *event) {

    // Queue empty
    if (head == tail) {
        return false;
    }

    *event = event_queue[tail];

    tail = (tail + 1) % QUEUE_SIZE;

    return true;
}

// GPIO interrupt callback
// when button is pressed, it detects the falling edge ->
// ISR identifies which GPIO triggered interrupt ->
// checks debounce interval ->
// places corresponding button event into queue
static void button_isr(uint gpio, uint32_t events) {

    if (!(events & GPIO_IRQ_EDGE_FALL)) {
        return;
    }

    uint32_t current_time = time_us_32();

    // Identify which button was pressed
    for (int i = 0; i < NUM_BUTTONS; i++) {

        if (gpio == button_pins[i]) {

            // Debounce: prevents repeated events
            if (last_press[i] != 0 &&
                (uint32_t)(current_time - last_press[i])
                    < DEBOUNCE_US) {
                return;
            }

            last_press[i] = current_time;

            // Push corresponding button event
            button_push((ButtonEvent)i);

            return;
        }
    }
}

// Initialize push buttons
void buttons_init(void) {

    for (int i = 0; i < NUM_BUTTONS; i++) {

        uint gpio = button_pins[i];

        // Initialize GPIO
        gpio_init(gpio);

        // Configure as input
        gpio_set_dir(gpio, GPIO_IN);

        // Enable internal pull-up
        gpio_pull_up(gpio);
    }

    // Configure interrupt callback for first button
    gpio_set_irq_enabled_with_callback(
        BTN_UP,
        GPIO_IRQ_EDGE_FALL,
        true,
        &button_isr
    );

    // Enable interrupts for remaining buttons
    for (int i = 1; i < NUM_BUTTONS; i++) {

        gpio_set_irq_enabled(
            button_pins[i],
            GPIO_IRQ_EDGE_FALL,
            true
        );
    }
}
