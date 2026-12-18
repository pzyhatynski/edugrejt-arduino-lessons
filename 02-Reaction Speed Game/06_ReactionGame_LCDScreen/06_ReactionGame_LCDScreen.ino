#include <LiquidCrystal.h>
LiquidCrystal lcd(2, 3, 4, A0, A3, A4);

const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 5;
const int button2 = 6;


void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(whiteLed1, OUTPUT);
  pinMode(whiteLed2, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  randomSeed(analogRead(A5));

  // NEW - Start Serial communication
  Serial.begin(9600);
  lcd.begin(16, 2);
}

void loop() {

  // NEW - Round information
  Serial.println("Get ready!");

  lcd.clear();
  lcd.print("Reflex Game");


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

  // Random waiting time
  delay(random(1000, 4000));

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

  // NEW - Display the winner
  if (winner == 1) {
    Serial.println("Player 1 wins!");
    lcd.setCursor(0, 1);
    lcd.print("Player 1 wins!");
  }
  else {
    Serial.println("Player 2 wins!");
    lcd.setCursor(0, 1);
    lcd.print("Player 2 wins!");
  }

  delay(1500);

  digitalWrite(whiteLed1, LOW);
  digitalWrite(whiteLed2, LOW);


  delay(1000);

}
