# ESP32-Embedded-Tetris

This project implements a falling-block puzzle game on an ESP32, displayed on an 8×8 LED matrix and controlled through two input buttons.  
It demonstrates real-time embedded programming concepts such as display multiplexing, input polling, collision detection, state machines, and game loop timing.

---

## Features
- Real-time LED matrix scanning via GPIO control
- Deterministic piece descent and movement
- Horizontal movement via dual-button input control
- Collision handling and block stacking
- Full-row detection and clearing
- Win/Loss state evaluation and end-screen rendering
- Fully implemented using FreeRTOS task scheduling

---

## Hardware Requirements

| Component | Description |
|---------|-------------|
| ESP32 Development Board | Any ESP32-WROOM or DevKit variant |
| 8×8 LED Matrix | Common Cathode or Common Anode |
| 2 Push Buttons | For left/right movement |
| Jumper Wires | For GPIO interconnections |
| Optional resistors | Depending on matrix configuration |

> If you specify whether your matrix is **Common Cathode** or **Common Anode**, a wiring diagram can be generated.

---

## Project Structure
