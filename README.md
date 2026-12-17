# Digispark IR to USB Remote Controller

Fourth project for the **Computer Structure and Language** course (Group 2).  
A hardware dongle based on the **Digispark (ATtiny85)** board that receives infrared (IR) signals from a standard remote control (NEC protocol) and converts them into standard USB keyboard commands (HID).

---

## Features & How It Works

1. **IR Signal Capture:** Receives infrared pulses from the remote control on pin `2` (`IR_PIN`).
2. **Precise Timing Measurement:** Measures the duration of each optical pulse with microsecond precision (`micros()`) to detect the start header and data bits of the NEC protocol.
3. **Decoding:** Determines whether each bit is `0` or `1` based on the HIGH pulse duration, extracting the 32-bit code and its command byte.
4. **USB HID Emulation:** Translates the extracted command into standard keyboard shortcuts sent to the computer without requiring any extra drivers.

---

## Key Mapping

| Command Code (Hex) | Action | Sent Shortcut (`DigiKeyboard`) |
| :---: | :--- | :--- |
| `0x15` | Volume Up | `Alt + Shift + =` |
| `0x07` | Volume Down | `Alt + Shift + -` |
| `0x40` | Next Track | `Ctrl + Alt + Right Arrow` |
| `0x44` | Previous Track | `Ctrl + Alt + Left Arrow` |
| `0x47` | Lock / Sleep Mode | `Super + L` |

*(Upon receiving a valid command, the onboard LED on pin `1` blinks for 50 ms.)*

---

## Hardware Connections

- **IR Receiver (Output):** Connected to pin `2` on the Digispark board (`#define IR_PIN 2`)
- **Indicator LED:** Pin `1` (onboard LED of the Digispark) (`#define LED_PIN 1`)

---

## Prerequisites & Usage

1. Install **Arduino IDE** and add the **Digistump AVR Boards** package (Digispark).
2. Ensure the `DigiKeyboard.h` library is available.
3. Open `digispark-code.ino` in Arduino IDE and select **Digispark (Default - 16.5mhz)**.
4. Upload the sketch to the board and plug it into a USB port.


