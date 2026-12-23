// Lesson objectives:
// - Detect objects within a predefined distance.
// - Activate the buzzer when an object is detected.
// - Complete the Ultrasonic Target Hunter project.

#include <Servo.h>

const int servoPin = 3;
const int buzzerPin = 9;

const int trigPin = 10;
const int echoPin = 11;

const int minAngle = 0;
const int maxAngle = 180;

// NEW - Object detection distance
const int detectionDistance = 40;

long duration;
float distance;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);

  pinMode(buzzerPin, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  tone(buzzerPin, 1000, 500);
}

void loop() {

  // Move the servo from left to right
  for (int angle = minAngle; angle <= maxAngle; angle += 5) {
    Servo1.write(angle);
    delay(70);

    digitalWrite(trigPin, LOW);
    delay(1);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH, 25000);
    distance = duration * 0.017;

    // NEW - Object detection
    if (duration > 0 && distance < detectionDistance) {
      tone(buzzerPin, 1000, 500);
      delay(500);
    }
  }

  // Move the servo from right to left
  for (int angle = maxAngle; angle >= minAngle; angle -= 5) {
    Servo1.write(angle);
    delay(70);

    digitalWrite(trigPin, LOW);
    delay(1);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH, 25000);
    distance = duration * 0.017;

    // NEW - Object detection
    if (duration > 0 && distance < detectionDistance) {
      tone(buzzerPin, 1000, 500);
      delay(500);
    }
  }
}