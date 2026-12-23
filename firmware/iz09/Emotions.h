#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "Eyes.h"

// ==========================================
// iz09 - Living Expression Engine
// Designed by ip09
// ==========================================

enum Emotion {
    NORMAL,
    HAPPY,
    ANGRY,
    SAD,
    SLEEPY,
    CURIOUS,
    EXCITED,
    LOVE,
    CONFUSED,
    DEAD,
    SLEEPING,
    SUSPICIOUS,
    SHOCKED,
    CRYING,
    LOADING,
    EMOTION_COUNT
};

// ==========================================
// HELPER FUNCTIONS
// ==========================================

inline void drawSmile(int width = 10,
                      int y = 54) {

    for (int i = -width; i <= width; i++) {

        display.fillCircle(
            64 + i,
            y - (i * i) / 20,
            1, 1
        );
    }
}

inline void drawFrown(int y = 49) {

    for (int i = -10; i <= 10; i++) {

        display.fillCircle(
            64 + i,
            y + (i * i) / 20,
            1, 1
        );
    }
}

inline void drawHeart(int x, int y, int size) {

    display.fillCircle(
        x - size, y, size, 1
    );

    display.fillCircle(
        x + size, y, size, 1
    );

    display.fillTriangle(
        x - 2 * size, y,
        x + 2 * size, y,
        x, y + 2 * size,
        1
    );
}

inline void drawHappyEyes(int x, int y) {

    for (int i = -14; i <= 14; i++) {

        display.fillCircle(
            x + i,
            y + (i * i) / 18,
            2, 1
        );
    }
}

inline void drawSparkle(int x, int y, int size) {

    display.drawFastHLine(
        x - size, y,
        2 * size + 1, 1
    );

    display.drawFastVLine(
        x, y - size,
        2 * size + 1, 1
    );

    display.fillCircle(x, y, 1, 1);
}

inline void drawTear(int x, int y) {

    display.fillCircle(x, y, 3, 1);

    display.fillTriangle(
        x - 3, y,
        x + 3, y,
        x, y - 7,
        1
    );
}

inline void animatedEye(int x, int y,
                        int w, int h,
                        int radius = 9) {

    if (h < 2) h = 2;

    radius = min(radius, h / 2);
    radius = min(radius, w / 2);

    display.fillRoundRect(
        x - w / 2,
        y - h / 2,
        w, h,
        radius, 1
    );
}

// ==========================================
// MAIN EXPRESSION ENGINE
// ==========================================

inline void drawEmotion(Emotion emotion,
                        unsigned long now,
                        int eyeHeight) {

    static Emotion previousEmotion =
        EMOTION_COUNT;

    static unsigned long emotionStart = 0;

    if (emotion != previousEmotion) {

        emotionStart = now;
        previousEmotion = emotion;
    }

    unsigned long elapsed = now - emotionStart;

    float t = elapsed / 1000.0f;

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);

    switch (emotion) {

        // ==================================
        // 01 - NORMAL
        // ==================================

        case NORMAL: {

            int leftH =
                eyeHeight + round(2 * sin(t * 2));

            int rightH =
                eyeHeight + round(2 * sin(t * 2 + 0.4));

            animatedEye(
                37 + eyeX,
                32 + eyeY,
                34, leftH
            );

            animatedEye(
                91 + eyeX,
                32 + eyeY,
                34, rightH
            );

            break;
        }

        // ==================================
        // 02 - HAPPY
        // ==================================

        case HAPPY: {

            int b1 = 6 * fabs(sin(t * 5));

            int b2 = 6 * fabs(sin(t * 5 + 0.4));

            drawHappyEyes(37, 23 - b1);
            drawHappyEyes(91, 23 - b2);

            drawSmile(
                11 + round(3 * sin(t * 4)),
                54 - b1 / 3
            );

            int cheek = 4 + round(2 * sin(t * 5));

            for (int i = 0; i < 3; i++) {

                display.drawLine(
                    12 + i * 4, 42,
                    15 + i * 4,
                    42 - cheek, 1
                );

                display.drawLine(
                    104 + i * 4, 42,
                    107 + i * 4,
                    42 - cheek, 1
                );
            }

            if (elapsed % 2200 < 800) {

                int s = 2 + 2 * fabs(sin(t * 7));

                drawSparkle(12, 13, s);
                drawSparkle(116, 13, s);
            }

            break;
        }

        // ==================================
        // 03 - ANGRY
        // ==================================

        case ANGRY: {

            int shake = 0;

            if (elapsed % 1800 < 650) {

                shake = round(2 * sin(t * 42));
            }

            int brow = round(3 * sin(t * 5));

            int h = 20 + round(3 * sin(t * 4));

            animatedEye(37 + shake, 33, 34, h, 5);
            animatedEye(91 + shake, 33, 34, h, 5);

            for (int i = 0; i < 4; i++) {

                display.drawLine(
                    17 + shake,
                    6 + i + brow,
                    56 + shake,
                    18 + i, 1
                );

                display.drawLine(
                    72 + shake,
                    18 + i,
                    111 + shake,
                    6 + i + brow, 1
                );
            }

            drawFrown(50 + shake);

            if ((elapsed / 350) % 2 == 0) {

                display.drawLine(115, 5, 119, 9, 1);
                display.drawLine(125, 5, 121, 9, 1);
                display.drawLine(115, 16, 119, 12, 1);
                display.drawLine(125, 16, 121, 12, 1);
            }

            break;
        }

        // ==================================
        // 04 - SAD
        // ==================================

        case SAD: {

            int droop = round(3 * sin(t * 2));

            int h = 19 + round(3 * sin(t * 2.5));

            animatedEye(37, 31 + droop, 34, h, 7);
            animatedEye(91, 31 + droop, 34, h, 7);

            for (int i = 0; i < 3; i++) {

                display.drawLine(
                    20, 16 + i + droop,
                    54, 6 + i, 1
                );

                display.drawLine(
                    74, 6 + i,
                    108, 16 + i + droop, 1
                );
            }

            drawFrown(50 + droop / 2);

            unsigned long cycle = elapsed % 3000;

            if (cycle < 1000) {

                drawTear(
                    26,
                    41 + cycle / 32
                );
            }

            break;
        }

        // ==================================
        // 05 - SLEEPY
        // ==================================

        case SLEEPY: {

            unsigned long cycle = elapsed % 4000;

            int h;

            if (cycle < 2500) {

                h = map(cycle, 0, 2500, 30, 4);
            }

            else if (cycle < 3200) {

                h = 4;
            }

            else if (cycle < 3400) {

                h = map(cycle, 3200, 3400, 4, 30);
            }

            else {

                h = 30;
            }

            int breath = round(2 * sin(t * 2));

            animatedEye(37, 30 + breath, 34, h);
            animatedEye(91, 30 + breath, 34, h);

            // Yawning

            if (cycle > 2100 && cycle < 3500) {

                float p = (cycle - 2100) / 1400.0f;

                int r = 3 + 5 * sin(p * PI);

                display.fillCircle(64, 52, r, 1);
                display.fillCircle(64, 52, r - 2, 0);
            }

            break;
        }

        // ==================================
        // 06 - CURIOUS
        // ==================================

        case CURIOUS: {

            float movement = sin(t * 2.5);

            int leftH = 30 + round(10 * movement);

            int rightH = 30 - round(10 * movement);

            int shift = round(5 * sin(t * 1.7));

            animatedEye(
                37 + shift,
                34,
                34,
                leftH
            );

            animatedEye(
                91 + shift,
                34,
                34,
                rightH
            );

            int browY = 8 + round(3 * sin(t * 4));

            if (movement > 0) {

                for (int i = 0; i < 3; i++) {

                    display.drawLine(
                        76 + shift,
                        browY + 5 + i,
                        105 + shift,
                        browY + i, 1
                    );
                }
            }

            else {

                for (int i = 0; i < 3; i++) {

                    display.drawLine(
                        23 + shift,
                        browY + i,
                        52 + shift,
                        browY + 5 + i, 1
                    );
                }
            }

            break;
        }

        // ==================================
        // 07 - EXCITED
        // ==================================

        case EXCITED: {

            int b1 = 9 * fabs(sin(t * 8));

            int b2 = 9 * fabs(sin(t * 8 + 0.5));

            animatedEye(
                37, 31 - b1,
                32, 27 + b1 / 2
            );

            animatedEye(
                91, 31 - b2,
                32, 27 + b2 / 2
            );

            drawSmile(13, 54 - b1 / 3);

            int s1 = 2 + 3 * fabs(sin(t * 8));

            int s2 = 2 + 3 * fabs(cos(t * 8));

            drawSparkle(10, 12, s1);
            drawSparkle(118, 12, s2);

            drawSparkle(12, 48, s2);
            drawSparkle(116, 48, s1);

            break;
        }

        // ==================================
        // 08 - LOVE
        // ==================================

        case LOVE: {

            // Double heartbeat

            unsigned long beat = elapsed % 1200;

            int size = 8;

            if (beat < 180) {

                size += 2 * sin(beat * PI / 180.0);
            }

            else if (beat >= 250 && beat < 450) {

                size += 2 * sin(
                    (beat - 250) * PI / 200.0
                );
            }

            int floatY = round(2 * sin(t * 3));

            drawHeart(35, 25 + floatY, size);
            drawHeart(93, 25 + floatY, size);

            drawSmile(10, 54);

            // Floating mini hearts

            for (int i = 0; i < 3; i++) {

                int y = 64 -
                    ((elapsed / 35 + i * 22) % 75);

                int x;

                if (i == 0) x = 7;
                else if (i == 1) x = 120;
                else x = 64;

                x += round(2 * sin(t * 3 + i));

                if (i != 2 || y < 38) {

                    drawHeart(x, y, 2);
                }
            }

            break;
        }

        // ==================================
        // 09 - CONFUSED
        // ==================================

        case CONFUSED: {

            int tilt = round(7 * sin(t * 3));

            int shift = round(4 * sin(t * 2));

            animatedEye(
                34 + shift,
                33 + tilt,
                30,
                27 - tilt,
                8
            );

            animatedEye(
                85 + shift,
                33 - tilt,
                30,
                27 + tilt,
                8
            );

            display.setTextSize(2);

            display.setCursor(
                111,
                9 + round(5 * sin(t * 4))
            );

            display.print("?");

            display.setTextSize(1);

            if ((elapsed / 700) % 2 == 0) {

                display.setCursor(6, 6);
                display.print("?");
            }

            display.fillRoundRect(
                58 + shift, 55,
                12, 3, 1, 1
            );

            break;
        }

        // ==================================
        // 10 - DEAD / OFFLINE
        // ==================================

        case DEAD: {

            int twitch = 0;

            if (elapsed % 2500 < 220) {

                twitch = random(-3, 4);
            }

            for (int i = 0; i < 4; i++) {

                display.drawLine(
                    22 + twitch, 15 + i,
                    50 + twitch, 43 + i, 1
                );

                display.drawLine(
                    50 + twitch, 15 + i,
                    22 + twitch, 43 + i, 1
                );

                display.drawLine(
                    76 - twitch, 15 + i,
                    104 - twitch, 43 + i, 1
                );

                display.drawLine(
                    104 - twitch, 15 + i,
                    76 - twitch, 43 + i, 1
                );
            }

            // Glitch effect

            if (elapsed % 2500 < 180) {

                for (int i = 0; i < 7; i++) {

                    display.drawFastHLine(
                        random(0, 95),
                        random(0, 64),
                        random(5, 32),
                        random(0, 2)
                    );
                }
            }

            display.drawFastHLine(54, 54, 20, 1);

            break;
        }

        // ==================================
        // 11 - SLEEPING
        // ==================================

        case SLEEPING: {

            int breath = round(3 * sin(t * 1.8));

            for (int i = -15; i <= 15; i++) {

                int y = 36 + breath - (i * i) / 40;

                display.fillCircle(37 + i, y, 2, 1);
                display.fillCircle(91 + i, y, 2, 1);
            }

            // Floating Zzz

            for (int i = 0; i < 3; i++) {

                int y = 25 -
                    ((elapsed / 130 + i * 10) % 34);

                int x = 89 + i * 12;

                if (y >= 0) {

                    display.setTextSize(
                        i == 2 ? 2 : 1
                    );

                    display.setCursor(x, y);

                    display.print(i == 0 ? "z" : "Z");
                }
            }

            display.setTextSize(1);

            // Breathing mouth

            int r = 3 + round(sin(t * 1.8));

            display.drawCircle(
                64, 50 + breath, r, 1
            );

            break;
        }

        // ==================================
        // 12 - SUSPICIOUS
        // ==================================

        case SUSPICIOUS: {

            float scan = sin(t * 1.7);

            int shift = round(11 * scan);

            int squint =
                10 + round(4 * sin(t * 3));

            animatedEye(
                37 + shift,
                34,
                34, squint, 4
            );

            animatedEye(
                91 + shift,
                34,
                34, squint, 4
            );

            int brow = round(2 * sin(t * 4));

            for (int i = 0; i < 3; i++) {

                display.drawLine(
                    20 + shift,
                    16 + brow + i,
                    54 + shift,
                    23 + i, 1
                );

                display.drawLine(
                    74 + shift,
                    23 + i,
                    108 + shift,
                    16 + brow + i, 1
                );
            }

            break;
        }

        // ==================================
        // 13 - SHOCKED
        // ==================================

        case SHOCKED: {

            int r = 17;

            if (elapsed < 400) {

                float progress = elapsed / 400.0f;

                r = 8 + round(
                    9 * (1 - pow(1 - progress, 3))
                );
            }

            else {

                r = 17 + round(2 * sin(t * 5));
            }

            int shake = round(2 * sin(t * 32));

            display.fillCircle(36, 25, r, 1);
            display.fillCircle(92, 25, r, 1);

            display.fillCircle(
                36 + shake, 25,
                r / 2, 0
            );

            display.fillCircle(
                92 + shake, 25,
                r / 2, 0
            );

            int mouth = 6 + round(2 * sin(t * 5));

            display.fillCircle(64, 52, mouth, 1);

            display.fillCircle(
                64, 52, mouth - 3, 0
            );

            // Surprise symbol

            if ((elapsed / 300) % 2 == 0) {

                display.setCursor(118, 4);
                display.print("!");
            }

            break;
        }

        // ==================================
        // 14 - CRYING
        // ==================================

        case CRYING: {

            int shake = round(2 * sin(t * 25));

            drawHappyEyes(37 + shake, 17);
            drawHappyEyes(91 + shake, 17);

            // Continuous tears

            for (int i = 0; i < 3; i++) {

                int y1 = 32 +
                    ((elapsed / 18 + i * 15) % 45);

                int y2 = 32 +
                    ((elapsed / 21 + i * 15) % 45);

                drawTear(26 + shake, y1);
                drawTear(102 + shake, y2);
            }

            // Trembling mouth

            int mouthH = 5 + round(3 * sin(t * 9));

            display.fillRoundRect(
                53 + shake,
                47,
                22, mouthH + 5,
                4, 1
            );

            display.fillRoundRect(
                56 + shake,
                49,
                16, mouthH,
                3, 0
            );

            break;
        }

        // ==================================
        // 15 - LOADING
        // ==================================

        case LOADING: {

            int orbit = 14 + round(2 * sin(t * 3));

            for (int i = 0; i < 8; i++) {

                float angle =
                    t * 5 + i * PI / 4;

                int x = round(orbit * cos(angle));

                int y = round(orbit * sin(angle));

                int r = 1 + i / 3;

                display.fillCircle(
                    37 + x,
                    29 + y,
                    r, 1
                );

                display.fillCircle(
                    91 + x,
                    29 + y,
                    r, 1
                );
            }

            // Animated loading dots

            int dots = (elapsed / 300) % 4;

            for (int i = 0; i < dots; i++) {

                display.fillCircle(
                    56 + i * 8,
                    55,
                    2, 1
                );
            }

            break;
        }

        default:

            drawEyes(eyeHeight);

            break;
    }

    display.setTextSize(1);
}