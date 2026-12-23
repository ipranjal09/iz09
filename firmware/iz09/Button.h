#pragma once

#include <Arduino.h>
#include "Config.h"

enum ButtonEvent {
    NONE,
    SINGLE_CLICK,
    DOUBLE_CLICK,
    LONG_PRESS
};

inline ButtonEvent checkButton(unsigned long now) {

    static bool lastReading = HIGH;
    static bool buttonState = HIGH;

    static unsigned long debounceTime = 0;
    static unsigned long pressTime = 0;
    static unsigned long lastRelease = 0;

    static bool waitingForSecond = false;
    static bool longPressDetected = false;

    const unsigned long debounceDelay = 30;
    const unsigned long doubleClickTime = 300;
    const unsigned long longPressTime = 1500;

    bool reading = digitalRead(BUTTON_PIN);

    // Detect raw input changes
    if (reading != lastReading) {
        debounceTime = now;
        lastReading = reading;
    }

    // Confirm stable button state
    if (now - debounceTime >= debounceDelay) {

        if (reading != buttonState) {

            buttonState = reading;

            // Button pressed
            if (buttonState == LOW) {

                pressTime = now;
                longPressDetected = false;
            }

            // Button released
            else {

                if (!longPressDetected) {

                    if (waitingForSecond) {
                        waitingForSecond = false;
                        return DOUBLE_CLICK;
                    }

                    waitingForSecond = true;
                    lastRelease = now;
                }
            }
        }
    }

    // Long press detection
    if (buttonState == LOW &&
        !longPressDetected &&
        now - pressTime >= longPressTime) {

        longPressDetected = true;
        waitingForSecond = false;

        return LONG_PRESS;
    }

    // Single click detection
    if (waitingForSecond &&
        buttonState == HIGH &&
        now - lastRelease >= doubleClickTime) {

        waitingForSecond = false;

        return SINGLE_CLICK;
    }

    return NONE;
}