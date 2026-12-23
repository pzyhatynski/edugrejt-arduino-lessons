// Lesson objectives:
// - Introduce the passive buzzer.
// - Understand frequency and sound duration.
// - Introduce the tone() function.

#include <Servo.h>

const int servoPin = 3;
const int potPin = A0;

// NEW - Passive buzzer
const int buzzerPin = 9;

const int minAngle = 0;
const int maxAngle = 180;

int value;
int angle;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);

  pinMode(potPin, INPUT);

  // NEW - Configure the buzzer
  pinMode(buzzerPin, OUTPUT);

  // NEW - Play a startup sound
  tone(buzzerPin, 1000, 500);
}

void loop() {
  value = analogRead(potPin);
  angle = map(value, 0, 1023, minAngle, maxAngle);

  Servo1.write(angle);

  delay(20);
}