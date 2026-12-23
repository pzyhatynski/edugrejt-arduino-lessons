// Lesson objectives:
// - Introduce automatic servo movement.
// - Use for loops to control the servo.
// - Move the servo in both directions.

#include <Servo.h>

const int servoPin = 3;
const int buzzerPin = 9;

const int minAngle = 0;
const int maxAngle = 180;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);

  pinMode(buzzerPin, OUTPUT);

  tone(buzzerPin, 1000, 500);
}

void loop() {

  // NEW - Move the servo from left to right
  for (int angle = minAngle; angle <= maxAngle; angle += 5) {
    Servo1.write(angle);
    delay(70);
  }

  // NEW - Move the servo from right to left
  for (int angle = maxAngle; angle >= minAngle; angle -= 5) {
    Servo1.write(angle);
    delay(70);
  }
}