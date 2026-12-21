// Lesson objectives:
// - Understand the difference between millis() and delay().
// - Monitor buttons while waiting.
// - Detect and handle false starts.
// - Reuse functions to avoid code duplication.

// NEW:
// - Two false start LEDs.
// - waitForPress() function.
// - showFalseStart() function.
// - waitForButtonsReleased() function.

// CHANGED:
// - loop()
// - setupPins()
// - showCountdownLight()
// - showPreparationLights()
// - waitBeforeStart()
// - startRound()
// - waitForWinner()
// - resetRound()


const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 2;
const int button2 = 3;

// NEW - False start LEDs
const int falseLed1 = A1;
const int falseLed2 = A2;


void setup() {

  setupPins();

  randomSeed(analogRead(A0));
  Serial.begin(9600);
}


// CHANGED
void loop() {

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


// CHANGED - Added false start LEDs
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


// CHANGED - Check buttons during the countdown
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


// CHANGED - Stop preparation if a player presses a button
int showPreparationLights() {

  int falseStart = showCountdownLight(redLed);

  if (falseStart == 0) {
    falseStart = showCountdownLight(yellowLed);
  }

  return falseStart;
}


// CHANGED - Wait for a random time while checking buttons
int waitBeforeStart() {

  unsigned long waitTime = random(1000, 4000);

  return waitForPress(waitTime);
}


// CHANGED - Removed delay(100)
void startRound() {

  digitalWrite(greenLed, HIGH);
  digitalWrite(buzzer, HIGH);

  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);
}


// Unchanged
int readPressedPlayer() {

  if (digitalRead(button1) == LOW) {
    return 1;
  }
  else if (digitalRead(button2) == LOW) {
    return 2;
  }

  return 0;
}


// NEW - Check buttons for a specified amount of time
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


// CHANGED - Check buttons while the buzzer is active
int waitForWinner() {

  int winner = waitForPress(100);

  digitalWrite(buzzer, LOW);

  while (winner == 0) {

    winner = readPressedPlayer();
  }

  return winner;
}


// Unchanged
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


// NEW - Handle a false start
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

  waitForButtonsReleased();

  delay(500);
}


// NEW - Wait until both players release their buttons
void waitForButtonsReleased() {

  while (digitalRead(button1) == LOW ||
         digitalRead(button2) == LOW) {
  }
}


// CHANGED - Make sure both buttons are released
void resetRound() {

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  waitForButtonsReleased();

  delay(1000);
}