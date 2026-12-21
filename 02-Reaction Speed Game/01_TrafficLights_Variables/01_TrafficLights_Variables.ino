// Lesson objectives:
// - Build a simple traffic light using three LEDs.
// - Learn how to store pin numbers in variables.
// - Control multiple Arduino outputs.

// Useful Comments:
//  - Use 220-330 resistor for each LED

const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  digitalWrite(redLed, HIGH);
  delay(1000);
  digitalWrite(redLed, LOW);

  digitalWrite(yellowLed, HIGH);
  delay(1000);
  digitalWrite(yellowLed, LOW);

  digitalWrite(greenLed, HIGH);
  delay(1000);
  digitalWrite(greenLed, LOW);
}