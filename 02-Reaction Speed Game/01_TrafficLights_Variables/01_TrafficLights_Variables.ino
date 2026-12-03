/////Cel lekcji: uczeń buduje prostą sygnalizację świetlną z trzech LED-ów, 
/////poznaje zmienne przechowujące numery pinów
////uczy się sterować kilkoma wyjściami Arduino.

const int greenLed = 11;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  digitalWrite(redLed, HIGH);
  delay(1000);
  digitalWrite(redLed, LOW);

  digitalWrite(yellowLed, HIGH);
  delay(1000);
  digitalWrite(yellowLed, LOW);

  digitalWrite(greenLed, HIGH);
  delay(1000);
  digitalWrite(greenLed, LOW);
}