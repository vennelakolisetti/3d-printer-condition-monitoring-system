# Hardware and prototype explanation

## Sensing node

The XIAO SAMD21 master collects temperature and humidity from the DHT20 and reads the rotary angle sensor. The rotary input represents mechanical variation; it is not a calibrated filament flow meter.

## Actuation node

A second XIAO SAMD21 receives status information over SPI. The OLED provides operator feedback, while the servo represents a mechanical corrective action.

## Functional connections

```mermaid
flowchart TD
  A[DHT20] --> B[Master SAMD21]
  C[Rotary angle sensor] --> B
  B -->|SPI: clock, data and select| D[Slave SAMD21]
  D --> E[OLED]
  D --> F[Servo]
```

This is a functional diagram. Pin numbers are in the [README](../README.md#pin-mapping).

## Operating sequence

```mermaid
flowchart TD
  A[Initialize peripherals] --> B[Acquire sensor readings]
  B --> C[Evaluate thresholds]
  C --> D[Classify condition]
  D --> E[Transmit status over SPI]
  E --> F[Update display and actuator]
  F --> B
```

The documented design distinguishes normal, under-extrusion and over-extrusion states. The thresholds are listed in the [README](../README.md#communication-and-scheduling). They are demonstration values, not calibrated against a real printer.

## Prototype photographs

| Normal extrusion | Over-extrusion warning |
|---|---|
| ![Prototype showing normal extrusion](../images/prototype_normal.jpg) | ![Prototype showing an over-extrusion warning](../images/prototype_over_extrusion.jpg) |
