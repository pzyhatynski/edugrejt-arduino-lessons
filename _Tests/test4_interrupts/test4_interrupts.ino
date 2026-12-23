const int buttonPin = 2;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(buttonPin),
  turnOnLed, FALLING);
}

void loop() {

}

void turnOnLed() {
  digitalWrite(LED_BUILTIN, HIGH);
}


/////Jeżeli przytrzymasz przycisk przez 10 sekund, funkcja zostanie wykonana raz, w momencie wciśnięcia (pomijając drgania styków).