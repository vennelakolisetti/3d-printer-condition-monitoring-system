# 3D Printer Condition Monitoring System

Distributed embedded condition monitoring for extrusion stability in Fused Deposition Modelling (FDM) additive manufacturing.

## Project overview

Team engineering prototype developed for EG7018 — Embedded Systems for Condition Monitoring and Control, University of Leicester. The system demonstrates how environmental sensing, mechanical input, distributed communication and actuator control can support Industry 4.0 manufacturing.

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
| Two OLED displays | Sensor readings (master) and status feedback (slave) |
| Servo motor | Simulated corrective movement |

## Working principle

1. The master node acquires environmental and rotary sensor readings.
2. The design compares readings with predefined thresholds to classify normal, under-extrusion or over-extrusion conditions.
3. The master sends status information to the slave using SPI.
4. The slave updates the OLED and moves the servo to represent a corrective response.
5. The monitoring cycle repeats using a cooperative multi-rate scheduling strategy based on `millis()`.

## Communication and scheduling

- **SPI link:** 1 MHz, mode 0, MSB first. The master sends one status byte per loop.
- **Master:** two protothreads sample the DHT20 every 5 s and the rotary sensor every 3 s.
- **Slave:** receives the status byte in a SERCOM0 interrupt and checks the OLED on the I2C bus every 500 ms, recovering the bus if the display stops responding.

| Status | Classification | Condition | Servo |
|---|---|---|---|
| 1 | Under-extrusion | Temperature below 24 °C or angle below 30° | 90° |
| 2 | Over-extrusion | Otherwise, temperature above 30 °C or angle above 220° | 180° |
| 0 | Normal | Otherwise | 0° |

Humidity is displayed but does not affect the status.

## Pin mapping

| Board | Signal | Pin |
|---|---|---|
| Master | Rotary angle sensor | A0 |
| Master | SPI slave select | D2 |
| Slave | SPI MOSI | D2 |
| Slave | SPI SCK | D3 |
| Slave | SPI MISO | D4 |
| Slave | SPI slave select | D5 |
| Slave | Servo | D0 |

The DHT20 and both OLED displays use I2C.

## Firmware

- [Master sketch](src/master/master.ino): DHT20 and rotary sensing, OLED readings, protothreads and SPI transmission.
- [Slave sketch](src/slave/slave.ino): SERCOM0 SPI reception, OLED warnings, servo control and I2C recovery.

Open each sketch separately in Arduino IDE with Seeed XIAO SAMD21 board support installed. Required libraries: SPI, Wire, U8g2 (for U8x8), a DHT library with DHT20 support, protothreads (`pt.h`) and Servo.

The slave waits for a USB serial connection at start-up, so open its serial monitor after powering it.

## Prototype

| Normal extrusion | Over-extrusion warning |
|---|---|
| ![Prototype showing normal extrusion](images/prototype_normal.jpg) | ![Prototype showing an over-extrusion warning](images/prototype_over_extrusion.jpg) |

In both photos the upper board is the master, connected to the rotary angle sensor on the left. The lower board is the slave, showing the received status on its OLED. The servo with the white horn is on the right of the second photo.

| Arduino IDE | Slave firmware and serial monitor |
|---|---|
| ![Master and slave sketches in Arduino IDE](images/arduino_ide.jpg) | ![Slave firmware with serial output](images/slave_firmware_serial.jpg) |

See the [hardware documentation](docs/hardware.md) for more detail.

## Scope and limitations

- This is a laboratory-scale simulation of extrusion conditions, not a validated controller for an industrial printer.
- Detection accuracy and response time have not been measured.
- The sketches contain some blocking delays, so scheduling is not fully non-blocking.
- On the slave, the SPI MISO and select signals share pins D4 and D5 with the OLED's I2C bus. Moving one of them to separate pins would make the design more robust.

## Future improvements

- Calibrate thresholds against measured extrusion behaviour.
- Measure communication and response timing on hardware.
- Integrate direct filament-flow sensing and test on a real printer.
