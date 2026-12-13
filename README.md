# TrashTalk — Smart Waste Management System

*The Bin That Speaks Data*

## Project Concept

TrashTalk is a smart trash bin designed to help cleaning staff manage waste more efficiently. Using an Arduino UNO and four input components, the system estimates bin fullness, monitors temperature and humidity, monitors ambient light and identifies changes in bin orientation.

Three LEDs indicate the current fullness status. An interactive Node-RED dashboard displays measurements, historical data and statistics. Adjustable alert thresholds help cleaning staff decide when a bin needs emptying.

The prototype uses a recycled cardboard box measuring 18.5 × 11 × 15 cm, with an approximate external volume of 3.05 litres.

## Target Tier

Tier 2 — Maximum 20/20

## Assignment Requirements

### Tier 1

- [x] Clear creative concept, target users and purpose
- [x] At least two different sensors
- [x] Physical output reacting to sensor measurements
- [x] Arduino serial communication
- [x] Node-RED validation and malformed message rejection
- [x] Live display of every sensor
- [x] Historical chart
- [x] Gauge or level indicator
- [x] At least two live statistics
- [x] Dashboard threshold alert
- [x] Raw analog and converted measurements displayed together
- [x] Analog conversion explanation
- [x] Structured and commented Arduino code

### Tier 2

- [x] At least three input components
- [x] Additional input component not used in class: SW-520D tilt switch
- [x] Two dashboard controls affecting Arduino
- [x] Adjustable alert thresholds
- [x] Two advanced statistics
- [x] Statistics reset functionality
- [x] Two dashboard pages with different purposes
- [x] Custom HTML and CSS matching the concept

## Development Checklist

### Hardware

- [x] Arduino setup and breadboard power distribution
- [x] Ultrasonic distance and fullness calculation
- [x] Temperature and humidity measurement
- [x] Ambient light monitoring
- [x] Tilt detection
- [x] LED indicators
- [x] Cardboard box selection
- [x] Physical bin construction
- [x] Initial physical prototype calibration

### Software and Dashboard

- [x] Serial communication and Node-RED integration
- [x] Regex validation and sensor routing
- [x] Raw analog and converted measurements
- [x] Live gauges, chart and status displays
- [x] Average and maximum fullness
- [x] Moving average and estimated filling rate
- [x] Statistics reset
- [x] Arduino measurement timestamps and filling rate timing correction
- [x] Two-way communication and adjustable thresholds
- [x] Active threshold feedback and slider synchronisation
- [x] Multiple dashboard pages
- [x] Custom HTML, CSS, theme and branding
- [x] Arduino restructuring into functions
- [x] Measurement scheduling using millis()
- [x] Successful sketch compilation
- [x] Dynamic colour-changing dashboard alert
- [x] Simulated testing of three alert states
- [x] Invalid LED status rejection test
- [x] Updated Node-RED flow export
- [x] Arduino code comments
- [x] Upload and verify restructured sketch


### Documentation and Submission

- [x] Project concept and tier checklist
- [x] Arduino repository restructuring
- [x] Wiring documentation and visual diagram
- [x] Node-RED dependencies documentation
- [x] Running instructions
- [x] Statistics and serial communication explanations
- [x] At least two real prototype photographs
- [x] Final sources and AI disclosure review

## Demo Video

The demonstration video presents the working TrashTalk prototype, sensor measurements, LED indicators, live Node-RED dashboard, statistics and adjustable alert thresholds.

[Watch the TrashTalk Demo Video on YouTube](https://youtu.be/rNE3RiCB0y4)


## Repository Structure

- `arduino/Trashtalk/Trashtalk.ino` — Arduino sketch
- `docs/wiring.md` — Wiring documentation
- `docs/wiring-diagram.drawio` — Editable wiring diagram
- `docs/wiring-diagram.png` — Exported wiring diagram
- `docs/prototype-exterior.jpg` — Exterior photograph
- `docs/prototype-interior.jpg` — Interior photograph
- `node-red/flows.json` — Exported Node-RED flow
- `node-red/dependencies.md` — Additional Node-RED packages
- `README.md` — Project documentation

## Wiring Documentation

[View wiring documentation](docs/wiring.md)

[View editable wiring diagram](docs/wiring-diagram.drawio)

### Wiring Diagram

![TrashTalk Wiring Diagram](docs/wiring-diagram.png)

## Physical Prototype

### Exterior

![TrashTalk exterior](docs/prototype-exterior.jpg)

### Interior

![TrashTalk interior](docs/prototype-interior.jpg)

The ultrasonic sensor is mounted underneath the lid, the DHT11 on the interior wall, and the tilt switch on the exterior wall. The Arduino, LEDs and LDR remain on the external breadboard setup.

## Sensor Measurements and Conversions

### Ultrasonic Distance and Fullness

The HC-SR04 measures the round-trip travel time of an ultrasonic signal. Distance in centimetres is calculated by multiplying the duration in microseconds by 0.0343 and dividing by two.

Fullness (%) = (Empty distance - Measured distance) / (Empty distance - Full distance) × 100

The result is limited to 0–100%. This estimates waste height rather than exact waste volume. The measured calibration distances are 7.43 cm for empty and 4.24 cm for operationally full. Fullness readings are intended for use with the lid closed.

### Temperature and Humidity

The DHT11 measures temperature in degrees Celsius and relative humidity as a percentage, providing information about conditions inside the bin.

### Light Measurement

The LDR and 10kΩ resistor form a voltage divider connected to A0. Arduino uses a 10-bit analog-to-digital converter with 1024 possible values, from 0 to 1023.

Relative light percentage = Raw light value / 1023 × 100

Both values appear on the dashboard. This percentage represents relative analog voltage, not absolute light intensity in lux. The raw threshold of 250 classifies ambient light as DARK below 250 and BRIGHT at or above 250. Both states were tested on the assembled prototype.

### Tilt Detection

The SW-520D connects to D3 using the internal pull-up resistor. Its digital reading is converted into UPRIGHT or TILTED status, indicating handling or possible emptying events.

## Arduino Code Structure

The sketch separates initialisation, command handling, ultrasonic measurements, fullness calculation, LED control and sensor data transmission into functions.

The main measurement interval uses millis() instead of a blocking two-second delay, allowing commands to be processed between measurements. Short blocking operations remain during sensor readings, serial command reception and the startup LED test.

The restructured sketch has been tested on the physical prototype and includes short comments identifying its sections and functions.

## Node-RED Dashboard

[View Node-RED flow](node-red/flows.json)

[View Node-RED dependencies](node-red/dependencies.md)

The dashboard uses a custom forest-green theme inspired by environmental sustainability. Custom HTML and CSS templates provide consistent TrashTalk branding.

### Page 1 — Live Monitoring

- TrashTalk branding banner
- Dynamic fullness alert
- Bin fullness, temperature and humidity gauges
- Fullness history chart
- Ultrasonic distance
- Raw light level and relative light percentage
- Ambient light, bin and LED statuses

### Page 2 — Analytics & Controls

- Average fullness
- Maximum fullness
- Moving average
- Estimated filling rate
- Statistics reset button
- Warning threshold slider
- Full threshold slider
- Active warning and full threshold displays

### Dynamic Fullness Alert

| Status | Colour | Dashboard Message |
|---|---|---|
| GREEN | Green | BIN OK |
| YELLOW | Yellow | WARNING - ALMOST FULL |
| RED | Red | ALERT - EMPTY BIN NOW |

The alert appears below the TrashTalk banner and follows the LED status reported by Arduino rather than separate dashboard thresholds. All three states have been tested using simulated serial messages. The green alert and warning threshold control were also verified on the assembled prototype.

## Statistics

### Average Fullness

The sum of valid fullness measurements divided by the number of measurements received. Helps staff understand typical fullness during the monitoring period.

### Maximum Fullness

The highest valid fullness measurement received. Helps identify peak fullness during the monitoring period.

### Moving Average

The average of the latest 10 valid measurements, or fewer if insufficient readings exist. Reduces the influence of sudden fluctuations and provides a smoother indication of recent fullness.

### Estimated Filling Rate

The difference between the oldest and newest fullness measurements in the moving window divided by elapsed time in minutes. Arduino measurement timestamps are used instead of Node-RED arrival times.

The result is expressed in percentage points per minute. Positive values indicate increasing fullness and negative values indicate decreasing fullness. This helps identify bins that may require earlier attention.

### Statistics Reset

The dashboard reset button clears all four statistics and restarts calculations with the next valid measurement. Staff can start a new monitoring period after emptying the bin. Statistics are stored temporarily in Node-RED context.

## Two-Way Communication

Arduino sends sensor measurements, LED status and active thresholds to Node-RED. Node-RED sends threshold commands back through the same serial connection.

### Serial Configuration

| Setting | Value |
|---|---|
| Baud rate | 9600 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Format | ASCII text |
| Separator | Newline |
| Measurement interval | Approximately 2 seconds |

### Arduino to Node-RED

Example messages:

```text
LED status: GREEN
Distance: 6.47 cm
Fullness: 30.09 % Time: 12000
Temperature: 22.00 C
Humidity: 55.00 %
Light level: 512
Light percentage: 50.05 %
Light status: BRIGHT
Bin status: UPRIGHT
Warning threshold: 50
Full threshold: 80
```

The fullness timestamp represents elapsed milliseconds since Arduino started. Serial text is transmitted as bytes; the newline separates individual messages.

### Node-RED to Arduino

Example commands:

```text
WARNING:40
FULL:75
```

Each command ends with a newline. Arduino validates received values before changing thresholds.

### Adjustable Thresholds

- Warning threshold: 10–60%
- Full threshold: 65–100%
- Default warning threshold: 50%
- Default full threshold: 80%

Separate slider ranges prevent conflicting dashboard settings.

- Green: below warning threshold
- Yellow: at or above warning threshold but below full threshold
- Red: at or above full threshold

Arduino reports active thresholds back to the dashboard. Sliders synchronise with the reported settings, including after Arduino restarts. Thresholds return to their defaults after restart.

The fullness gauge uses a consistent colour to avoid misleading warnings when thresholds change. The alert and LED status display follow Arduino's reported status.

## Data Validation

Node-RED uses regular expressions and numerical range checks to reject invalid formats, units, out-of-range measurements and invalid statuses. Valid messages receive a topic and are routed to the appropriate widgets and statistics functions.

`LED status: GREEN` is valid. `LED status: BLUE` is invalid and was tested using a temporary inject node. The invalid message did not update the dashboard.

## Running Instructions

### Software Requirements

- Arduino IDE
- Node.js and npm
- Node-RED
- node-red-dashboard 3.6.6
- node-red-node-serialport 2.0.3
- Adafruit DHT Sensor Library
- Adafruit Unified Sensor Library

### 1. Arduino Setup

Connect the sensors and LEDs according to the wiring documentation. Open `arduino/Trashtalk/Trashtalk.ino` in Arduino IDE. Install the required libraries using Library Manager.

Connect Arduino UNO using USB, select Arduino UNO as the board and select the correct serial port. Compile and upload the sketch. Close Serial Monitor before starting Node-RED to avoid port conflicts.

### 2. Node-RED Installation

Install Node.js and npm if necessary. Open Windows Command Prompt and run:

```cmd
npm install -g node-red
node-red
```

Stop Node-RED using Ctrl+C, then run:

```cmd
cd %USERPROFILE%\.node-red
npm install node-red-dashboard@3.6.6
npm install node-red-node-serialport@2.0.3
```

The original Node-RED Dashboard package is used for course compatibility.

### 3. Import the Node-RED Flow

Start Node-RED:

```cmd
node-red
```

Open http://localhost:1880 in a browser. Use Import to import `node-red/flows.json` into a clean workspace to avoid duplicate nodes.

Configure Arduino Input with the correct serial port. The development computer uses COM3, but other computers may use a different port.

Use 9600 baud, 8 data bits, no parity, 1 stop bit, ASCII string input and newline separation. Arduino Input and Arduino Output must share the same serial configuration.

Click Deploy.

### 4. Open the Dashboard

Open http://localhost:1880/ui and use the navigation menu to switch pages. Keep Node-RED running and Arduino connected.

### 5. Using TrashTalk

Live Monitoring displays sensor readings and the fullness alert. Analytics & Controls displays statistics and allows threshold adjustments. Active threshold displays confirm Arduino's current settings. Reset Statistics clears all four statistics without restarting Arduino.

## Known Issues

- Occasional delays between physical LED changes and dashboard updates.
- Historical chart updates can arrive in batches.
- Dashboard values can retain the last received measurement when new data is unavailable.
- The final full-threshold control and statistics reset should be rechecked before the demonstration.
- Small changes in lid position affect fullness accuracy: an empty-bin reading of 7.10 cm after calibration produced approximately 10% fullness. The sensor cannot measure bin fullness reliably with the lid open.
- The LDR measures relative ambient light, not lid position or calibrated illuminance.
- The Git development history does not span the three weeks required by the assignment.

## Personal Reflection

### Original Plan and Final Result

My original plan was to build a smart bin that could measure fullness and monitor its surroundings. I initially wanted to use the LDR to detect lid openings, but unreliable cable connections made me change its purpose to ambient light monitoring. I also experimented with a buzzer, but decided to focus on reliable LED indicators instead. The final prototype includes four input components, three LEDs and a two-page dashboard with adjustable thresholds and advanced statistics.

### Challenges and Solutions

One of the biggest challenges was troubleshooting the physical wiring. Loose connections and a faulty jumper wire caused problems with the LEDs. Testing components individually helped identify these issues. Another challenge was establishing two-way communication between Arduino and Node-RED. The filling rate initially produced unrealistic values because serial messages sometimes arrived in batches. Using Arduino measurement timestamps instead of arrival times improved the calculation. I also calibrated the ultrasonic sensor using the assembled bin, although small changes in lid position still affect accuracy.

### What I Learned

During this project, I gained experience with Arduino, analog and digital signals, sensor measurements, functions and millis(). I also learned about serial communication, regular expressions, dashboard design using HTML and CSS, and version control using Git and GitHub. Testing individual components before combining them helped me understand the importance of troubleshooting systematically.

### What I Would Do Differently

I would start earlier and spread development across more weeks to meet the Git history requirement. I would also construct the physical prototype earlier, use a larger and more rigid container, improve cable management and secure the sensors more firmly. I would spend more time investigating dashboard communication delays and improving measurement consistency.

### Future Improvements

Future versions could use wireless communication, monitor multiple bins from one dashboard, store historical measurements permanently and send notifications to cleaning staff when bins need emptying.

## Sources and AI Assistance

ChatGPT has been used for troubleshooting,
practice code and wiring guidance.

- Computer Toolkit Arduino and Node-RED course material
- Arduino IDE and Arduino libraries
- Node-RED and its additional packages
- Diagrams.net for the wiring diagram

ChatGPT also assisted with Arduino and Node-RED code drafts and revisions, dashboard HTML/CSS templates and documentation. These materials were used during development and testing.