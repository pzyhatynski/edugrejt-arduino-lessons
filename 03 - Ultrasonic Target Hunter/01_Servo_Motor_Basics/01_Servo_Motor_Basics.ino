// Lesson objectives:
// - Introduce the Servo library and create a Servo object.
// - Attach a servo to Arduino and control its position.
// - Use variables instead of hardcoded servo angles.

#include <Servo.h>

const int servoPin = 3;

const int angle1 = 0;
const int angle2 = 90;

Servo Servo1;

void setup() {
  Servo1.attach(servoPin);
}

void loop() {
  Servo1.write(angle1);
  delay(1000);

  Servo1.write(angle2);
  delay(1000);
}