// Interprets button events



#include "app_handler.h"

// Current application state
typedef enum {
    MODE_READING,
    MODE_AUDIO
} AppMode;

typedef enum {
    SCREEN_MAIN_MENU,
    SCREEN_READING,
    SCREEN_AUDIO,
    SCREEN_TABLE_OF_CONTENTS
} AppScreen;

static AppMode current_mode = MODE_READING; // default
static AppScreen current_screen = SCREEN_MAIN_MENU; // default

void app_handle_button_event(ButtonEvent event)
{
    switch (current_screen)
    {
        case SCREEN_MAIN_MENU:
            // Handle startup mode selection
            break;

        case SCREEN_READING:
            switch (event)
            {
                case BUTTON_UP:
                    // Increase brightness
                    break;

                case BUTTON_DOWN:
                    // Decrease brightness
                    break;

                case BUTTON_LEFT:
                    // Previous page
                    break;

                case BUTTON_RIGHT:
                    // Next page
                    break;

                case BUTTON_SELECT:
                    // Open table of contents
                    break;
            }
            break;

        case SCREEN_AUDIO:
            switch (event)
            {
                case BUTTON_UP:
                    // Increase volume
                    break;

                case BUTTON_DOWN:
                    // Decrease volume
                    break;

                case BUTTON_LEFT:
                    // Rewind 10 seconds
                    break;

                case BUTTON_RIGHT:
                    // Forward 10 seconds
                    break;

                case BUTTON_SELECT:
                    // Pause / resume
                    break;
            }
            break;

        case SCREEN_TABLE_OF_CONTENTS:
            // Handle TOC navigation
            break;
    }
}