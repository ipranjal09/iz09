# Prototype wiring

| Part | XIAO ESP32-C3 |
| --- | --- |
| OLED SDA | D4 / GPIO6 |
| OLED SCL | D5 / GPIO7 |
| OLED GND | GND |
| Button contact A | D1 / GPIO3 |
| Button contact B | BAT- (common ground) |

The button uses INPUT_PULLUP and reads LOW when pressed. Use contacts that connect only while pressed.

Build 01 uses a 128 x 64 SSD1306-compatible display. It checks addresses 0x3C and 0x3D on D8/D9 first, then D4/D5. Open Serial Monitor at 115200 baud and reset to check detection.

The prototype includes a LiPo, external charging board and slide switch. OLED supply wiring and the charging circuit have not been independently verified. This table covers signal wiring only.

[Seeed board documentation](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/)
