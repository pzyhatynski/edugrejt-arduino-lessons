// Lesson objectives:
// - Configure buttons using INPUT_PULLUP.
// - Read digital inputs using digitalRead().
// - Introduce if and else if statements.
// - Use a while loop to wait for an event.
// - Create a two-player reaction game.

const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 2;
const int button2 = 3;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(whiteLed1, OUTPUT);
  pinMode(whiteLed2, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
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

  // GREEN LED - START
  digitalWrite(greenLed, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);

  // Both players can press their buttons
  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);

  int winner = 0;

  // Wait for one of the players
  while (winner == 0) {

    if (digitalRead(button1) == LOW) {
      winner = 1;
      digitalWrite(whiteLed2, LOW);
    }
    else if (digitalRead(button2) == LOW) {
      winner = 2;
      digitalWrite(whiteLed1, LOW);
    }
  }

  // End of round
  digitalWrite(greenLed, LOW);

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  delay(1000);
}