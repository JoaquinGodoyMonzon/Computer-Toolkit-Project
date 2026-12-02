#include <DHT.h>

const int trigPin = 9;
const int echoPin = 10;
const int dhtPin = 2;

const float emptyDistance = 20.0;
const float fullDistance = 3.0;

DHT dht(dhtPin, DHT11);

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
  dht.begin();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (duration > 0) {
    float distance = duration * 0.0343 / 2;

    float fullness = (emptyDistance - distance) /
                     (emptyDistance - fullDistance) * 100;

    fullness = constrain(fullness, 0.0, 100.0);

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Fullness: ");
    Serial.print(fullness);
    Serial.println(" %");
  } else {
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

  Serial.println("--------------------");

  delay(2000);
}