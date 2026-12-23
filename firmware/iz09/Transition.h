#pragma once

#include <Arduino.h>
#include "Emotions.h"

enum TransitionState {
    IDLE,
    CLOSING,
    CLOSED,
    OPENING
};

static TransitionState transitionState = IDLE;

static Emotion targetEmotion = NORMAL;

static unsigned long transitionStart = 0;

static const unsigned long CLOSE_TIME = 150;
static const unsigned long HOLD_TIME = 70;
static const unsigned long OPEN_TIME = 120;

inline void startTransition(Emotion nextEmotion) {

    targetEmotion = nextEmotion;

    transitionState = CLOSING;

    transitionStart = millis();
}
inline void updateTransition(
    unsigned long now,
    Emotion &currentEmotion
) {

    unsigned long elapsed = now - transitionStart;

    switch (transitionState) {

        case IDLE:
            break;

        case CLOSING:

            if (elapsed >= CLOSE_TIME) {

                transitionState = CLOSED;
                transitionStart = now;

                currentEmotion = targetEmotion;
            }

            break;

        case CLOSED:

            if (elapsed >= HOLD_TIME) {

                transitionState = OPENING;
                transitionStart = now;
            }

            break;

        case OPENING:

            if (elapsed >= OPEN_TIME) {

                transitionState = IDLE;
            }

            break;
    }
}
inline void drawTransition(unsigned long now) {

    if (transitionState == IDLE) return;

    unsigned long elapsed = now - transitionStart;

    float progress = 0;

    switch (transitionState) {

        case CLOSING:

            progress = (float)elapsed / CLOSE_TIME;

            progress = progress * progress;

            break;

        case CLOSED:

            progress = 1.0f;

            break;

        case OPENING:

            progress = (float)elapsed / OPEN_TIME;

            progress = 1.0f - progress;

            progress = progress * progress;

            break;

        default:
            return;
    }

    progress = constrain(progress, 0.0f, 1.0f);

    int cover = progress * (SCREEN_HEIGHT / 2);

    // Upper eyelid
    display.fillRect(
        0,
        0,
        SCREEN_WIDTH,
        cover,
        SSD1306_BLACK
    );

    // Lower eyelid
    display.fillRect(
        0,
        SCREEN_HEIGHT - cover,
        SCREEN_WIDTH,
        cover,
        SSD1306_BLACK
    );

    // Closed eyes
    if (transitionState == CLOSED) {

        display.fillRoundRect(
            20, 30, 34, 4, 2, 1
        );

        display.fillRoundRect(
            74, 30, 34, 4, 2, 1
        );
    }
}