// Button definitions and declarations
// defines the button names, event types, and functions


#ifndef BUTTONS_H
#define BUTTONS_H

#include "pico/stdlib.h"
#include <stdbool.h>

// GPIO assignments
#define BTN_UP      2
#define BTN_DOWN    3
#define BTN_LEFT    4
#define BTN_RIGHT   5
#define BTN_SELECT  6

#define NUM_BUTTONS 5

// Button event identifiers
typedef enum {
    BUTTON_UP,
    BUTTON_DOWN,
    BUTTON_LEFT,
    BUTTON_RIGHT,
    BUTTON_SELECT
} ButtonEvent;

// Initialize all push buttons
void buttons_init(void);

// Retrieve the next button event
// Returns true if an event is available
bool buttons_get_event(ButtonEvent *event);

#endif
