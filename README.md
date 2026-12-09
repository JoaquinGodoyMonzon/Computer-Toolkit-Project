# TrashTalk — Smart Waste Management System

## Project Concept

TrashTalk is a smart trash bin designed to help cleaning
staff manage waste more efficiently.

Using an Arduino UNO and multiple sensors, the system
estimates bin fullness, monitors temperature and humidity,
detects lid openings and identifies bin movement.

Three LEDs indicate the current fullness status.

An interactive Node-RED dashboard displays real-time
measurements, historical fullness data and statistics.
Configurable alerts will help cleaning staff determine
when a bin needs emptying.

The prototype will be constructed using a recycled
cardboard box with the following dimensions:

- Width: 18.5 cm
- Height: 11 cm
- Depth: 15 cm
- Approximate capacity: 3.05 litres

## Target Tier

Tier 2 — 20/20

## Development Checklist

### Hardware

- [x] Arduino setup
- [x] Breadboard power distribution
- [x] Ultrasonic distance measurement
- [x] Bin fullness calculation
- [x] Temperature and humidity measurement
- [x] Light-based lid detection
- [x] Tilt detection
- [x] LED indicators
- [x] Cardboard box selection
- [ ] Physical bin construction
- [ ] Final sensor calibration

### Software and Dashboard

- [x] Serial communication
- [x] Node-RED integration
- [x] Basic regex data validation
- [x] Raw analog and converted measurements
- [x] Live gauges and charts
- [x] Live sensor status displays
- [x] Basic dashboard layout
- [x] Node-RED flow export
- [x] Basic statistics
- [x] Average fullness calculation
- [x] Maximum fullness calculation
- [x] Statistics reset
- [x] Moving average calculation
- [x] Initial filling rate implementation
- [ ] Filling rate timing correction
- [ ] Advanced statistics verification
- [ ] Extended data validation
- [ ] Two-way communication
- [ ] Adjustable alert thresholds
- [ ] Multiple dashboard pages
- [ ] Custom HTML and CSS
- [ ] Final system testing

### Documentation

- [x] Project concept
- [ ] Tier 2 requirements verification
- [x] Wiring documentation
- [ ] Wiring diagram
- [ ] Prototype photographs
- [ ] Running instructions
- [x] Statistics explanation
- [ ] Personal reflection
- [ ] Sources and AI disclosure

## Wiring Documentation

[View wiring documentation](docs/wiring.md)

## Node-RED Dashboard

[View Node-RED flow](node-red/flows.json)

The dashboard currently displays:

- Bin fullness gauge
- Temperature gauge
- Humidity gauge
- Fullness history chart
- Ultrasonic distance
- Raw light level
- Light percentage
- Lid status
- Bin status
- LED status
- Average fullness
- Maximum fullness
- Moving average
- Estimated filling rate

## Statistics

### Average Fullness

Calculates the sum of all valid fullness measurements
divided by the number of measurements received.

### Maximum Fullness

Records the highest valid fullness measurement received.

### Moving Average

Calculates the average of the latest 10 valid fullness
measurements, or fewer when insufficient readings exist.

This helps reduce the effect of sudden fluctuations
in ultrasonic sensor measurements.

### Estimated Filling Rate

Calculates the difference between the oldest and newest
fullness measurements in the moving window, divided
by the elapsed time in minutes.

The result is expressed in percentage points per minute.

A positive value indicates increasing fullness, while
a negative value indicates decreasing fullness.

### Statistics Reset

The dashboard includes a reset button that clears all
four stored statistics and restarts the calculations
with the next valid measurement.

Statistics are stored temporarily in Node-RED context
and are not permanently saved.

## Known Issues

- Occasional delays between physical LED changes
  and dashboard updates.
- Irregular measurement arrival times can produce
  unrealistically high estimated filling rates.
- Fullness and lid detection thresholds require final
  calibration after physical prototype construction.

## Sources and AI Assistance

ChatGPT has been used for troubleshooting,
practice code and wiring guidance.