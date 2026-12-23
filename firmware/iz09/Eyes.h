#pragma once

#include <Adafruit_SSD1306.h>
#include "Config.h"

extern Adafruit_SSD1306 display;

extern int eyeX;
extern int eyeY;

// Draw both eyes
inline void drawEyes(int height) {

    int y = SCREEN_HEIGHT / 2 - height / 2 + eyeY;

    int radius = min(9, height / 2);

    // Left eye
    display.fillRoundRect(
        20 + eyeX,
        y,
        34,
        height,
        radius,
        SSD1306_WHITE
    );

    // Right eye
    display.fillRoundRect(
        74 + eyeX,
        y,
        34,
        height,
        radius,
        SSD1306_WHITE
    );
}