// push-button functionality
// GPIO, interrupts, debounce, event queue

#include "buttonpress.h"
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
// Stores button events detected by the GPIO interrupt handler
// until the main program is ready to process them.
// head: Index where the next event will be inserted
// tail: Index of the next event to be retrieved
// volatile is used because these variables can be modified
// asynchronously by the interrupt handler and main program.

#define QUEUE_SIZE 16

static volatile ButtonEvent event_queue[QUEUE_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;

// Debouncing
// last_press[] stores the timestamp of the most recently accepted press for each button.
#define DEBOUNCE_US 30000

static uint32_t last_press[NUM_BUTTONS] = {0};

// Push an event into the queue
// Called by the interrupt handler whenever a valid button press is detected.
static void button_push(ButtonEvent event) {

    uint8_t next = (head + 1) % QUEUE_SIZE;

    // Queue full: discard new event
    if (next == tail) {
        return;
    }
    // Store the button event and update the insertion position.
    event_queue[head] = event;
    head = next;
}

// Retrieve an event from the queue
// Called by the main program to check whether a button event is waiting to be processed.
bool buttons_get_event(ButtonEvent *event) {

    // Queue empty
    if (head == tail) {
        return false; // no event is available
    }
    // Retrieve the oldest event from the queue.
    *event = event_queue[tail];

    // Move the retrieval position forward.
    tail = (tail + 1) % QUEUE_SIZE;

    return true;
}

// GPIO interrupt callback
// when button is pressed, it detects the falling edge ->
// ISR identifies which GPIO triggered interrupt ->
// checks debounce interval ->
// places corresponding button event into queue
static void button_isr(uint gpio, uint32_t events) {

    // Ignore interrupts that are not caused by a falling edge.
    if (!(events & GPIO_IRQ_EDGE_FALL)) {
        return;
    }

    // Record the current time in microseconds.
    uint32_t current_time = time_us_32();

    // Identify which button was pressed
    for (int i = 0; i < NUM_BUTTONS; i++) {

        if (gpio == button_pins[i]) {

            // Debounce: prevents repeated events
            // Compare the current timestamp with the previous accepted press of this button.
            // If less than DEBOUNCE_US has passed, ignore the press
            if (last_press[i] != 0 &&
                (uint32_t)(current_time - last_press[i])
                    < DEBOUNCE_US) {
                return;
            }

            last_press[i] = current_time; // // Update the timestamp of the accepted button press.

            // Push corresponding button event
            button_push((ButtonEvent)i);

            return;
        }
    }
}

// Initialize push buttons
// Interrupt configuration:
// The first button (BTN_UP) registers the shared GPIO
// interrupt callback using gpio_set_irq_enabled_with_callback().
// The remaining buttons enable their falling-edge interrupts
// using gpio_set_irq_enabled().
// All five buttons use the same interrupt handler, button_isr().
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