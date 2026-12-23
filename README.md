# iz09 | OLED keychain

iz09 (pronounced I-Jee) is a pocket-sized robot built around a Seeed Studio XIAO ESP32-C3 and a 0.96-inch OLED. Its eyes wander and blink, smile when you press the button, and get sleepy after 30 seconds of inactivity.

## Flash Build 01

1. In Arduino IDE, install the ESP32 board package by Espressif Systems.
2. Install Adafruit SSD1306, Adafruit GFX Library and Adafruit BusIO through Library Manager.
3. Open [iz09.ino](firmware/iz09/iz09.ino). Keep it inside the matching iz09 directory.
4. Select XIAO_ESP32C3, enable USB CDC On Boot and choose the board's port.
5. Upload and watch for the iz09 OS v1.0 loading screen.

## Check the build

| Test | Expected result |
| --- | --- |
| Reset | Loading bar and two rounded eyes |
| Watch for a few seconds | Random movement and blinking |
| Press once | Happy eyes and cheeks for 1.8 seconds |
| Leave idle for 30 seconds | Sleepy eyes and floating Zs |
| Press again | Happy reaction resumes |

Sleepy mode is a display animation. The processor stays awake.

## Project files

- [Wiring and diagnostics](hardware/WIRING.md)
- [Enclosure notes](enclosure/README.md)
- [Project photos](media/README.md)
- [Build history](CHANGELOG.md)
- [First GitHub upload](docs/GITHUB.md)

Inspired by the [TechTalkies keychain project](https://github.com/TechTalkies/Youtube-2/tree/f90d4e6f61c6f8787df574e91db0b8f905414196/123_Keychain).
