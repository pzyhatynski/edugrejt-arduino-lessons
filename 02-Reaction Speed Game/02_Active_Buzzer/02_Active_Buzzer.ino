// Lesson objectives:
// - Understand how an active buzzer works.
// - Control a buzzer using digitalWrite().
// - Combine light and sound signals.
// - Use different delays to control signal duration.

const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);
}

void loop() {

  // RED LED
  digitalWrite(redLed, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);
  delay(900);
  digitalWrite(redLed, LOW);

  // YELLOW LED
  digitalWrite(yellowLed, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);
  delay(900);
  digitalWrite(yellowLed, LOW);

  // GREEN LED
  digitalWrite(greenLed, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);
  delay(900);
  digitalWrite(greenLed, LOW);
}