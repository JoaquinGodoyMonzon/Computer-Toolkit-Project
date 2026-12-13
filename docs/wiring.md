
# TrashTalk — Wiring Documentation

## Microcontroller

Arduino UNO R3 compatible board (ELEGOO UNO R3).

## Power Distribution

| Arduino | Breadboard |
|---|---|
| 5V | Positive rail |
| GND | Negative rail |

## HC-SR04 Ultrasonic Sensor

Measures distance and estimates bin fullness.

The sensor is mounted underneath the lid, facing the bottom of the bin when closed.

| Sensor Pin | Connection |
|---|---|
| VCC | 5V |
| TRIG | D9 |
| ECHO | D10 |
| GND | GND |

Fullness measurements are intended to be taken with the lid closed.

## DHT11 Temperature and Humidity Sensor

Measures temperature and relative humidity inside the bin.

The sensor is mounted near the top of the interior wall.

| Sensor Pin | Connection |
|---|---|
| Signal | D2 |
| VCC | 5V |
| GND | GND |

## LDR Light Sensor

Measures ambient light intensity around the bin.

The sensor is positioned on the external breadboard.

| Component | Connection |
|---|---|
| LDR first leg | 5V |
| LDR second leg | A0 |
| 10kΩ resistor | A0 to GND |

The LDR and resistor form a voltage divider.

Arduino converts the analog voltage into a 10-bit digital value between 0 and 1023.

The relative light percentage is calculated by dividing the raw value by 1023 and multiplying by 100. This is a relative measurement, not a measurement in lux.

| Raw Light Level | Light Status |
|---|---|
| Below 250 | DARK |
| 250 and above | BRIGHT |

## SW-520D Tilt Switch

Detects changes in bin orientation.

The sensor is mounted on the exterior wall of the bin.

| Component | Connection |
|---|---|
| First leg | GND |
| Second leg | D3 |

The Arduino uses its internal pull-up resistor.

| Digital Reading | Bin Status |
|---|---|
| LOW | UPRIGHT |
| HIGH | TILTED |

## LED Indicators

Display the estimated fullness of the bin.

| LED | Arduino Pin | Default Fullness Range |
|---|---|---|
| Green | D7 | Below 50% |
| Yellow | D5 | 50% to below 80% |
| Red | D6 | 80% and above |

Each LED uses a 220Ω series resistor to limit current. The long leg connects to the corresponding Arduino output through the resistor. The short leg connects to GND.

The green and red LEDs connect to the negative breadboard rail on their ground side.

The yellow LED connects directly to Arduino GND on its ground side.

The fullness thresholds can be adjusted through the Node-RED dashboard.

## Arduino Pin Overview

| Pin | Function |
|---|---|
| D2 | DHT11 |
| D3 | Tilt switch |
| D5 | Yellow LED |
| D6 | Red LED |
| D7 | Green LED |
| D9 | Ultrasonic trigger |
| D10 | Ultrasonic echo |
| A0 | LDR |

## Current Calibration

| Parameter | Value |
|---|---|
| Empty distance | 7.43 cm |
| Full distance | 4.24 cm |
| Light threshold | 250 |
| Default warning threshold | 50% |
| Default full threshold | 80% |
| Adjustable warning threshold | 10–60% |
| Adjustable full threshold | 65–100% |
| Serial baud rate | 9600 |
| Measurement interval | 2 seconds |

The measurement interval is managed using millis().

The fullness calibration was established using measurements from the assembled prototype.

A distance of 4.24 cm represents the operationally full condition at which the bin should be emptied.

Fullness is an estimate based on distance rather than an exact measurement of waste volume.

Small changes in lid position and uneven waste surfaces can affect measurement accuracy.

## Wiring Diagram

![TrashTalk Wiring Diagram](wiring-diagram.png)

[Editable Wiring Diagram](wiring-diagram.drawio)

## Physical Prototype

The prototype uses a cardboard bin with a black exterior, internally mounted sensors and an external Arduino and breadboard.

### Exterior View

![TrashTalk Exterior](prototype-exterior.jpg)

### Interior View

![TrashTalk Interior](prototype-interior.jpg)
