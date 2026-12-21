//Complete the automatic gate controller.
//Move the remaining logic from loop() into dedicated functions.
//Understand how multiple functions cooperate within a single system.
//Prepare the foundation for future bonus lessons.


//introduced three new functions.
//However, none of them contains new logic. We have simply moved existing instructions from Lesson 04 into dedicated functions.


//void loop() 
//{
//unsigned long now = millis();
//bool beamDetected = isBeamBlocked();
//updateLastBlockedTime(beamDetected, now);
//updateGateClosing(beamDetected, now);
//handleGateOpening(beamDetected);
//handleAutomaticClosing(beamDetected, now);
//}

//Every loop iteration
//1. Collect information
  //Read the current time and infrared sensor.
//2. updateLastBlockedTime()
  //Remember the most recent obstruction.
//3. updateGateClosing()
  //Monitor closing progress and check for obstacles.
//4. handleGateOpening()
  //Decide whether the gate needs to open.
//5. handleAutomaticClosing()
  //Decide whether the gate needs to close.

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
// UPDATE DETECTION TIME
// =========================

void updateLastBlockedTime(bool beamDetected,
                           unsigned long now) {

  if (beamDetected) {

    lastBlockedAt = now;

  }
}


// =========================
// OBSTACLE DETECTION
// =========================

void updateGateClosing(bool beamDetected,
                       unsigned long now) {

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
// AUTOMATIC OPENING
// =========================

void handleGateOpening(bool beamDetected) {

  if (beamDetected && !gateOpen) {

    openGate();

  }
}


// =========================
// AUTOMATIC CLOSING
// =========================

void handleAutomaticClosing(bool beamDetected,
                            unsigned long now) {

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

  updateGateClosing(beamDetected, now);

  handleGateOpening(beamDetected);

  handleAutomaticClosing(beamDetected, now);
}