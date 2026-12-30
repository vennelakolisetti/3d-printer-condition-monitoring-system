# 3D Printer Condition Monitoring System

Distributed embedded condition monitoring for extrusion stability in Fused Deposition Modelling (FDM) additive manufacturing.

**Academic project:** EG7018 — Embedded Systems for Condition Monitoring and Control, University of Leicester. Team 6: Vennela Kolisetti and Sai Aditya Pallela.

## Overview

The prototype explores how environmental and mechanical sensing, cooperative task scheduling and distributed actuator control can support Industry 4.0 manufacturing. It models conditions associated with under-extrusion and over-extrusion rather than directly measuring molten filament flow.

## System architecture

```mermaid
flowchart LR
  T[DHT20 temperature and humidity] --> M[XIAO SAMD21 master]
  R[Rotary angle sensor] --> M
  L[Light sensor and button] --> M
  M -->|SPI| S[XIAO SAMD21 slave]
  S -->|I2C| O[OLED display]
  S --> V[Servo motor]
  S --> D[LED]
```

## Hardware and software

- Two Seeed Studio XIAO SAMD21 microcontrollers
- DHT20 temperature and humidity sensor
- Rotary angle sensor, light sensor and push button
- Servo motor, OLED display and LED
- Arduino C/C++, SPI, I2C, protothreads and SAMD21 SERCOM interrupts

## Firmware behaviour

| Task | Timing in supplied master template |
|---|---|
| Temperature and humidity | Approximately 10 seconds |
| Rotary angle | Approximately 6 seconds |
| Light measurement | Button press |
| SPI transmission | Incrementing byte, with a 500 ms loop delay |

The slave template receives SPI bytes through an interrupt handler, updates the servo and LED, and displays actuator state on the OLED. It also includes an I2C bus recovery routine.

## Design intent versus supplied firmware

The project report proposes threshold-based classification of normal, under-extrusion and over-extrusion conditions. The supplied firmware templates demonstrate sensing and communication separately: the master transmits an incrementing test byte rather than a sensor-derived fault flag. Full integration and hardware validation are therefore not claimed here. The slave template also assigns SPI and OLED I2C functions to overlapping pins; pin multiplexing requires verification before deployment.

## Future improvements

- Integrate calibrated sensor thresholds and explicit fault messages.
- Resolve shared-pin conflicts and verify bus reliability.
- Replace blocking loop delays with periodic scheduling.
- Validate the system against measured extrusion faults on a real printer.

## Repository status

Portfolio documentation is available. Firmware and supporting diagrams are pending publication. No open-source license has been selected.
