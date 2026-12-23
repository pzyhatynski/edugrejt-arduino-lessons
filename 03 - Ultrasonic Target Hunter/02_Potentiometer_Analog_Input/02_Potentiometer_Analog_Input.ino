// Lesson objectives:
// - Introduce the potentiometer and analog input.
// - Read analog values with analogRead().
// - Display values using the Serial Monitor.

#include <Servo.h>

const int servoPin = 3;

// NEW - Potentiometer
const int potPin = A0;

const int angle1 = 0;
const int angle2 = 90;

// NEW - Store the analog reading
int value;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);
  Servo1.write(angle2);

  // NEW - Configure the potentiometer pin
  pinMode(potPin, INPUT);

  // NEW - Serial communication
  Serial.begin(9600);
}

void loop() {

  // NEW - Read the potentiometer value
  value = analogRead(potPin);

  // NEW - Display the value in Serial Monitor
  Serial.println(value);

  delay(20);
}