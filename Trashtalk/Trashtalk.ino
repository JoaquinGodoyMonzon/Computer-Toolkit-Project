#include <DHT.h>

const int trigPin = 9;
const int echoPin = 10;
const int dhtPin = 2;
const int ldrPin = A0;
const int tiltPin = 3;

const int greenLed = 7;
const int yellowLed = 5;
const int redLed = 6;

const float emptyDistance = 20.0;
const float fullDistance = 3.0;

const int lightThreshold = 250;

int warningThreshold = 50;
int fullThreshold = 80;

DHT dht(dhtPin, DHT11);

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ldrPin, INPUT);
  pinMode(tiltPin, INPUT_PULLUP);

  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  Serial.begin(9600);
  Serial.setTimeout(100);
  dht.begin();

  Serial.println("Testing green LED");
  digitalWrite(greenLed, HIGH);
  delay(2000);
  digitalWrite(greenLed, LOW);

  Serial.println("Testing yellow LED");
  digitalWrite(yellowLed, HIGH);
  delay(2000);
  digitalWrite(yellowLed, LOW);

  Serial.println("Testing red LED");
  digitalWrite(redLed, HIGH);
  delay(2000);
  digitalWrite(redLed, LOW);

  Serial.println("LED test completed");
}

void loop() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command.startsWith("WARNING:")) {
      String value = command.substring(8);
      int threshold = value.toInt();

      if (value == String(threshold) &&
          threshold >= 0 && threshold < fullThreshold) {
        warningThreshold = threshold;
      }
    }

    if (command.startsWith("FULL:")) {
      String value = command.substring(5);
      int threshold = value.toInt();

      if (value == String(threshold) &&
          threshold > warningThreshold && threshold <= 100) {
        fullThreshold = threshold;
      }
    }
  }

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  unsigned long measurementTime = millis();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int lightLevel = analogRead(ldrPin);
  float lightPercentage = lightLevel / 1023.0 * 100;

  bool lidOpen = lightLevel >= lightThreshold;
  bool binTilted = digitalRead(tiltPin) == HIGH;

  if (duration > 0) {
    float distance = duration * 0.0343 / 2;

    float fullness = (emptyDistance - distance) /
                     (emptyDistance - fullDistance) * 100;

    fullness = constrain(fullness, 0.0, 100.0);

    if (fullness < warningThreshold) {
      digitalWrite(greenLed, HIGH);
      digitalWrite(yellowLed, LOW);
      digitalWrite(redLed, LOW);
      Serial.println("LED status: GREEN");
    } else if (fullness < fullThreshold) {
      digitalWrite(greenLed, LOW);
      digitalWrite(yellowLed, HIGH);
      digitalWrite(redLed, LOW);
      Serial.println("LED status: YELLOW");
    } else {
      digitalWrite(greenLed, LOW);
      digitalWrite(yellowLed, LOW);
      digitalWrite(redLed, HIGH);
      Serial.println("LED status: RED");
    }

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Fullness: ");
    Serial.print(fullness);
    Serial.print(" % Time: ");
    Serial.println(measurementTime);
  } else {
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(redLed, LOW);
    Serial.println("No echo detected");
  }

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  Serial.print("Light level: ");
  Serial.println(lightLevel);

  Serial.print("Light percentage: ");
  Serial.print(lightPercentage);
  Serial.println(" %");

  Serial.print("Lid status: ");

  if (lidOpen) {
    Serial.println("OPEN");
  } else {
    Serial.println("CLOSED");
  }

  Serial.print("Bin status: ");

  if (binTilted) {
    Serial.println("TILTED");
  } else {
    Serial.println("UPRIGHT");
  }

  Serial.print("Warning threshold: ");
  Serial.println(warningThreshold);

  Serial.print("Full threshold: ");
  Serial.println(fullThreshold);

  Serial.println("--------------------");

  delay(2000);
}