# TrashTalk — Smart Waste Management System

*The Bin That Speaks Data*

## Project Concept

TrashTalk is a smart trash bin designed to help cleaning
staff manage waste more efficiently.

Using an Arduino UNO and multiple sensors, the system
estimates bin fullness, monitors temperature and humidity,
detects lid openings and identifies bin movement.

Three LEDs indicate the current fullness status.

An interactive Node-RED dashboard displays real-time
measurements, historical fullness data and statistics.
Adjustable alert thresholds allow cleaning staff to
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
- [x] Basic statistics
- [x] Average fullness calculation
- [x] Maximum fullness calculation
- [x] Statistics reset
- [x] Moving average calculation
- [x] Initial filling rate implementation
- [x] Arduino measurement timestamps
- [x] Filling rate timing correction
- [x] Advanced statistics verification
- [x] Extended data validation
- [x] Two-way communication
- [x] Adjustable alert thresholds
- [x] Active threshold feedback
- [x] Automatic slider synchronisation
- [x] Multiple dashboard pages
- [x] Custom HTML and CSS
- [x] Custom dashboard theme
- [x] TrashTalk dashboard branding
- [x] Improved dashboard layout
- [x] Fullness gauge colour configuration
- [ ] Dashboard timing troubleshooting
- [ ] Final system testing

### Documentation

- [x] Project concept
- [ ] Tier 2 requirements verification
- [x] Wiring documentation
- [ ] Wiring diagram
- [ ] Prototype photographs
- [x] Running instructions
- [x] Statistics explanation
- [ ] Personal reflection
- [x] Sources and AI disclosure

## Wiring Documentation

[View wiring documentation](docs/wiring.md)

## Node-RED Dashboard

[View Node-RED flow](node-red/flows.json)

The dashboard uses a custom forest-green theme inspired
by environmental sustainability.

Custom HTML and CSS templates provide consistent
TrashTalk branding across both dashboard pages.

### Page 1 — Live Monitoring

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

### Page 2 — Analytics & Controls

#### Fullness Statistics

- Average fullness
- Maximum fullness
- Moving average
- Estimated filling rate
- Statistics reset button

#### Alert Controls

- Warning threshold slider
- Full threshold slider
- Active warning threshold
- Active full threshold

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

Arduino measurement timestamps are used instead of
Node-RED message arrival times to improve accuracy.

The result is expressed in percentage points per minute.

A positive value indicates increasing fullness, while
a negative value indicates decreasing fullness.

### Statistics Reset

The dashboard includes a reset button that clears all
four stored statistics and restarts the calculations
with the next valid measurement.

Statistics are stored temporarily in Node-RED context
and are not permanently saved.

## Two-Way Communication

Arduino sends sensor measurements, LED status and active
threshold settings to Node-RED through serial communication.

Node-RED sends threshold adjustment commands back to
Arduino through the same serial connection.

### Adjustable Thresholds

- Warning threshold: 10–60%
- Full threshold: 65–100%
- Default warning threshold: 50%
- Default full threshold: 80%

The separate dashboard slider ranges prevent conflicting
threshold settings.

The LEDs respond according to the active thresholds:

- Green: below the warning threshold
- Yellow: at or above the warning threshold but below the full threshold
- Red: at or above the full threshold

Arduino reports its active thresholds back to the dashboard.

The sliders automatically synchronise with the reported
threshold values, including after an Arduino restart.

Threshold settings are temporarily stored and return
to their defaults when Arduino restarts.

The fullness gauge uses a consistent colour to avoid
misleading warnings when thresholds are adjusted.

The LED status display reports the actual alert status
determined by Arduino.

## Data Validation

Node-RED uses regular expressions and numerical range
checks to validate incoming serial messages.

Invalid message formats, incorrect units, out-of-range
measurements and invalid status values are rejected.

## Running Instructions

### Software Requirements

- Arduino IDE
- Node.js and npm
- Node-RED
- Node-RED Dashboard 3.6.6
- Node-RED Serial Port 2.0.3
- Adafruit DHT Sensor Library
- Adafruit Unified Sensor Library

### 1. Arduino Setup

Connect the sensors and LEDs according to the wiring
documentation.

Open the Arduino sketch located at:

`Trashtalk/Trashtalk.ino`

Install the required Arduino libraries using the
Arduino IDE Library Manager.

Connect the Arduino UNO using a USB cable.

Select Arduino UNO as the board and select the
appropriate serial port.

Compile and upload the sketch.

Close the Arduino Serial Monitor before starting
Node-RED to prevent serial port conflicts.

### 2. Node-RED Installation

Install Node.js and npm if they are not already installed.

Open Command Prompt and install Node-RED:

```
npm install -g node-red
```

Start Node-RED once to initialise its user directory:

```
node-red
```

Stop Node-RED using Ctrl+C.

Navigate to the Node-RED user directory on Windows:

```
cd %USERPROFILE%\.node-red
```

Install the required packages:

```
npm install node-red-dashboard@3.6.6
npm install node-red-node-serialport@2.0.3
```

The original Node-RED Dashboard package is used for
compatibility with the course environment.

### 3. Import the Node-RED Flow

Start Node-RED:

```
node-red
```

Open the Node-RED editor in a web browser:

`http://localhost:1880`

Open the Import menu and select the repository file:

`node-red/flows.json`

Import the flow into a clean Node-RED workspace to
avoid duplicate nodes.

Open the Arduino Input node and configure the serial
connection using the correct Arduino port.

The development computer uses COM3, but this may
differ on other computers.

Serial communication settings:

- Baud rate: 9600
- Data bits: 8
- Parity: None
- Stop bits: 1
- Input format: ASCII string
- Message separator: newline character

The Arduino Input and Arduino Output nodes must use
the same serial configuration.

Click Deploy.

### 4. Open the Dashboard

Open the following address:

`http://localhost:1880/ui`

Use the navigation menu to switch between Live Monitoring
and Analytics & Controls.

Keep Node-RED running and Arduino connected while
using the dashboard.

### 5. Using TrashTalk

The Live Monitoring page displays the latest sensor
measurements and bin status.

The Analytics & Controls page displays fullness
statistics and allows users to adjust alert thresholds.

The active threshold displays confirm the settings
currently used by Arduino.

The Reset Statistics button clears all four statistics
without restarting Arduino.

## Known Issues

- Occasional delays between physical LED changes
  and dashboard updates.
- Historical chart updates can arrive in batches.
- The redesigned dashboard requires final verification
  with live Arduino measurements.
- Fullness and lid detection thresholds require final
  calibration after physical prototype construction.

## Sources and AI Assistance

ChatGPT has been used for troubleshooting,
practice code and wiring guidance.