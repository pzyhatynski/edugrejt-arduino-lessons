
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

const int pointsToWin = 3;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(whiteLed1, OUTPUT);
  pinMode(whiteLed2, OUTPUT);

  pinMode(falseLed1, OUTPUT);
  pinMode(falseLed2, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  randomSeed(analogRead(A0));
  Serial.begin(9600);
}


// Check both buttons with simple debounce
// Returns: 0 = none, 1 = Player 1, 2 = Player 2
int checkButtons() {

  if (digitalRead(button1) == LOW) {
    delay(20);
    if (digitalRead(button1) == LOW) return 1;
  }

  if (digitalRead(button2) == LOW) {
    delay(20);
    if (digitalRead(button2) == LOW) return 2;
  }

  return 0;
}


// Wait until both buttons are released
void waitForRelease() {

  while (digitalRead(button1) == LOW ||
         digitalRead(button2) == LOW) {
  }

  delay(30);
}


// Show a light phase and check for false starts
int waitPhase(int ledPin, unsigned long duration) {

  digitalWrite(ledPin, HIGH);
  digitalWrite(buzzer, HIGH);

  unsigned long startTime = millis();
  int falseStart = 0;

  while (millis() - startTime < duration &&
         falseStart == 0) {

    if (millis() - startTime >= 100) {
      digitalWrite(buzzer, LOW);
    }

    falseStart = checkButtons();
  }

  digitalWrite(ledPin, LOW);
  digitalWrite(buzzer, LOW);

  return falseStart;
}


// Show false start and cancel the round
void showFalseStart(int player) {

  if (player == 1) {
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

  waitForRelease();
}


// Play one round
// Returns: 0 = false start, 1 or 2 = winner
int playRound() {

  Serial.println("Get ready!");

  // RED and YELLOW phases
  int falseStart = waitPhase(redLed, 1000);

  if (falseStart == 0) {
    falseStart = waitPhase(yellowLed, 1000);
  }

  // Random waiting time
  if (falseStart == 0) {

    unsigned long waitTime = random(1000, 4000);
    unsigned long startTime = millis();

    while (millis() - startTime < waitTime &&
           falseStart == 0) {

      falseStart = checkButtons();
    }
  }

  // Cancel the round if someone pressed early
  if (falseStart != 0) {
    showFalseStart(falseStart);
    return 0;
  }

  // GREEN LED - START
  digitalWrite(greenLed, HIGH);

  unsigned long reactionStart = millis();

  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);
  digitalWrite(buzzer, HIGH);

  int winner = 0;
  unsigned long reactionTime = 0;

  while (winner == 0) {

    if (millis() - reactionStart >= 100) {
      digitalWrite(buzzer, LOW);
    }

    unsigned long pressedAt = millis();
    winner = checkButtons();

    if (winner != 0) {
      reactionTime = pressedAt - reactionStart;
    }
  }

  // End of round
  digitalWrite(buzzer, LOW);
  digitalWrite(greenLed, LOW);

  if (winner == 1) {
    digitalWrite(whiteLed2, LOW);
    Serial.println("Player 1 wins the round!");
  }
  else {
    digitalWrite(whiteLed1, LOW);
    Serial.println("Player 2 wins the round!");
  }

  Serial.print("Reaction time: ");
  Serial.print(reactionTime);
  Serial.println(" ms");

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  waitForRelease();

  return winner;
}


// Main game - first player to 3 points wins
void loop() {

  int score1 = 0;
  int score2 = 0;

  Serial.println("NEW GAME!");

  while (score1 < pointsToWin &&
         score2 < pointsToWin) {

    int winner = playRound();

    if (winner == 1) {
      score1++;
    }
    else if (winner == 2) {
      score2++;
    }

    // Display scores after valid rounds
    if (winner != 0) {
      Serial.print("Score: ");
      Serial.print(score1);
      Serial.print(" - ");
      Serial.println(score2);
    }

    delay(1000);
  }

  // Final winner
  if (score1 == pointsToWin) {
    Serial.println("PLAYER 1 WINS THE GAME!");
    digitalWrite(whiteLed1, HIGH);
  }
  else {
    Serial.println("PLAYER 2 WINS THE GAME!");
    digitalWrite(whiteLed2, HIGH);
  }

  delay(4000);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  // loop() starts a new game automatically
}
