# TrashTalk — Smart Waste Management System

## Project Concept

TrashTalk is a smart trash bin designed to help cleaning
staff manage waste more efficiently.

Using an Arduino UNO and multiple sensors, the system
estimates bin fullness, monitors temperature and humidity,
detects lid openings and identifies bin movement.

Three LEDs indicate the current fullness status.

An interactive Node-RED dashboard displays real-time
measurements and historical fullness data. Statistics
and configurable alerts will help cleaning staff
determine when a bin needs emptying.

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
- [ ] Extended data validation
- [ ] Basic statistics
- [ ] Advanced statistics
- [ ] Statistics reset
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
- [ ] Statistics explanation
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

## Sources and AI Assistance

ChatGPT has been used for troubleshooting,
practice code and wiring guidance.