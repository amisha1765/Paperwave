# Paperwave
### Custom RP2350-Based E-Reader

## Relevant Datasheets (temporary)
TFT: https://cdn-shop.adafruit.com/datasheets/ILI9341.pdf  

## Project Overview
[Brief description of Paperwave, its purpose, and what the device is designed to accomplish.]

## Project Objectives
- An ability to use SPI to communicate with a TFT LCD and display text from digital books.
- An ability to use SPI to read text and MP3 audio files from a MicroSD card.
- An ability to use PWM to control a NeoPixel LED strip that indicates reading progress and audio playback progress.
- An ability to use PIO to generate audio output from decoded MP3 files and play the audio through a speaker.

## Team Members & Contributions

### Member 1: Amisha Yadav 
**Role:** Audio Playback and SD Card Integration

**Contributions:**
- Responsible for implementing audio playback functionality and integrating the audio decoder.
- Worked on integrating the microSD card to access and retrieve stored audio files.
- Developed the audio-related components needed to support the device's Audio Mode.

**Components / Modules:**
- Audio decoder, Audio playback software, MicroSD card integration

### Member 2: Lisa Bhatkar
**Role:** TFT Display and Visual Interface Development

**Contributions:**
- Responsible for developing the TFT display functionality and visual interface.
- Worked on designing and implementing the different user interface screens, including the main menu, Reading Mode, and Audio Mode.
- Developed display functions to show content and provide visual feedback as users navigate the device.

**Components / Modules:**
- TFT display, Main menu and Reading/Audio interfaces, Display control functions

### Member 3: Youngeun Kwon
**Role:** Push Button Controls and User Interaction

**Contributions:**
- Implemented the push button driver to detect and process inputs from the five physical buttons.
- Developed GPIO interrupt handling, debouncing, and an event queue to ensure reliable button input detection.
- Tested button functionality using LEDs to verify that each button could independently detect press and release events.

**Components / Modules:**
- Five physical push buttons (UP, DOWN, LEFT, RIGHT, and SELECT), GPIO interrupt handling, Button debouncing and event queue

### Member 4: Sasha Sam
**Role:** LED Progress Bar Development and System Integration

**Contributions:**
- Responsible for developing the LED progress bar to visually represent reading or audio playback progress.
- Worked on implementing the LED strip control and progress indication functionality.
- Responsible for coordinating the integration of hardware and software modules into one functioning system.

**Components / Modules:**
- LED strip / progress bar, Progress indication software, Overall system integration

---

## Hardware Design

### PCB Design
[Description of the custom PCB, design decisions, and hardware integration.]

### Hardware Documentation
- [Schematic]
- [PCB Layout]
- [Additional hardware documentation]

---

## Software Design

### Development Environment
- Programming Language:
- IDE:
- Framework / SDK:
- Build System:

### Software Modules
| Module | Description | Developer |
|---|---|---|
| | | |
| | | |
| | | |
| | | |

### Software Architecture
[Description of the firmware architecture, communication protocols, and how the different modules interact.]

---

## System Integration
[Explain how the hardware and software components work together.]

## Testing & Validation
[Document individual component testing, integration testing, test results, and debugging.]

## Demonstration
[Add photos, videos, and demonstrations of the completed project.]

## Acknowledgments
[Recognize individuals, organizations, and resources that contributed to the project.]
