
const int potRead = A3;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  
}

void loop() {
  // put your main code here, to run repeatedly:
  int check = analogRead(potRead);
  Serial.println(check);
  delay(500);
 


}
