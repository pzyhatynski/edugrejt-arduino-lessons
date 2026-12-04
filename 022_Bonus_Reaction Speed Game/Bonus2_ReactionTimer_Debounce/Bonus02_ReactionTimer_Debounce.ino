
const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 5;
const int button2 = 6;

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

  pinMode(falseLed1, OUTPUT);
  pinMode(falseLed2, OUTPUT);

  randomSeed(analogRead(A0));
  Serial.begin(9600);
}

void loop() {

  Serial.println("Get ready!");

  int falseStart = 0;
  unsigned long phaseStart;

  // RED LED
  digitalWrite(redLed, HIGH);
  digitalWrite(buzzer, HIGH);
  phaseStart = millis();

  while (millis() - phaseStart < 1000 && falseStart == 0) {

    if (millis() - phaseStart >= 100) {
      digitalWrite(buzzer, LOW);
    }

    if (digitalRead(button1) == LOW) {
      delay(20);
      if (digitalRead(button1) == LOW) falseStart = 1;
    }
    else if (digitalRead(button2) == LOW) {
      delay(20);
      if (digitalRead(button2) == LOW) falseStart = 2;
    }
  }

  digitalWrite(redLed, LOW);
  digitalWrite(buzzer, LOW);

  // YELLOW LED
  if (falseStart == 0) {

    digitalWrite(yellowLed, HIGH);
    digitalWrite(buzzer, HIGH);
    phaseStart = millis();

    while (millis() - phaseStart < 1000 && falseStart == 0) {

      if (millis() - phaseStart >= 100) {
        digitalWrite(buzzer, LOW);
      }

      if (digitalRead(button1) == LOW) {
        delay(20);
        if (digitalRead(button1) == LOW) falseStart = 1;
      }
      else if (digitalRead(button2) == LOW) {
        delay(20);
        if (digitalRead(button2) == LOW) falseStart = 2;
      }
    }

    digitalWrite(yellowLed, LOW);
    digitalWrite(buzzer, LOW);
  }

  // RANDOM WAITING TIME
  if (falseStart == 0) {

    unsigned long waitTime = random(1000, 4000);
    phaseStart = millis();

    while (millis() - phaseStart < waitTime && falseStart == 0) {

      if (digitalRead(button1) == LOW) {
        delay(20);
        if (digitalRead(button1) == LOW) falseStart = 1;
      }
      else if (digitalRead(button2) == LOW) {
        delay(20);
        if (digitalRead(button2) == LOW) falseStart = 2;
      }
    }
  }

  // HANDLE FALSE START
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

    // Wait for both players to release buttons
    while (digitalRead(button1) == LOW ||
           digitalRead(button2) == LOW) {
    }

    delay(30);
    return;
  }

  // GREEN LED - START
  digitalWrite(greenLed, HIGH);
  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);
  digitalWrite(buzzer, HIGH);

  // NEW - Start measuring reaction time
  unsigned long reactionStart = millis();

  int winner = 0;
  unsigned long reactionTime = 0;

  while (winner == 0) {

    // Turn buzzer off after 100 ms
    if (millis() - reactionStart >= 100) {
      digitalWrite(buzzer, LOW);
    }

    if (digitalRead(button1) == LOW) {

      unsigned long pressedAt = millis();
      delay(20);

      if (digitalRead(button1) == LOW) {
        winner = 1;
        reactionTime = pressedAt - reactionStart;
        digitalWrite(whiteLed2, LOW);
      }
    }
    else if (digitalRead(button2) == LOW) {

      unsigned long pressedAt = millis();
      delay(20);

      if (digitalRead(button2) == LOW) {
        winner = 2;
        reactionTime = pressedAt - reactionStart;
        digitalWrite(whiteLed1, LOW);
      }
    }
  }

  // END OF ROUND
  digitalWrite(buzzer, LOW);
  digitalWrite(greenLed, LOW);

  if (winner == 1) {
    Serial.println("Player 1 wins!");
  }
  else {
    Serial.println("Player 2 wins!");
  }

  // Display reaction time
  Serial.print("Reaction time: ");
  Serial.print(reactionTime);
  Serial.println(" ms");

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  // Wait for buttons to be released
  while (digitalRead(button1) == LOW ||
         digitalRead(button2) == LOW) {
  }

  delay(1000);
}
