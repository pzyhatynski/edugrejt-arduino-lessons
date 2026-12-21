// Lesson objectives:
// - Create and call custom functions.
// - Pass arguments to functions.
// - Return values from functions.
// - Organize code into smaller, reusable sections.
// - Understand local and global variables.

const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 2;
const int button2 = 3;


void setup() {

  setupPins();

  randomSeed(analogRead(A0));
  Serial.begin(9600);
}


void loop() {

  showReadyMessage();

  showPreparationLights();

  waitBeforeStart();

  startRound();

  int winner = waitForWinner();

  showWinner(winner);

  resetRound();
}


// Configure all pins
void setupPins() {

  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(whiteLed1, OUTPUT);
  pinMode(whiteLed2, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
}


// Display the starting message
void showReadyMessage() {

  Serial.println("Get ready!");
}


// Control one preparation light and the buzzer
void showCountdownLight(int led) {

  digitalWrite(led, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);

  digitalWrite(buzzer, LOW);
  delay(900);

  digitalWrite(led, LOW);
}


// Show red and yellow lights
void showPreparationLights() {

  showCountdownLight(redLed);
  showCountdownLight(yellowLed);
}


// Wait for a random amount of time
void waitBeforeStart() {

  delay(random(1000, 4000));
}


// Start the round
void startRound() {

  digitalWrite(greenLed, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(100);

  digitalWrite(buzzer, LOW);

  digitalWrite(whiteLed1, HIGH);
  digitalWrite(whiteLed2, HIGH);
}


// Check which player pressed a button
int readPressedPlayer() {

  if (digitalRead(button1) == LOW) {
    return 1;
  }
  else if (digitalRead(button2) == LOW) {
    return 2;
  }

  return 0;
}


// Wait until one player presses a button
int waitForWinner() {

  int winner = 0;

  while (winner == 0) {

    winner = readPressedPlayer();
  }

  return winner;
}


// Display and indicate the winner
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


// Prepare for the next round
void resetRound() {

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);

  delay(1000);
}