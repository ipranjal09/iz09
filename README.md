<div align="center">

# iz09

**A tiny robot that gets suspicious when you ignore it.**

Pronounced *i-jee* · Built by [ip09](https://github.com/ipranjal09)

<p align="center">
  <a href="https://ipranjal09.github.io/iz09/simulator/iz09.html">
    <img src="https://img.shields.io/badge/▶_TRY_IZ09_LIVE-FF692A?style=for-the-badge&logoColor=white" alt="Try iz09 Live" height="42">
  </a>
</p>

<p align="center">
  Experience iz09 directly in your browser.
  <br>
  No hardware. No installation. Just personality.
</p>

[Wire the board](hardware/WIRING.md) · [Explore the firmware](firmware/iz09/)

</div>

I wanted to see how much personality I could fit on a keychain. Turns out, two eyes and a little timing go a long way.

Tap the button and iz09 smiles. Tap twice and you get hearts. For the best demo, put it on your desk and leave it alone.

## Give it 90 seconds

On the physical keychain, start in Auto mode and keep your hands off the button. Here's what to watch for.

| Time since your last tap | What iz09 might do |
| --- | --- |
| 0–15 seconds | Look around, blink, maybe flash a smile. |
| 15–30 seconds | Get curious. Occasionally look confused. |
| 30–45 seconds | Get bored. This is your chance to catch the suspicious side-eye. |
| 45–60 seconds | Try to get your attention. There may be tears. |
| 60–90 seconds | Struggle to keep those eyes open. |
| 90 seconds onward | Fall asleep. Give it a tap to wake it up. |

The firmware picks expressions at random from a different set for each stage. Run the experiment twice and you might see two different little stories.

> Sleep is an animation. The ESP32-C3 stays awake.

## Meet all 15 expressions in your browser

Open [iz09.html](simulator/iz09.html) on GitHub, click **Download raw file**, then open the downloaded file in your browser. Everything runs locally.

Try **PET** first. Then hit **Play all** and see if you can tell *Sleepy* from *Sleeping* before you read the labels. The simulator previews the faces. The timeline above describes the hardware.

## One button, two ways to play

The keychain starts in **Auto**. Hold the button for **1.5 seconds** to switch to **Manual** and pick a face yourself.

| Gesture | Auto | Manual |
| --- | --- | --- |
| Tap | Make iz09 happy | Next expression |
| Double-tap | Show love | Previous expression |
| Hold for 1.5 seconds | Enter Manual | Return to Auto |

**Try this trick** · Switch to Manual, then double-tap. The list wraps backwards from Normal to Loading. Tap once to get back to Normal.

## Build your own

For a first test over USB, grab a **Seeed Studio XIAO ESP32-C3**, a **0.96-inch 128 × 64 SSD1306 I²C OLED**, a **momentary push button**, jumper wires and a USB-C data cable.

| OLED or button | XIAO ESP32-C3 |
| --- | --- |
| OLED VCC | 3V3 |
| OLED GND | GND |
| OLED SDA | D4 |
| OLED SCL | D5 |
| Button | D1 and GND |

The button uses the internal pull-up. On a four-leg switch, pick two pins that connect only when pressed. See the [wiring guide](hardware/WIRING.md) for diagnostics.

### First upload

1. Download the [project ZIP](https://github.com/ipranjal09/iz09/archive/refs/heads/main.zip) and extract it.
2. In Arduino IDE, install **esp32 by Espressif Systems** through Boards Manager.
3. In Library Manager, install **Adafruit SSD1306**, **Adafruit GFX Library** and **Adafruit BusIO**.
4. Open [iz09.ino](firmware/iz09/iz09.ino). Keep all seven header files in the same folder as the sketch.
5. Select **XIAO_ESP32C3**, enable **USB CDC On Boot**, choose the board's port and click **Upload**.

Watch for the boot animation, then double-tap to test the button. If the screen stays blank, open Serial Monitor at **115200 baud** and reset the board. If you see `OLED not detected!`, check SDA and SCL first. The sketch checks both `0x3C` and `0x3D`.

## Give yours a different personality

Want a more dramatic iz09? Open [Behaviour.h](firmware/iz09/Behaviour.h) and find `case BORED:`. Change the first threshold from `chance < 40` to `chance < 60`. Upload again and wait 30 seconds. Each time iz09 picks a bored expression, the chance of a suspicious look goes from 40% to 60%.

| If you want to change… | Start here |
| --- | --- |
| How a face looks and moves | [Emotions.h](firmware/iz09/Emotions.h) and [Eyes.h](firmware/iz09/Eyes.h) |
| How one expression becomes another | [Transition.h](firmware/iz09/Transition.h) |
| The startup sequence | [Boot.h](firmware/iz09/Boot.h) |
| Button timing or pin assignments | [Button.h](firmware/iz09/Button.h) and [Config.h](firmware/iz09/Config.h) |

---

[Enclosure notes](enclosure/README.md) · [Photo guide](media/README.md) · [Build history](CHANGELOG.md) · [GitHub guide](docs/GITHUB.md)

Inspired by the [TechTalkies OLED keychain](https://github.com/TechTalkies/Youtube-2/tree/f90d4e6f61c6f8787df574e91db0b8f905414196/123_Keychain).

