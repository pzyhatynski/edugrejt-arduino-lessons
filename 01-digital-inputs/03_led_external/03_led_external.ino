const int ledPin = 2;
const int ledPin2 = 3;

void setup() {
  // put your setup code here, to run once:
  pinMode(ledPin,OUTPUT);
  pinMode(ledPin2,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(ledPin,HIGH);
  digitalWrite(ledPin2,HIGH);
    delay(1000);
  digitalWrite(ledPin2,LOW);
    delay(1000);

  
}
