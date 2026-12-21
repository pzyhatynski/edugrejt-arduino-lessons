#include <Servo.h>

Servo gateServo;


// ===== PINS =====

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
// MAIN LOOP
// =========================

void loop() {

  delay(2000);

  if (!gateOpen) {

    openGate();

  } else {

    closeGate();

  }
}