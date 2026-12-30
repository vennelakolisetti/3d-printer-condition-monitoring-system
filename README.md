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

SPI connects the two microcontroller nodes. The master initiates transfers and the slave handles output control. Periodic sensing and condition evaluation are separated from actuator updates to demonstrate distributed embedded design.

## Prototype documentation

The supplied design materials contain functional block diagrams, circuit illustrations and component images. Photographs of the assembled physical prototype have not yet been supplied. See [hardware and prototype explanation](docs/hardware.md) for the documented design.

## Scope and limitations

This is a laboratory-scale simulation of extrusion-related conditions, not a validated closed-loop controller for an industrial printer. Final firmware is not included in this repository. No measured detection accuracy, response latency or production improvements are claimed.

## Future improvements

- Calibrate thresholds against measured extrusion behaviour.
- Validate communication and response timing on hardware.
- Integrate direct filament-flow sensing and test on a real printer.

The academic report and assessment materials are not included.
