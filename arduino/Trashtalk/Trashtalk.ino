#include <DHT.h>

// Sensor pins
const int trigPin = 9;
const int echoPin = 10;
const int dhtPin = 2;
const int ldrPin = A0;
const int tiltPin = 3;

// LED pins
const int greenLed = 7;
const int yellowLed = 5;
const int redLed = 6;

// Fullness calibration
const float emptyDistance = 7.43;
const float fullDistance = 4.24;

// Light threshold
const int lightThreshold = 250;

// Adjustable thresholds
int warningThreshold = 50;
int fullThreshold = 80;

// Measurement interval
const unsigned long measurementInterval = 2000;
unsigned long lastMeasurement = 0;

// DHT11 setup
DHT dht(dhtPin, DHT11);

void setup() {
  // Ultrasonic sensor setup
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Light sensor setup
  pinMode(ldrPin, INPUT);

  // Tilt sensor setup
  pinMode(tiltPin, INPUT_PULLUP);

  // LED setup
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  // Serial communication
  Serial.begin(9600);
  Serial.setTimeout(100);
  dht.begin();

  testLEDs();
}

// Main loop
void loop() {
  handleCommands();

  // Measurement timer
  unsigned long currentTime = millis();

  if (currentTime - lastMeasurement >= measurementInterval) {
    lastMeasurement = currentTime;
    sendSensorData();
  }
}

// LED startup test
void testLEDs() {
  // Green LED
  Serial.println("Testing green LED");
  digitalWrite(greenLed, HIGH);
  delay(2000);
  digitalWrite(greenLed, LOW);

  // Yellow LED
  Serial.println("Testing yellow LED");
  digitalWrite(yellowLed, HIGH);
  delay(2000);
  digitalWrite(yellowLed, LOW);

  // Red LED
  Serial.println("Testing red LED");
  digitalWrite(redLed, HIGH);
  delay(2000);
  digitalWrite(redLed, LOW);

  Serial.println("LED test completed");
}

// Dashboard commands
void handleCommands() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    // Warning threshold command
    if (command.startsWith("WARNING:")) {
      String value = command.substring(8);
      int threshold = value.toInt();

      // Warning threshold validation
      if (value == String(threshold) &&
          threshold >= 10 && threshold <= 60 &&
          threshold < fullThreshold) {
        warningThreshold = threshold;
      }
    }

    // Full threshold command
    if (command.startsWith("FULL:")) {
      String value = command.substring(5);
      int threshold = value.toInt();

      // Full threshold validation
      if (value == String(threshold) &&
          threshold >= 65 && threshold <= 100 &&
          threshold > warningThreshold) {
        fullThreshold = threshold;
      }
    }
  }
}

// Ultrasonic distance measurement
float measureDistance() {
  // Trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Echo measurement
  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  // Missing echo
  if (duration == 0) {
    return -1;
  }

  // Distance conversion
  return duration * 0.0343 / 2;
}

// Fullness calculation
float calculateFullness(float distance) {
  float fullness = (emptyDistance - distance) /
                   (emptyDistance - fullDistance) * 100;

  // Percentage limits
  return constrain(fullness, 0.0, 100.0);
}

// LED status control
void updateLEDs(float fullness) {
  if (fullness < warningThreshold) {
    // Green LED - normal
    digitalWrite(greenLed, HIGH);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, LOW);

    Serial.println("LED status: GREEN");
  } else if (fullness < fullThreshold) {
    // Yellow LED - warning
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, HIGH);
    digitalWrite(redLed, LOW);

    Serial.println("LED status: YELLOW");
  } else {
    // Red LED - full
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, HIGH);

    Serial.println("LED status: RED");
  }
}

// Fullness data
void sendFullnessData() {
  float distance = measureDistance();
  unsigned long measurementTime = millis();

  if (distance >= 0) {
    float fullness = calculateFullness(distance);

    updateLEDs(fullness);

    // Distance output
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Fullness and timestamp output
    Serial.print("Fullness: ");
    Serial.print(fullness);
    Serial.print(" % Time: ");
    Serial.println(measurementTime);
  } else {
    // Invalid distance
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, LOW);

    Serial.println("No echo detected");
  }
}

// Temperature and humidity data
void sendClimateData() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // DHT11 validation
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed");
  } else {
    // Temperature output
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    // Humidity output
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }
}

// Ambient light data
void sendLightData() {
  // Raw analog reading
  int lightLevel = analogRead(ldrPin);

  // Light percentage conversion
  float lightPercentage = lightLevel / 1023.0 * 100;

  // Light classification
  bool isBright = lightLevel >= lightThreshold;

  Serial.print("Light level: ");
  Serial.println(lightLevel);

  Serial.print("Light percentage: ");
  Serial.print(lightPercentage);
  Serial.println(" %");

  // Light status output
  Serial.print("Light status: ");

  if (isBright) {
    Serial.println("BRIGHT");
  } else {
    Serial.println("DARK");
  }
}

// Tilt sensor data
void sendTiltData() {
  bool binTilted = digitalRead(tiltPin) == HIGH;

  // Bin orientation output
  Serial.print("Bin status: ");

  if (binTilted) {
    Serial.println("TILTED");
  } else {
    Serial.println("UPRIGHT");
  }
}

// Active threshold data
void sendThresholdData() {
  Serial.print("Warning threshold: ");
  Serial.println(warningThreshold);

  Serial.print("Full threshold: ");
  Serial.println(fullThreshold);
}

// Send all sensor data
void sendSensorData() {
  sendFullnessData();
  sendClimateData();
  sendLightData();
  sendTiltData();
  sendThresholdData();

  Serial.println("--------------------");
}
