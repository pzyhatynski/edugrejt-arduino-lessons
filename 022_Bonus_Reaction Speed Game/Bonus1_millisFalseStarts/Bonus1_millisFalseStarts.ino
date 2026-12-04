
const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 5;
const int button2 = 6;

// NEW - False start LEDs
const int falseLed1 = A1;
const int falseLed2 = A2;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(whiteLed1, OUTPUT);
  pinMode(whiteLed2, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  // NEW
  pinMode(falseLed1, OUTPUT);
  pinMode(falseLed2, OUTPUT);

  randomSeed(analogRead(A0));
  Serial.begin(9600);
}

void loop() {

  Serial.println("Get ready!");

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

  // NEW - Wait without delay()
  unsigned long waitTime = random(1000, 4000);
  unsigned long startTime = millis();

  int falseStart = 0;

  while (millis() - startTime < waitTime && falseStart == 0) {

    if (digitalRead(button1) == LOW) {
      falseStart = 1;
    }
    else if (digitalRead(button2) == LOW) {
      falseStart = 2;
    }
  }

  // NEW - Handle false start
  if (falseStart != 0) {

    if (falseStart == 1) {
      digitalWrite(falseLed1, HIGH);
      Serial.println("Player 1 - FALSE START!");
    }
    else {
      digitalWrite(falseLed2, HIGH);
      Serial.println("Player 2 - FALSE START!");
    }

    digitalWrite(buzzer, HIGH);
    delay(300);
    digitalWrite(buzzer, LOW);

    delay(1200);

    digitalWrite(falseLed1, LOW);
    digitalWrite(falseLed2, LOW);

    // Wait until both buttons are released
    while (digitalRead(button1) == LOW ||
           digitalRead(button2) == LOW) {
    }

    delay(500);
    return;
  }

  // GREEN LED - START
  digitalWrite(greenLed, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);

  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);

  int winner = 0;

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

  if (winner == 1) {
    Serial.println("Player 1 wins!");
  }
  else {
    Serial.println("Player 2 wins!");
  }

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  // Wait until both buttons are released
  while (digitalRead(button1) == LOW ||
         digitalRead(button2) == LOW) {
  }

  delay(1000);
}
