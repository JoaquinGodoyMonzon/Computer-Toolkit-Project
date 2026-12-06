# TrashTalk — Wiring Documentation

## Microcontroller

Arduino UNO R3

## Power Distribution

| Arduino | Breadboard |
|---|---|
| 5V | Positive rail |
| GND | Negative rail |

## HC-SR04 Ultrasonic Sensor

Measures distance and estimates bin fullness.

| Sensor Pin | Connection |
|---|---|
| VCC | 5V |
| TRIG | D9 |
| ECHO | D10 |
| GND | GND |

## DHT11 Temperature and Humidity Sensor

Measures temperature and relative humidity.

| Sensor Pin | Connection |
|---|---|
| Signal | D2 |
| VCC | 5V |
| GND | GND |

## LDR Light Sensor

Detects lid openings based on light intensity.

| Component | Connection |
|---|---|
| LDR first leg | 5V |
| LDR second leg | A0 |
| 10kΩ resistor | A0 to GND |

The LDR and resistor form a voltage divider.

## SW-520D Tilt Switch

Detects changes in bin orientation.

| Component | Connection |
|---|---|
| First leg | GND |
| Second leg | D3 |

The Arduino uses its internal pull-up resistor.

## LED Indicators

Display the estimated fullness of the bin.

| LED | Arduino Pin | Fullness |
|---|---|---|
| Green | D7 | Below 50% |
| Yellow | D5 | 50% to below 80% |
| Red | D6 | 80% and above |

Each LED uses a series resistor to limit current.
The short legs are connected to GND.

The green LED is connected directly to Arduino GND.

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
| Empty distance | 20 cm |
| Full distance | 3 cm |
| Light threshold | 250 |
| Warning threshold | 50% |
| Full threshold | 80% |
| Serial baud rate | 9600 |
| Measurement interval | 2 seconds |

Calibration values will be verified after the
physical prototype is constructed.