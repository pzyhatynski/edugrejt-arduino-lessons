#include <Servo.h>


int pot = 9;
int servo = 3;
int value;
int angle;



void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
Servo Servo1;
Servo1.attach(servo);
pinMode(pot,INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
value = analogRead(pot);
Serial.println(value);
angle = map(value,0,1023,0,180);

Servo1.write(angle);



}
