# TrashTalk — Smart Waste Management System

*The Bin That Speaks Data*

## Project Concept

TrashTalk is a smart trash bin designed to help cleaning staff manage waste more efficiently.

Using an Arduino UNO and multiple sensors, the system estimates bin fullness, monitors temperature and humidity, detects lid openings and identifies bin movement.

Three LEDs indicate the current fullness status.

An interactive Node-RED dashboard displays real-time measurements, historical fullness data and statistics. Adjustable alert thresholds allow cleaning staff to determine when a bin needs emptying.

The prototype will be constructed using a recycled cardboard box with the following dimensions:

- Width: 18.5 cm
- Height: 11 cm
- Depth: 15 cm
- Approximate external volume: 3.05 litres

## Target Tier

Tier 2 — Maximum 20/20

## Assignment Requirements

### Tier 1

- [x] Clear and creative project concept
- [x] At least two different sensors
- [x] At least one physical output reacting to sensor measurements
- [x] Arduino serial communication
- [x] Node-RED data validation and malformed message rejection
- [x] Live display of every sensor
- [x] At least one historical chart
- [x] At least one gauge or level indicator
- [x] At least two live statistics
- [x] Dashboard threshold alert
- [x] Raw analog and converted measurements displayed together
- [x] Explanation of analog conversion
- [ ] Structured and commented Arduino code

### Tier 2

- [x] At least three input components
- [x] Additional input component not used in class: SW-520D tilt switch
- [x] At least two dashboard controls affecting Arduino
- [x] Adjustable thresholds through the dashboard
- [x] At least two advanced statistics
- [x] Statistics reset functionality
- [x] At least two dashboard pages with different purposes
- [x] Custom HTML and CSS matching the project concept
- [ ] Final verification of all Tier 1 and Tier 2 requirements

The implemented features require final verification with the completed physical prototype.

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
- [x] Arduino code restructuring into functions
- [x] Measurement scheduling using millis()
- [x] Successful Arduino code compilation
- [x] Dynamic colour-changing dashboard alert
- [x] Simulated testing of all three alert states
- [x] Invalid LED status rejection test
- [ ] Arduino code comments
- [ ] Upload and verification of restructured Arduino sketch
- [ ] Dashboard timing troubleshooting
- [ ] Final system testing

### Documentation

- [x] Project concept
- [x] Assignment requirements checklist
- [x] Wiring documentation
- [x] Visual wiring diagram
- [x] Arduino repository folder restructuring
- [x] Node-RED dependencies documentation
- [x] Running instructions
- [x] Statistics explanation
- [x] Serial communication documentation
- [ ] Prototype photographs
- [ ] Personal reflection
- [ ] Final sources and AI disclosure review

### Submission and Presentation

- [ ] Final physical prototype verification
- [ ] Demo video recording
- [ ] Demo video submission
- [ ] GitHub repository submission
- [ ] Live presentation

## Repository Structure

- `arduino/Trashtalk/Trashtalk.ino` — Arduino sketch
- `node-red/flows.json` — Exported Node-RED flow
- `node-red/dependencies.md` — Additional Node-RED packages
- `docs/wiring.md` — Wiring documentation
- `docs/wiring-diagram.drawio` — Editable wiring diagram
- `docs/diagram.png` — Exported wiring diagram
- `README.md` — Project documentation

## Wiring Documentation

[View wiring documentation](docs/wiring.md)

[View editable wiring diagram](docs/wiring-diagram.drawio)

### Wiring Diagram

![TrashTalk Wiring Diagram](docs/diagram.png)

## Sensor Measurements and Conversions

### Ultrasonic Distance and Fullness

The HC-SR04 measures the time required for an ultrasonic signal to travel to an object and return.

Distance is calculated using the measured duration and the speed of sound.

The measured distance is converted into an estimated fullness percentage using the empty and full calibration distances.

Fullness (%) = (Empty distance - Measured distance) / (Empty distance - Full distance) × 100

The result is limited to values between 0% and 100%.

This measurement estimates fullness based on the height of the waste rather than its exact volume.

### Temperature and Humidity

The DHT11 measures temperature in degrees Celsius and relative humidity as a percentage.

These measurements provide additional information about the conditions inside the bin.

### Light Measurement

The LDR and a 10kΩ resistor form a voltage divider connected to Arduino analog input A0.

Arduino uses a 10-bit analog-to-digital converter, producing raw values between 0 and 1023.

Relative light percentage = Raw light value / 1023 × 100

Both the raw value and converted percentage are displayed on the dashboard.

The percentage represents a relative analog measurement rather than an absolute light measurement in lux.

A configurable value in the Arduino sketch determines whether the lid is considered open or closed.

### Tilt Detection

The SW-520D tilt switch is connected to digital pin D3 using the Arduino internal pull-up resistor.

The digital reading is converted into an UPRIGHT or TILTED status.

This indicates changes in bin orientation, which may help identify handling or possible emptying events.

## Arduino Code Structure

The Arduino sketch is organised into separate functions responsible for specific tasks.

| Function | Purpose |
|---|---|
| setup() | Initialises pins, sensors and serial communication |
| loop() | Processes commands and schedules measurements |
| testLEDs() | Tests the three LEDs during startup |
| handleCommands() | Receives and validates threshold commands |
| measureDistance() | Measures ultrasonic distance |
| calculateFullness() | Converts distance into fullness |
| updateLEDs() | Controls the fullness indicators |
| sendFullnessData() | Sends distance and fullness measurements |
| sendClimateData() | Sends temperature and humidity |
| sendLightData() | Sends light measurements and lid status |
| sendTiltData() | Sends bin orientation |
| sendThresholdData() | Reports active threshold settings |
| sendSensorData() | Calls the measurement and transmission functions |

The main measurement interval is managed using millis() instead of a blocking two-second delay.

This allows incoming dashboard commands to be processed between measurements.

Short blocking operations remain during sensor readings, serial command reception and the startup LED test.

The restructured sketch has been compiled successfully but requires final hardware verification.

## Node-RED Dashboard

[View Node-RED flow](node-red/flows.json)

[View Node-RED dependencies](node-red/dependencies.md)

The dashboard uses a custom forest-green theme inspired by environmental sustainability.

Custom HTML and CSS templates provide consistent TrashTalk branding across both dashboard pages.

### Page 1 — Live Monitoring

Provides an overview of the current bin conditions.

- TrashTalk branding banner
- Dynamic fullness alert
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

Provides historical statistics and adjustable alert settings.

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

### Dynamic Fullness Alert

The dashboard displays a colour-changing alert based on the LED status reported by Arduino.

| Status | Colour | Dashboard Message |
|---|---|---|
| GREEN | Green | BIN OK |
| YELLOW | Yellow | WARNING - ALMOST FULL |
| RED | Red | ALERT - EMPTY BIN NOW |

The alert is positioned directly below the TrashTalk banner to make the current bin status immediately visible.

The alert follows the active Arduino thresholds rather than using separate hardcoded dashboard thresholds.

All three alert states have been successfully tested using simulated serial messages.

## Statistics

### Average Fullness

Calculates the sum of all valid fullness measurements divided by the number of measurements received.

This helps cleaning staff understand the typical fullness of the bin during the monitoring period.

### Maximum Fullness

Records the highest valid fullness measurement received.

This helps identify whether the bin has reached a high fullness level during the monitoring period.

### Moving Average

Calculates the average of the latest 10 valid fullness measurements, or fewer when insufficient readings exist.

This helps reduce the effect of sudden fluctuations in ultrasonic sensor measurements and provides a smoother indication of recent fullness.

### Estimated Filling Rate

Calculates the difference between the oldest and newest fullness measurements in the moving window, divided by the elapsed time in minutes.

Arduino measurement timestamps are used instead of Node-RED message arrival times to improve accuracy.

The result is expressed in percentage points per minute.

A positive value indicates increasing fullness, while a negative value indicates decreasing fullness.

This helps cleaning staff identify bins that are filling quickly and may require earlier attention.

### Statistics Reset

The dashboard includes a reset button that clears all four stored statistics and restarts the calculations with the next valid measurement.

This allows cleaning staff to begin a new monitoring period after emptying the bin.

Statistics are stored temporarily in Node-RED context and are not permanently saved.

## Two-Way Communication

Arduino sends sensor measurements, LED status and active threshold settings to Node-RED through serial communication.

Node-RED sends threshold adjustment commands back to Arduino through the same serial connection.

### Serial Configuration

| Setting | Value |
|---|---|
| Baud rate | 9600 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Message format | ASCII text |
| Message separator | Newline |
| Measurement interval | Approximately 2 seconds |

### Arduino to Node-RED

Each measurement is transmitted as a separate line of text.

Example messages:

```
LED status: GREEN
Distance: 15.00 cm
Fullness: 29.41 % Time: 12000
Temperature: 22.00 C
Humidity: 55.00 %
Light level: 512
Light percentage: 50.05 %
Lid status: OPEN
Bin status: UPRIGHT
Warning threshold: 50
Full threshold: 80
```

The timestamp in the fullness message represents the elapsed time in milliseconds since Arduino started.

### Node-RED to Arduino

The dashboard sends threshold adjustment commands.

Example commands:

```
WARNING:40
FULL:75
```

Each command ends with a newline character.

Arduino validates the received values before updating its active thresholds.

### Adjustable Thresholds

- Warning threshold: 10–60%
- Full threshold: 65–100%
- Default warning threshold: 50%
- Default full threshold: 80%

The separate dashboard slider ranges prevent conflicting threshold settings.

The LEDs respond according to the active thresholds:

- Green: below the warning threshold
- Yellow: at or above the warning threshold but below the full threshold
- Red: at or above the full threshold

Arduino reports its active thresholds back to the dashboard.

The sliders automatically synchronise with the reported threshold values, including after an Arduino restart.

Threshold settings are temporarily stored and return to their defaults when Arduino restarts.

The fullness gauge uses a consistent colour to avoid misleading warnings when thresholds are adjusted.

The dynamic alert and LED status display report the alert status determined by Arduino.

## Data Validation

Node-RED uses regular expressions and numerical range checks to validate incoming serial messages.

Invalid message formats, incorrect units, out-of-range measurements and invalid status values are rejected.

For example, the following message is valid:

```
LED status: GREEN
```

The following message is invalid:

```
LED status: BLUE
```

The invalid LED status was tested using a temporary inject node and did not update the dashboard.

Valid messages are assigned a topic and routed to the corresponding dashboard widgets and statistics functions.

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

Connect the sensors and LEDs according to the wiring documentation.

Open the Arduino sketch located at:

`arduino/Trashtalk/Trashtalk.ino`

Install the required Arduino libraries using the Arduino IDE Library Manager.

Connect the Arduino UNO using a USB cable.

Select Arduino UNO as the board and select the appropriate serial port.

Compile and upload the sketch.

Close the Arduino Serial Monitor before starting Node-RED to prevent serial port conflicts.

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

The original Node-RED Dashboard package is used for compatibility with the course environment.

### 3. Import the Node-RED Flow

Start Node-RED:

```
node-red
```

Open the Node-RED editor in a web browser:

`http://localhost:1880`

Open the Import menu and select the repository file:

`node-red/flows.json`

Import the flow into a clean Node-RED workspace to avoid duplicate nodes.

Open the Arduino Input node and configure the serial connection using the correct Arduino port.

The development computer uses COM3, but this may differ on other computers.

Serial communication settings:

- Baud rate: 9600
- Data bits: 8
- Parity: None
- Stop bits: 1
- Input format: ASCII string
- Message separator: newline character

The Arduino Input and Arduino Output nodes must use the same serial configuration.

Click Deploy.

### 4. Open the Dashboard

Open the following address:

`http://localhost:1880/ui`

Use the navigation menu to switch between Live Monitoring and Analytics & Controls.

Keep Node-RED running and Arduino connected while using the dashboard.

### 5. Using TrashTalk

The Live Monitoring page displays the latest sensor measurements and bin status.

The dynamic alert indicates whether the bin is operating normally, approaching its fullness limit or requires emptying.

The Analytics & Controls page displays fullness statistics and allows users to adjust alert thresholds.

The active threshold displays confirm the settings currently used by Arduino.

The Reset Statistics button clears all four statistics without restarting Arduino.

## Known Issues

- Occasional delays between physical LED changes and dashboard updates.
- Historical chart updates can arrive in batches.
- Dashboard values can retain the last received measurement when new data is unavailable.
- The redesigned dashboard and restructured Arduino sketch require final verification with live measurements.
- Fullness and lid detection thresholds require final calibration after physical prototype construction.
- The Git development history does not span the three weeks required by the assignment.

## Sources and AI Assistance

- Computer Toolkit Arduino and Node-RED course material
- Arduino IDE and Arduino libraries
- Node-RED and its additional packages
- Diagrams.net for the wiring diagram

ChatGPT has been used for troubleshooting,
practice code and wiring guidance.

ChatGPT also assisted with code restructuring, dashboard template examples and documentation drafts.