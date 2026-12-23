
const int PwmPin = 3;
const int digitalReadPin=4;
int pwm_value = 10;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(PwmPin,OUTPUT);
  pinMode(digitalReadPin,INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int check = digitalRead(digitalReadPin);
  Serial.println(check);
 


}
