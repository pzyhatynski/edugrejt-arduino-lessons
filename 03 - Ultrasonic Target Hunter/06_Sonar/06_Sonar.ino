// Lesson objectives:
// - Introduce the ultrasonic distance sensor.
// - Use pulseIn() to measure echo duration.
// - Calculate distance to an object.

#include <Servo.h>

const int servoPin = 3;
const int buzzerPin = 9;

// NEW - Sonar pins
const int trigPin = 10;
const int echoPin = 11;

const int minAngle = 0;
const int maxAngle = 180;

// NEW - Sonar variables
long duration;
float distance;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);

  pinMode(buzzerPin, OUTPUT);

  // NEW - Configure sonar pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);

  tone(buzzerPin, 1000, 500);
}

void loop() {

  // Move the servo from left to right
  for (int angle = minAngle; angle <= maxAngle; angle += 5) {
    Servo1.write(angle);
    delay(70);

    // NEW - Trigger the sonar
    digitalWrite(trigPin, LOW);
    delay(1);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // NEW - Measure distance
    duration = pulseIn(echoPin, HIGH, 25000);
    distance = duration * 0.017;

    Serial.println(distance);
  }

  // Move the servo from right to left
  for (int angle = maxAngle; angle >= minAngle; angle -= 5) {
    Servo1.write(angle);
    delay(70);

    // NEW - Trigger the sonar
    digitalWrite(trigPin, LOW);
    delay(1);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // NEW - Measure distance
    duration = pulseIn(echoPin, HIGH, 25000);
    distance = duration * 0.017;

    Serial.println(distance);
  }
}