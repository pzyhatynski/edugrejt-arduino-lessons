int LEDBlink = 13;

void setup() {
  // put your setup code here, to run once:
 pinMode(LEDBlink, OUTPUT);
 

}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(LEDBlink,HIGH);
  delay(1000);
  digitalWrite(LEDBlink,LOW);
  delay(1000);

}
