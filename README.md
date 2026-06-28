# OptimumPride

An Arduino-based sound board hidden inside the base of a [Flame Toys Optimus Prime](https://www.flame-toys.com/) model kit. Press a button, hear a random MP3. That's it. That's the project.

## Hardware

| Component | Part |
|-----------|------|
| Microcontroller | Seeeduino XIAO (SAMD21) |
| MP3 player | DFPlayer Mini |
| Power | 18650 Li-ion cell |
| Input | Momentary push button |
| Output | DFPlayer Mini audio out + 2 LEDs |

### Wiring

| XIAO Pin | Connected To |
|----------|-------------|
| A1 | Button (other leg to GND) |
| A9 | Model LED |
| A10 | Playing LED |
| TX (Serial1) | DFPlayer Mini RX (via 1kΩ resistor) |
| RX (Serial1) | DFPlayer Mini TX |

The DFPlayer Mini's SPK1/SPK2 pins connect directly to a small speaker. Power the DFPlayer from 3.3V or 5V; consult your specific breakout for details.

## How It Works

The XIAO spends most of its time in deep sleep, drawing minimal current from the 18650. When the button is pressed, the interrupt wakes the board, a random track is played from the SD card in the DFPlayer Mini, both LEDs light up for the duration, and the board goes back to sleep when the track finishes.

Load your MP3s onto a microSD card in the root directory, named sequentially (`0001.mp3`, `0002.mp3`, etc.) as required by the DFPlayer Mini.

## Software Dependencies

Install these via the Arduino Library Manager:

- **DFPlayer Mini Mp3** by Makuna
- **Arduino Low Power** by Arduino
- **RTCZero** by Arduino

Board support: add Seeed SAMD boards via `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json` in Arduino IDE preferences, then install **Seeed SAMD Boards**.

## Building & Uploading

**Arduino IDE:** open `OptimumPride.ino`, select *Seeeduino XIAO* under *Seeed SAMD (32-bits ARM Cortex-M0+) Boards*, and click Upload.

**arduino-cli:**
```bash
arduino-cli compile --fqbn Seeeduino:samd:seeed_XIAO_m0 OptimumPride.ino
arduino-cli upload -p /dev/cu.usbmodem1101 --fqbn Seeeduino:samd:seeed_XIAO_m0 OptimumPride.ino
```

## Power Notes

The XIAO disables USB and enters deep sleep between button presses. The DFPlayer Mini is the main source of idle current drain (~20–40 mA even when not playing) and is a candidate for future improvement via hardware power-gating with a MOSFET.

The XIAO's onboard green power LED is wired directly to the power rail and draws ~1–2 mA continuously regardless of sleep state. Desoldering it is an option if battery life becomes a priority.

## License

MIT
