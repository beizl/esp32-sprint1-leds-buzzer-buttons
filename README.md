# ESP32 alarm clock: LEDs, buzzer and buttons

Sprint 1 component demo for the air-quality alarm clock (ESP32, Arduino framework, PlatformIO).

## Components (`src/`)

| Component | Files | Purpose |
|---|---|---|
| StatusLed | `StatusLed.h`, `StatusLed.cpp` | Green / orange / red LED based on a CO₂ value |
| Buzzer | `Buzzer.h`, `Buzzer.cpp` | Active buzzer: on, off and non-blocking beeping |
| Button | `Button.h`, `Button.cpp` | Push button with debouncing, one event per press |

`main.cpp` is the example usage: a simulated CO₂ value drives the LEDs, and the
SET / STOP buttons start and silence a 10-second test alarm.

## Wiring

| Part | ESP32 pin |
|---|---|
| Green LED (220 Ω) | GPIO 25 |
| Orange LED (220 Ω) | GPIO 26 |
| Red LED (220 Ω) | GPIO 27 |
| Active buzzer | GPIO 13 |
| SET button (to GND) | GPIO 32 |
| STOP button (to GND) | GPIO 33 |

## Build and run

Open the folder in VS Code with PlatformIO, click Upload, then open the Serial Monitor (115200 baud).
