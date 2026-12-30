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

## Real hardware prototype and demonstration

### 1. Connected physical prototype

**Hardware highlights:** Two powered XIAO controller assemblies, integrated OLED displays, jumper wiring and a rotary angle sensor (black shaft on the left). The upper assembly is connected to the rotary input; the lower display provides condition feedback.

### 2. Firmware development environment

**Software highlights:** Arduino IDE windows on the laptop show the development environment used for the master and slave sketches. The firmware implements sensor acquisition, threshold classification and SPI communication.

### 3. Slave firmware and serial debugging

**Software highlights:** The closer laptop view shows Arduino source code and serial monitor output. The slave firmware handles received status bytes, OLED messages and servo commands. The photograph does not establish measured timing or accuracy.

### 4. Physical integration and actuator demonstration

**Hardware highlights:** The rotary sensor is visible on the left, controller assemblies in the centre and lower portion, and the servo with white horn on the right. Jumper wires connect the assemblies. The firmware maps normal, under-extrusion and over-extrusion conditions to 0°, 90° and 180° servo commands respectively.

### Hardware and software interaction

```mermaid
flowchart TD
 A[Physical sensor inputs] --> B[Master sensor acquisition]
 B --> C[Master OLED readings]
 B --> D[Threshold classification]
 D --> E[SPI status byte]
 E --> F[Slave interrupt reception]
 F --> G[Slave OLED status]
 F --> H[Servo position command]
```

Original demonstration-video snapshots have been prepared for these four stages but are not yet hosted in the repository. See [hardware documentation](docs/hardware.md) for further details.

## Scope and limitations

This is a laboratory-scale simulation of extrusion-related conditions, not a validated closed-loop controller for an industrial printer. Both team firmware sketches are included. They have not been independently compiled or hardware-tested. No measured detection accuracy, response latency or production improvements are claimed.

## Future improvements

- Calibrate thresholds against measured extrusion behaviour.
- Validate communication and response timing on hardware.
- Integrate direct filament-flow sensing and test on a real printer.

The academic report and assessment materials are not included.
