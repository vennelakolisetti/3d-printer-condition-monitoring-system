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

This is a functional diagram, not a verified pin-level wiring schematic.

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

The documented design distinguishes normal, under-extrusion and over-extrusion states. Exact calibrated thresholds and verified performance data are not provided here.

## Physical prototype photographs

Actual assembled-prototype photographs are not present in the supplied design materials. Component illustrations and circuit drawings are not presented as photographs of the team's assembled hardware.
