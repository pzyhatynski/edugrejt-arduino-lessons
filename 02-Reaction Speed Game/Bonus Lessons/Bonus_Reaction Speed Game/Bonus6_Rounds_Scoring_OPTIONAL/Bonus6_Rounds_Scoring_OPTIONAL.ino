// Lesson objectives:
// - Store and update player scores.
// - Manage game state across multiple rounds.
// - Introduce configurable winning conditions.
// - Display scores and the match winner.
// - Reset the match for another game.

// NEW:
// - pointsToWin constant.
// - player1Score and player2Score variables.
// - addPoint() function.
// - showScore() function.
// - showMatchWinner() function.
// - resetMatch() function.

// CHANGED:
// - loop() - awards points and checks the winning condition.
// - showReadyMessage() - displays the round number and scores.


#include <LiquidCrystal.h>

// LCD configuration
// RS, Enable, D4, D5, D6, D7
LiquidCrystal lcd(4, 5, 6, A3, A4, A5);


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

unsigned long roundStartTime = 0;
volatile unsigned long pressTime = 0;

// NEW - Match configuration and player scores
const int pointsToWin = 3;

int player1Score = 0;
int player2Score = 0;


void setup() {

  setupPins();

  randomSeed(analogRead(A0));
  Serial.begin(9600);

  lcd.begin(16, 2);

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

  // NEW - Award one point to the round winner
  addPoint(winner);

  showWinner(winner);

  resetRound();

  // NEW - Check whether a player has won the match
  if (player1Score >= pointsToWin ||
      player2Score >= pointsToWin) {

    showMatchWinner(winner);

    resetMatch();
  }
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


// CHANGED - Display the round number and current scores
void showReadyMessage() {

  int roundNumber = player1Score + player2Score + 1;

  Serial.print("Round ");
  Serial.print(roundNumber);
  Serial.println(" - Get ready!");

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Round ");
  lcd.print(roundNumber);
  lcd.print(" ready");

  showScore();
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


int startRound() {

  noInterrupts();

  int falseStart = readPressedPlayer();

  if (falseStart == 0) {

    digitalWrite(greenLed, HIGH);

    roundStartTime = micros();
  }

  interrupts();

  if (falseStart == 0) {

    digitalWrite(buzzer, HIGH);

    digitalWrite(whiteLed1, HIGH);
    digitalWrite(whiteLed2, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GO!");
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

  unsigned long reactionTime = getReactionTime();

  Serial.print("Reaction time: ");
  Serial.print(reactionTime);
  Serial.println(" ms");

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Player ");
  lcd.print(winner);
  lcd.print(" wins!");

  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(reactionTime);
  lcd.print(" ms");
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

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("FALSE START!");

  lcd.setCursor(0, 1);
  lcd.print("Player ");
  lcd.print(player);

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


void resetButtonPress() {

  noInterrupts();

  pressedPlayer = 0;
  pressTime = 0;

  if (digitalRead(button1) == LOW) {
    pressedPlayer = 1;
  }
  else if (digitalRead(button2) == LOW) {
    pressedPlayer = 2;
  }

  interrupts();
}


void player1Pressed() {

  if (pressedPlayer == 0) {

    pressTime = micros();

    pressedPlayer = 1;
  }
}


void player2Pressed() {

  if (pressedPlayer == 0) {

    pressTime = micros();

    pressedPlayer = 2;
  }
}


unsigned long getReactionTime() {

  noInterrupts();

  unsigned long buttonPressTime = pressTime;

  interrupts();

  return (buttonPressTime - roundStartTime) / 1000;
}


// NEW - Award a point to the round winner
void addPoint(int winner) {

  if (winner == 1) {
    player1Score++;
  }
  else if (winner == 2) {
    player2Score++;
  }
}


// NEW - Display the current scores
void showScore() {

  Serial.print("Score - P1: ");
  Serial.print(player1Score);
  Serial.print(" | P2: ");
  Serial.println(player2Score);

  lcd.setCursor(0, 1);

  lcd.print("P1: ");
  lcd.print(player1Score);

  lcd.print("  P2: ");
  lcd.print(player2Score);
}


// NEW - Display the winner of the entire match
void showMatchWinner(int winner) {

  Serial.print("Player ");
  Serial.print(winner);
  Serial.println(" wins the match!");

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("P");
  lcd.print(winner);
  lcd.print(" wins match!");

  showScore();

  delay(3000);
}


// NEW - Reset both scores
void resetMatch() {

  player1Score = 0;
  player2Score = 0;
}