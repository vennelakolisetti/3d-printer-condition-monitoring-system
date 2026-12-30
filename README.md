# 3D Printer Condition Monitoring System

Distributed embedded condition monitoring for extrusion stability in Fused Deposition Modelling (FDM) additive manufacturing.

## Project overview

Academic engineering prototype developed for EG7018 — Embedded Systems for Condition Monitoring and Control, University of Leicester. The system demonstrates how environmental sensing, mechanical input, distributed communication and actuator control can support Industry 4.0 manufacturing.

## Problem statement

Under-extrusion and over-extrusion can reduce printed part quality and waste material. Environmental variation and mechanical disturbances can influence extrusion stability. This prototype models a monitoring and response mechanism rather than directly measuring molten filament flow.

## System architecture

```mermaid
flowchart LR
  T[DHT20 temperature and humidity] --> M[XIAO SAMD21 master]
  R[Rotary angle sensor] --> M
  M --> D[Master OLED sensor readings]
  M -->|SPI| S[XIAO SAMD21 slave]
  S --> O[OLED status display]
  S --> V[Servo motor]
```

## Hardware components

| Component | Function |
|---|---|
| Two Seeed XIAO SAMD21 boards | Distributed sensing and actuator control |
| DHT20 | Environmental temperature and humidity monitoring |
| Rotary angle sensor | Simulates mechanical variation |
| OLED display | Operator status feedback |
| Servo motor | Simulated corrective movement |

## Working principle

1. The master node acquires environmental and rotary sensor readings.
2. The design compares readings with predefined thresholds to classify normal, under-extrusion or over-extrusion conditions.
3. The master sends status information to the slave using SPI.
4. The slave updates the OLED and moves the servo to represent a corrective response.
5. The monitoring cycle repeats using a cooperative multi-rate scheduling strategy based on `millis()`.

## Communication and scheduling

The submitted project report documents 1 MHz SPI, mode 0, MSB first, and single-byte status messages. The master uses protothreads with nominal 5 s environmental and 3 s rotary sampling intervals. The slave uses SERCOM0 interrupt-driven reception and an I2C OLED health check.

| Status | Classification | Servo command |
|---|---|---|
| 1 | Temperature below 24 °C or angle below 30° | 90° |
| 2 | Otherwise, temperature above 30 °C or angle above 220° | 180° |
| 0 | Otherwise, normal | 0° |

Humidity is displayed but does not determine status. The documented sketches contain blocking delays; scheduling is not fully non-blocking. Slave SPI and OLED pin multiplexing requires verification.

## Firmware

- [Master sketch](src/master/master.ino): DHT20 and rotary sensing, OLED readings, protothreads and SPI transmission.
- [Slave sketch](src/slave/slave.ino): SERCOM0 SPI reception, OLED warnings, servo control and I2C recovery.

Open each sketch separately in Arduino IDE with the Seeed XIAO SAMD21 board support installed. Required headers include SPI, Wire, U8x8 (U8g2), DHT (DHT20-compatible), protothreads (`pt.h`) and Servo. Exact library versions have not been verified.

## Prototype documentation

The supplied design materials contain functional block diagrams, circuit illustrations and component images. Genuine prototype snapshots have been extracted from the team demonstration video; image upload and annotations are pending. See [hardware and prototype explanation](docs/hardware.md) for the documented design.

## Scope and limitations

This is a laboratory-scale simulation of extrusion-related conditions, not a validated closed-loop controller for an industrial printer. Both team firmware sketches are included. They have not been independently compiled or hardware-tested. No measured detection accuracy, response latency or production improvements are claimed.

## Future improvements

- Calibrate thresholds against measured extrusion behaviour.
- Validate communication and response timing on hardware.
- Integrate direct filament-flow sensing and test on a real printer.

The academic report and assessment materials are not included.
