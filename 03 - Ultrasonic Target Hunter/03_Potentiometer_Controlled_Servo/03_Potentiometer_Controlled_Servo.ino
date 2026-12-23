// Lesson objectives:
// - Convert an analog reading into a servo angle using map().
// - Control an actuator with an analog input.
// - Understand how the input and output ranges are related.

#include <Servo.h>

const int servoPin = 3;
const int potPin = A0;

// NEW - Servo movement range
const int minAngle = 0;
const int maxAngle = 180;

int value;

// NEW - Store the commanded servo angle
int angle;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);

  pinMode(potPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  value = analogRead(potPin);

  // NEW - Convert the analog reading to a servo angle
  angle = map(value, 0, 1023, minAngle, maxAngle);

  // NEW - Move the servo
  Servo1.write(angle);

  Serial.print("Potentiometer: ");
  Serial.print(value);
  Serial.print(" | Angle: ");
  Serial.println(angle);

  delay(20);
}