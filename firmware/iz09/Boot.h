#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "Eyes.h"

// Draw iz09 logo
inline void drawLogo(int offsetX = 0,
                     int offsetY = 0) {

    display.setTextSize(3);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(
        28 + offsetX,
        14 + offsetY
    );

    display.print("iz09");
}

// Main boot animation
inline void bootAnimation() {

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.display();

    // PHASE 1 - Pixel expansion

    for (int i = 0; i <= 60; i += 4) {

        display.clearDisplay();

        display.fillRect(
            64 - i,
            31,
            2 * i + 1,
            2,
            1
        );

        display.display();
        delay(20);
    }

    // PHASE 2 - Glitch reveal

    for (int i = 0; i < 10; i++) {

        display.clearDisplay();

        drawLogo(
            random(-4, 5),
            random(-2, 3)
        );

        for (int j = 0; j < 4; j++) {

            display.drawFastHLine(
                random(0, 90),
                random(8, 42),
                random(5, 35),
                random(0, 2)
            );
        }

        display.display();
        delay(25);
    }

    // PHASE 3 - Segmented loading bar

    for (int i = 0; i <= 12; i++) {

        display.clearDisplay();

        drawLogo();

        for (int j = 0; j < 12; j++) {

            int x = 17 + j * 8;

            if (j < i) {

                display.fillRect(
                    x, 47, 6, 5, 1
                );
            }

            else {

                display.drawRect(
                    x, 47, 6, 5, 1
                );
            }
        }

        display.display();
        delay(65);
    }

    // PHASE 4 - Creator branding

    display.clearDisplay();

    drawLogo();

    display.setTextSize(1);
    display.setCursor(16, 46);
    display.print("designed by ip09");

    display.display();

    delay(700);

    // PHASE 5 - Cinematic screen wipe

    for (int i = 0; i <= 32; i += 2) {

        display.fillRect(
            0, 0, 128, i, 0
        );

        display.fillRect(
            0, 64 - i, 128, i, 0
        );

        display.display();
        delay(12);
    }

    // PHASE 6 - Eyes opening

    eyeX = 0;
    eyeY = 0;

    for (int i = 0; i <= 20; i++) {

        float progress = i / 20.0f;

        float eased =
            1 - pow(1 - progress, 3);

        int height = 3 + eased * 37;

        display.clearDisplay();

        drawEyes(height);

        display.display();
        delay(20);
    }

    // PHASE 7 - First blink

    for (int h = 40; h >= 4; h -= 4) {

        display.clearDisplay();
        drawEyes(h);
        display.display();

        delay(8);
    }

    for (int h = 4; h <= 40; h += 4) {

        display.clearDisplay();
        drawEyes(h);
        display.display();

        delay(8);
    }

    // Restore default settings

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
}