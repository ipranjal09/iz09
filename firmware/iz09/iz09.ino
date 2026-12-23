#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BUTTON_PIN D1

Adafruit_SSD1306 display(128, 64, &Wire, -1);

int eyeX = 0;
int eyeY = 0;
int targetX = 0;
int targetY = 0;

unsigned long nextBlink = 0;
unsigned long nextMove = 0;
unsigned long lastInteraction = 0;
unsigned long happyStart = 0;
unsigned long blinkStart = 0;
unsigned long lastFrame = 0;

bool blinking = false;
bool happy = false;
bool lastReading = HIGH;
bool buttonState = HIGH;
unsigned long debounceTime = 0;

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

void bootAnimation() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(41, 15);
  display.print("iz09");
  display.setTextSize(1);
  display.setCursor(43, 36);
  display.print("OS v1.0");
  display.drawRoundRect(14, 50, 100, 7, 3, 1);
  for (int i = 0; i <= 96; i += 4) {
    display.fillRoundRect(16, 52, i, 3, 1, 1);
    display.display();
    delay(25);
  }
  delay(300);
}

void drawEyes(int height) {
  int y = 32 - height / 2 + eyeY;
  int radius = min(9, height / 2);
  display.fillRoundRect(20 + eyeX, y, 34, height, radius, 1);
  display.fillRoundRect(74 + eyeX, y, 34, height, radius, 1);
}

void drawHappy() {
  for (int i = 0; i < 6; i++) {
    display.drawCircleHelper(37, 37, 15 - i, 3, 1);
    display.drawCircleHelper(91, 37, 15 - i, 3, 1);
  }
  // Cheeks
  for (int i = 0; i < 3; i++) {
    display.drawLine(12 + i * 4, 42, 15 + i * 4, 37, 1);
    display.drawLine(104 + i * 4, 42, 107 + i * 4, 37, 1);
  }
}

void drawSleepy() {
  display.fillRoundRect(20, 32, 34, 9, 4, 1);
  display.fillRoundRect(74, 32, 34, 9, 4, 1);
  display.setTextSize(1);
  int offset = (millis() / 300) % 4;
  display.setCursor(102, 16 - offset);
  display.print("z");
  display.setCursor(112, 8 - offset);
  display.print("Z");
}

void checkButton(unsigned long now) {
  bool reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    debounceTime = now;
  }
  if (now - debounceTime >= 30) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {
        happy = true;
        happyStart = now;
        lastInteraction = now;
        blinking = false;
        Serial.println("iz09 is happy!");
      }
    }
  }
  lastReading = reading;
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
  if (detectOLED(D8, D9)) {
    Serial.println("OLED found on D8/D9");
  } else if (detectOLED(D4, D5)) {
    Serial.println("OLED found on D4/D5");
  } else {
    Serial.println("OLED not detected!");
    while (true) {
      delay(1000);
    }
  }
  bootAnimation();
  lastInteraction = millis();
  nextBlink = millis() + 2500;
  nextMove = millis() + 1500;
}

void loop() {
  unsigned long now = millis();
  checkButton(now);
  if (now - lastFrame < 33) return;
  lastFrame = now;
  display.clearDisplay();

  if (happy && now - happyStart >= 1800) {
    happy = false;
    nextBlink = now + 2000;
  }
  if (happy) {
    drawHappy();
  } else if (now - lastInteraction >= 30000) {
    drawSleepy();
  } else {
    updateMovement(now);
    if (!blinking && (long)(now - nextBlink) >= 0) {
      blinking = true;
      blinkStart = now;
    }
    int height = 40;
    if (blinking) {
      unsigned long elapsed = now - blinkStart;
      if (elapsed < 100) {
        height = map(elapsed, 0, 100, 40, 3);
      } else if (elapsed < 200) {
        height = map(elapsed, 100, 200, 3, 40);
      } else {
        blinking = false;
        nextBlink = now + random(2000, 6000);
      }
    }
    drawEyes(height);
  }
  display.display();
}
