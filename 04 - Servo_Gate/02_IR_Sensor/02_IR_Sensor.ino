#include <Servo.h>

Servo gateServo;


// ===== PINS =====

const int beamPin = 2;
const int servoPin = 6;
const int greenLed = 4;
const int redLed = 5;


// ===== GATE STATE =====

bool gateOpen = false;


// ===== TIMING =====

unsigned long gateOpenedAt = 0;


// =========================
// SETUP
// =========================

void setup() {

  Serial.begin(9600);

  pinMode(beamPin, INPUT_PULLUP);

  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  gateServo.attach(servoPin);

  closeGate();
}


// =========================
// OPEN GATE
// =========================

void openGate() {

  gateServo.write(90);

  digitalWrite(greenLed, HIGH);
  digitalWrite(redLed, LOW);

  gateOpen = true;

  gateOpenedAt = millis();

  Serial.println("Gate opened");

  Serial.print("Opening time: ");
  Serial.println(gateOpenedAt);
}


// =========================
// CLOSE GATE
// =========================

void closeGate() {

  gateServo.write(0);

  digitalWrite(greenLed, LOW);
  digitalWrite(redLed, HIGH);

  gateOpen = false;

  Serial.println("Gate closed");
}


// =========================
// IR SENSOR
// =========================

bool isBeamBlocked() {

  return digitalRead(beamPin) == LOW;
}


// =========================
// MAIN LOOP
// =========================

void loop() {

  bool beamDetected = isBeamBlocked();

  if (beamDetected && !gateOpen) {

    openGate();

  }

  if (!beamDetected && gateOpen) {

    closeGate();

  }
}