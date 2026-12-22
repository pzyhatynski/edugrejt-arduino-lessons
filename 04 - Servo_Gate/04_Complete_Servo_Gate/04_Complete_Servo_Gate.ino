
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

const unsigned long closeDelay = 1000;

unsigned long gateOpenedAt = 0;
unsigned long lastBlockedAt = 0;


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
// UPDATE DETECTION TIME
// =========================

void updateLastBlockedTime(bool beamDetected,unsigned long now) {

  if (beamDetected) {

    lastBlockedAt = now;

  }
}


// =========================
// HANDLE GATE OPENING
// =========================

void handleGateOpening(bool beamDetected) {

  if (beamDetected && !gateOpen) {

    openGate();

  }
}


// =========================
// HANDLE AUTOMATIC CLOSING
// =========================

void handleAutomaticClosing(bool beamDetected, unsigned long now) {

  if (!beamDetected && gateOpen &&
      (now - lastBlockedAt >= closeDelay)) {

    closeGate();

  }
}


// =========================
// MAIN LOOP
// =========================

void loop() {

  unsigned long now = millis();

  bool beamDetected = isBeamBlocked();

  updateLastBlockedTime(beamDetected, now);

  handleGateOpening(beamDetected);

  handleAutomaticClosing(beamDetected, now);
}
