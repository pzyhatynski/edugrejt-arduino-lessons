// Lesson objectives:
// - Understand the difference between millis() and micros().
// - Record the exact moment a button press is detected.
// - Calculate reaction time using timestamps.
// - Share timing information between an ISR and the main program.

// NEW:
// - roundStartTime variable.
// - pressTime variable.
// - getReactionTime() function.

// CHANGED:
// - startRound() - records the starting time.
// - player1Pressed() and player2Pressed() - record the press time.
// - resetButtonPress() - resets the previous press time.
// - showWinner() - displays the reaction time.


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

const unsigned long debounceTime = 50;

volatile byte pressedPlayer = 0;

// NEW - Reaction time variables
unsigned long roundStartTime = 0;
volatile unsigned long pressTime = 0;


void setup() {

  setupPins();

  randomSeed(analogRead(A0));
  Serial.begin(9600);

  attachInterrupt(digitalPinToInterrupt(button1),
                  player1Pressed, FALLING);

  attachInterrupt(digitalPinToInterrupt(button2),
                  player2Pressed, FALLING);
}


void loop() {

  waitForButtonsReleased();

  resetButtonPress();

  showReadyMessage();

  int falseStart = showPreparationLights();

  if (falseStart == 0) {
    falseStart = waitBeforeStart();
  }

  if (falseStart == 0) {
    falseStart = startRound();
  }

  if (falseStart != 0) {
    showFalseStart(falseStart);
    return;
  }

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


// CHANGED - Record the starting time
int startRound() {

  noInterrupts();

  int falseStart = readPressedPlayer();

  if (falseStart == 0) {

    digitalWrite(greenLed, HIGH);

    // NEW - Record the moment the green LED turns on
    roundStartTime = micros();
  }

  interrupts();

  if (falseStart == 0) {

    digitalWrite(buzzer, HIGH);

    digitalWrite(whiteLed1, HIGH);
    digitalWrite(whiteLed2, HIGH);
  }

  return falseStart;
}


int readPressedPlayer() {

  return pressedPlayer;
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


// CHANGED - Display the reaction time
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

  // NEW - Calculate and display the reaction time
  unsigned long reactionTime = getReactionTime();

  Serial.print("Reaction time: ");
  Serial.print(reactionTime);
  Serial.println(" ms");
}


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


void waitForButtonsReleased() {

  unsigned long releaseStartTime = millis();

  while (millis() - releaseStartTime < debounceTime) {

    if (digitalRead(button1) == LOW ||
        digitalRead(button2) == LOW) {

      releaseStartTime = millis();
    }
  }
}


void resetRound() {

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  delay(1000);
}


// CHANGED - Reset button detection and press time
void resetButtonPress() {

  noInterrupts();

  pressedPlayer = 0;

  // NEW
  pressTime = 0;

  // An already pressed button is treated as a false start
  if (digitalRead(button1) == LOW) {
    pressedPlayer = 1;
  }
  else if (digitalRead(button2) == LOW) {
    pressedPlayer = 2;
  }

  interrupts();
}


// CHANGED - Player 1 Interrupt Service Routine
void player1Pressed() {

  if (pressedPlayer == 0) {

    // NEW - Record the press time
    pressTime = micros();

    pressedPlayer = 1;
  }
}


// CHANGED - Player 2 Interrupt Service Routine
void player2Pressed() {

  if (pressedPlayer == 0) {

    // NEW - Record the press time
    pressTime = micros();

    pressedPlayer = 2;
  }
}


// NEW - Calculate reaction time in milliseconds
unsigned long getReactionTime() {

  noInterrupts();

  unsigned long buttonPressTime = pressTime;

  interrupts();

  return (buttonPressTime - roundStartTime) / 1000;
}