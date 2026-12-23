const int ledpin1 = 3;
const int ledpin2 = 4;
const int ledpin3 = 5;

const int button1 = 6;
const int button2 = 2;


void button2_pressed()
{
  Serial.println("WARNING. BUTTON PRESSED INITIALIZATION STARTED");
}

void setup() {

Serial.begin(9600);

attachInterrupt(0,button2_pressed,FALLING);
 // put your setup code here, to run once:
for ( int i=3; i<6;i++)
{
  pinMode(i,OUTPUT);
}
pinMode(button1,INPUT_PULLUP);
pinMode(button2,INPUT_PULLUP);

}

void loop() {
 
 

// put your main code here, to run repeatedly:
for(int i =3; i<6;i++)
{
  digitalWrite(i,HIGH);
  delay(1000);
  Serial.println("LED ON");
}

if(digitalRead(button1)==LOW)
{
  for(int i =3;i<6;i++)
{
  digitalWrite(i,LOW);
  delay(1000);
  Serial.println("BUTTON PRESSED, RESET DONE");
}
  for(int i=5;i>=3;i--)
{
  digitalWrite(i,HIGH);
  delay(1000);
  Serial.println("LED ON");
}

}
}
