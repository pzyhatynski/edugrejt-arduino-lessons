// Lesson objectives:
// - Control two servo motors independently.
// - Use two potentiometers to control the flippers.
// - Detect a lost ball using the ultrasonic sensor.
// - Use a passive buzzer, LED and a simple game state.

#include <Servo.h>

const int servoPin1 = 3;
const int potPin1 = A0;

const int servoPin2 = 7;
const int potPin2 = A1;

const int buzzerPin = 9;

// NEW - Sonar and red LED pins
const int trigPin = 10;
const int echoPin = 11;
const int redLed = 4;

const int minAngle1 = 30;
const int maxAngle1 = 90;

const int minAngle2 = 90;
const int maxAngle2 = 150;

// NEW - Ball detection distance in centimeters
const int detectionDistance = 10;

int value1;
int angle1;

int value2;
int angle2;

// NEW - Sonar variables and game state
long duration;
float distance;

bool gameOver = false;

Servo Servo1;
Servo Servo2;

void setup() {
  Servo1.attach(servoPin1);
  pinMode(potPin1, INPUT);

  Servo2.attach(servoPin2);
  pinMode(potPin2, INPUT);

  pinMode(buzzerPin, OUTPUT);

  // NEW - Configure sonar and LED
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redLed, OUTPUT);
  digitalWrite(redLed, LOW);

  tone(buzzerPin, 1000, 500);
}

void loop() {

  // NEW - Only play while the game is running
  if (gameOver == false) {

    // Control the first flipper
    value1 = analogRead(potPin1);
    angle1 = map(value1, 0, 1023, minAngle1, maxAngle1);
    Servo1.write(angle1);

    // Control the second flipper
    value2 = analogRead(potPin2);
    angle2 = map(value2, 0, 1023, maxAngle2, minAngle2);
    Servo2.write(angle2);

    // NEW - Trigger the sonar
    digitalWrite(trigPin, LOW);
    delay(1);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // NEW - Measure distance in centimeters
    duration = pulseIn(echoPin, HIGH, 25000);
    distance = duration * 0.017;

    // NEW - Detect a lost ball
    if (duration > 0 && distance >= 2 && distance <= detectionDistance) {
      gameOver = true;

      digitalWrite(redLed, HIGH);
      tone(buzzerPin, 1500, 500);
    }
  }

  delay(70);
}