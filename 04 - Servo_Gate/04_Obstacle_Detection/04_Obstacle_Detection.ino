//- Introduce an additional system state.
//Estimate how long the servo takes to close the gate.
//Detect an obstruction during closing.
//Interrupt the closing movement and reopen the gate.
//Continue using non-blocking timing.

//Until now, we only had gateOpen, which allowed us to represent two commanded states.
// With the additional Boolean variable, we can distinguish three situations:
// Open or opening, Closing, Closed(estimated)


#include <Servo.h>

Servo gateServo;


// ===== PINS =====

const int beamPin = 2;
const int servoPin = 6;
const int greenLed = 4;
const int redLed = 5;


// ===== GATE STATE =====

bool gateOpen = false;
bool gateClosing = false;


// ===== TIMING =====

const unsigned long closeDelay = 1000;
const unsigned long gateTravelTime = 500;

unsigned long gateOpenedAt = 0;
unsigned long lastBlockedAt = 0;
unsigned long gateClosingStartedAt = 0;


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
  gateClosing = false;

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
  gateClosing = true;

  gateClosingStartedAt = millis();

  Serial.println("Gate closing");
}


// =========================
// IR SENSOR
// =========================

bool isBeamBlocked() {

  return digitalRead(beamPin) == LOW;
}


// =========================
// OBSTACLE DETECTION
// =========================

void updateGateClosing(bool beamDetected, unsigned long now) {

  if (gateClosing) {

    if (beamDetected) {

      Serial.println("WARNING: Obstacle detected");

      openGate();

    } else if (now - gateClosingStartedAt >=
               gateTravelTime) {

      gateClosing = false;

      Serial.println("Gate closed (estimated)");

    }
  }
}


// =========================
// MAIN LOOP
// =========================

void loop() {

  unsigned long now = millis();

  bool beamDetected = isBeamBlocked();


  // Remember the last object detection

  if (beamDetected) {

    lastBlockedAt = now;

  }


  // Monitor closing movement

  updateGateClosing(beamDetected, now);


  // Open the gate

  if (beamDetected && !gateOpen) {

    openGate();

  }


  // Close the gate after the delay

  if (!beamDetected && gateOpen &&
      (now - lastBlockedAt >= closeDelay)) {

    closeGate();

  }
}