// Lesson objectives:
// - Understand mechanical switch bouncing.
// - Implement software debouncing using millis().
// - Ensure both buttons are stable before starting a round.

// NEW:
// - debounceTime constant.

// CHANGED:
// - waitForButtonsReleased() - requires a stable released state.
// - loop() - checks button release before starting every round.
// - showFalseStart() and resetRound() - release checking
//   is now handled at the beginning of loop().


const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 2;
const int button2 = 3;

const int falseLed1 = A1;
const int falseLed2 = A2;

// NEW - Debounce time in milliseconds
const unsigned long debounceTime = 50;


void setup() {

  setupPins();

  randomSeed(analogRead(A0));
  Serial.begin(9600);
}


void loop() {

  // NEW - Wait for both buttons to be released and stable
  waitForButtonsReleased();

  showReadyMessage();

  int falseStart = showPreparationLights();

  if (falseStart == 0) {
    falseStart = waitBeforeStart();
  }

  if (falseStart != 0) {
    showFalseStart(falseStart);
    return;
  }

  startRound();

  int winner = waitForWinner();

  showWinner(winner);

  resetRound();
}


void setupPins() {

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
}


void showReadyMessage() {

  Serial.println("Get ready!");
}


int showCountdownLight(int led) {

  digitalWrite(led, HIGH);
  digitalWrite(buzzer, HIGH);

  int falseStart = waitForPress(100);

  digitalWrite(buzzer, LOW);

  if (falseStart == 0) {
    falseStart = waitForPress(900);
  }

  digitalWrite(led, LOW);

  return falseStart;
}


int showPreparationLights() {

  int falseStart = showCountdownLight(redLed);

  if (falseStart == 0) {
    falseStart = showCountdownLight(yellowLed);
  }

  return falseStart;
}


int waitBeforeStart() {

  unsigned long waitTime = random(1000, 4000);

  return waitForPress(waitTime);
}


void startRound() {

  digitalWrite(greenLed, HIGH);
  digitalWrite(buzzer, HIGH);

  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);
}


int readPressedPlayer() {

  if (digitalRead(button1) == LOW) {
    return 1;
  }
  else if (digitalRead(button2) == LOW) {
    return 2;
  }

  return 0;
}


int waitForPress(unsigned long duration) {

  unsigned long startTime = millis();

  while (millis() - startTime < duration) {

    int player = readPressedPlayer();

    if (player != 0) {
      return player;
    }
  }

  return 0;
}


int waitForWinner() {

  int winner = waitForPress(100);

  digitalWrite(buzzer, LOW);

  while (winner == 0) {

    winner = readPressedPlayer();
  }

  return winner;
}


void showWinner(int winner) {

  if (winner == 1) {
    digitalWrite(whiteLed2, LOW);
  }
  else {
    digitalWrite(whiteLed1, LOW);
  }

  digitalWrite(greenLed, LOW);

  if (winner == 1) {
    Serial.println("Player 1 wins!");
  }
  else {
    Serial.println("Player 2 wins!");
  }
}


// CHANGED - Button release is now checked in loop()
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

  delay(500);
}


// CHANGED - Debounce button release
void waitForButtonsReleased() {

  unsigned long releaseStartTime = millis();

  while (millis() - releaseStartTime < debounceTime) {

    if (digitalRead(button1) == LOW ||
        digitalRead(button2) == LOW) {

      releaseStartTime = millis();
    }
  }
}


// CHANGED - Button release is now checked in loop()
void resetRound() {

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  delay(1000);
}