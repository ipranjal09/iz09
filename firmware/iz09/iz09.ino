#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"
#include "Eyes.h"
#include "Button.h"
#include "Emotions.h"
#include "Boot.h"
#include "Transition.h"
#include "Behaviour.h"

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

int eyeX = 0;
int eyeY = 0;
int targetX = 0;
int targetY = 0;

unsigned long nextBlink = 0;
unsigned long nextMove = 0;
unsigned long lastInteraction = 0;
unsigned long blinkStart = 0;
unsigned long lastFrame = 0;

bool blinking = false;

Emotion currentEmotion = NORMAL;

// OLED detection
bool detectOLED(int sda, int scl) {
  Wire.begin(sda, scl);
  Wire.setClock(400000);
  uint8_t addresses[] = {0x3C, 0x3D};
  for (uint8_t address : addresses) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      if (display.begin(SSD1306_SWITCHCAPVCC, address, true, false)) {
        return true;
      }
    }
  }
  Wire.end();
  return false;
}
void updateMovement(unsigned long now) {
  if ((long)(now - nextMove) >= 0) {
    targetX = random(-13, 14);
    targetY = random(-6, 7);
    nextMove = now + random(1000, 3500);
  }
  if (eyeX < targetX) eyeX++;
  if (eyeX > targetX) eyeX--;
  if (eyeY < targetY) eyeY++;
  if (eyeY > targetY) eyeY--;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  randomSeed(esp_random());
  if (detectOLED(SDA_PIN, SCL_PIN)) {
    Serial.println("OLED connected!");
}
else {
    Serial.println("OLED not detected!");

    while (true) {
        delay(1000);
    }
}
  bootAnimation();
  lastInteraction = millis();
  lastBehaviourChange = lastInteraction;
  nextBlink = millis() + 2500;
  nextMove = millis() + 1500;
}

void loop() {

    unsigned long now = millis();

    ButtonEvent event = checkButton(now);

    // Handle interactions

    if (event != NONE) {

        lastInteraction = now;
        lastBehaviourChange = now;

        behaviour = ACTIVE;

        switch (event) {

            case SINGLE_CLICK:

                if (manualMode) {

                    Emotion next = (Emotion)(
                        (targetEmotion + 1)
                        % EMOTION_COUNT
                    );

                    startTransition(next);
                }

                else {

                    startTransition(HAPPY);

                    Serial.println("Pet received");
                }

                break;

            case DOUBLE_CLICK:

                if (manualMode) {

                    Emotion previous = (Emotion)(
                        (targetEmotion +
                        EMOTION_COUNT - 1)
                        % EMOTION_COUNT
                    );

                    startTransition(previous);
                }

                else {

                    startTransition(LOVE);

                    Serial.println("Love received");
                }

                break;

            case LONG_PRESS:

                manualMode = !manualMode;

                startTransition(NORMAL);

                if (manualMode) {

                    Serial.println("Manual Mode");
                }

                else {

                    Serial.println("Auto Mode");
                }

                break;

            default:

                break;
        }
    }

    // Update autonomous behaviour

    now = millis();

    updateBehaviour(now, lastInteraction);

    // Refresh time after transition requests

    now = millis();

    updateTransition(now, currentEmotion);

    // Frame rate control

    if (now - lastFrame < 33) return;

    lastFrame = now;

    display.clearDisplay();

    int height = 40;

    // Natural blinking

    if (currentEmotion == NORMAL &&
        transitionState == IDLE) {

        updateMovement(now);

        if (!blinking &&
            (long)(now - nextBlink) >= 0) {

            blinking = true;
            blinkStart = now;
        }

        if (blinking) {

            unsigned long elapsed =
                now - blinkStart;

            if (elapsed < 100) {

                height = map(
                    elapsed,
                    0, 100,
                    40, 3
                );
            }

            else if (elapsed < 200) {

                height = map(
                    elapsed,
                    100, 200,
                    3, 40
                );
            }

            else {

                blinking = false;

                nextBlink =
                    now + random(2000, 6000);
            }
        }
    }

    else {

        blinking = false;

        nextBlink = now + 2500;
    }

    // Draw final frame

    drawEmotion(currentEmotion, now, height);

    drawTransition(now);

    display.display();
}