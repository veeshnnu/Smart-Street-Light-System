# Smart Street Light System

A small embedded systems project I completed using an STM32 Blue Pill microcontroller. The idea was simple: street lights should turn on and off automatically based on sensor input instead of someone doing it manually, so electricity isn't wasted.

![Hardware setup](hardware.jpg)

##  Working demo

Covering the LDR sensor (simulating darkness) turns the street lights ON automatically.

[Watch the demo video](demo.mp4)

## How it works

- An **LDR (light sensor)** reads the ambient light level through the STM32's 12-bit ADC, averaging 10 samples per reading to ignore noise.
- When the light value drops below the ON threshold (darkness/night), all three LEDs turn **ON**.
- When daylight is detected (above the OFF threshold), the LEDs turn **OFF**.
- Separate ON/OFF thresholds (**hysteresis**) prevent flickering when the light level is near the threshold at dusk/dawn.
- Live LDR readings and day/night status are printed to the Serial Monitor for calibration.

## Hardware used

- STM32 Blue Pill (STM32F103C8T6)
- LDR light sensor module
- 3 LEDs (street light outputs)
- Breadboard and jumper wires

## Pin connections

| Component | STM32 Pin |
|-----------|-----------|
| LDR sensor (analog out) | PA0 |
| LED 1 | PA1 |
| LED 2 | PA2 |
| LED 3 | PA3 |

## Code

The full sketch is in [`smart_street_light.ino`](smart_street_light.ino). It is written in the Arduino style for STM32 (STM32duino). The `ON_THRESHOLD` (1800) and `OFF_THRESHOLD` (2200) values can be adjusted after checking actual LDR readings in the Serial Monitor.

## What I learned

- Microcontroller programming on STM32
- Sensor interfacing and analog input (ADC) reading
- Control logic based on real sensor values
- How hardware and software come together in a real system
