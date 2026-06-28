# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

OptimumPride is an Arduino sketch for a button-triggered MP3 player device. When a button press wakes the device from deep sleep, it plays a random MP3 track from a DFPlayer Mini module's SD card, illuminates two LEDs for the duration, then returns to deep sleep.

## Hardware

- **Target board**: Seeeduino XIAO (SAMD21)
- **DFPlayer Mini**: Connected via `Serial1` (UART); plays MP3s from SD card
- **Button**: `A1` — interrupt-driven wake from deep sleep (`FALLING` trigger, pin held HIGH via `INPUT_PULLUP`)
- **LEDs**: `A9` (MODEL_LED), `A10` (PLAYING_LED) — driven HIGH during playback

## Libraries Required

- `DFMiniMp3` — DFPlayer Mini driver
- `RTCZero` — RTC (included but not currently used)
- `ArduinoLowPower` — deep sleep / wake interrupt

## Build & Upload

Using `arduino-cli` (preferred for command-line work):

```bash
# Compile
arduino-cli compile --fqbn Seeeduino:samd:seeed_XIAO_m0 OptimumPride.ino

# Upload (replace /dev/cu.usbmodem* with actual port)
arduino-cli upload -p /dev/cu.usbmodem1101 --fqbn Seeeduino:samd:seeed_XIAO_m0 OptimumPride.ino

# Monitor serial output (115200 baud)
arduino-cli monitor -p /dev/cu.usbmodem1101 -c baudrate=115200
```

Alternatively, open `OptimumPride.ino` in the Arduino IDE and use Sketch > Upload.

## Code Architecture

The sketch is a single file (`OptimumPride.ino`) with three logical parts:

1. **`Mp3Notify` class** — static callback class required by the `DFMiniMp3` template. Handles `OnPlayFinished` (sets `playing = false` to exit the playback loop), plus error/source-change notifications to Serial.

2. **`setup()`** — initializes Serial, DFPlayer (volume 25, no repeat), configures pins, and attaches the button as a wake interrupt via `LowPower.attachInterruptWakeup`.

3. **`loop()`** — calls `sleep()` (blocks in deep sleep until button interrupt), reinitializes the DFPlayer on wake, plays a random track, polls `dfmp3.loop()` every 10 ms until `OnPlayFinished` fires, then stops the player and turns off LEDs.

The global `playing` flag bridges the `Mp3Notify` callback and the main loop's wait condition.

## Power Management

The DFPlayer Mini is the dominant idle current draw (~20–40 mA even when not playing). The current approach uses the DFPlayer's software sleep command (`dfmp3.sleep()`) before entering deep sleep, and resets it (`dfmp3.reset()`) on wake with a 2-second reinit delay before playback begins.

If software sleep proves insufficient, the next step is hardware power-gating: a P-channel MOSFET or load-switch IC between the power rail and DFPlayer VCC, controlled by a XIAO GPIO. This cuts DFPlayer current to essentially zero but requires the same ~2-second reinit delay on every button press and adds a hardware change.
