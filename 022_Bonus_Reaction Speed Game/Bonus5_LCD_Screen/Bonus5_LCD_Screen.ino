// Lesson objectives:
// - Understand how to use external libraries.
// - Configure a 16x2 LCD screen.
// - Display text and variables on the LCD.
// - Use lcd.clear() and lcd.setCursor().
// - Extend the user interface without changing the game logic.

// NEW:
// - LiquidCrystal library.
// - LCD object.
// - LCD initialization in setup().

// CHANGED:
// - showReadyMessage() - displays the preparation message.
// - startRound() - displays the starting message.
// - showWinner() - displays the winner and reaction time.
// - showFalseStart() - displays the false start message.


#include <LiquidCrystal.h>

// NEW - LCD configuration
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


void setup() {

  setupPins();

  randomSeed(analogRead(A0));
  Serial.begin(9600);

  // NEW - Initialize the LCD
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


// CHANGED - Display the preparation message on the LCD
void showReadyMessage() {

  Serial.println("Get ready!");

  // NEW
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Get ready!");

  lcd.setCursor(0, 1);
  lcd.print("Watch green LED");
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


// CHANGED - Display the starting message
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

    // NEW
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


// CHANGED - Display the winner and reaction time on the LCD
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

  // NEW - Display winner on the first line
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Player ");
  lcd.print(winner);
  lcd.print(" wins!");

  // NEW - Display reaction time on the second line
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(reactionTime);
  lcd.print(" ms");
}


// CHANGED - Display the false start message
void showFalseStart(int player) {

  if (player == 1) {
    digitalWrite(falseLed1, HIGH);
    Serial.println("Player 1 - FALSE START!");
  }
  else {
    digitalWrite(falseLed2, HIGH);
    Serial.println("Player 2 - FALSE START!");
  }

  // NEW - Display false start information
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