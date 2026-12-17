
const int redLed = 9;
const int yellowLed = 10;
const int greenLed = 11;

const int buzzer = 7;

const int whiteLed1 = 8;
const int whiteLed2 = 12;

const int button1 = 5;
const int button2 = 6;

const int falseLed1 = A1;
const int falseLed2 = A2;

const int pointsToWin = 3;


void setup() {
  // put your setup code here, to run once:
pinMode(redLed,OUTPUT);
pinMode(yellowLed,OUTPUT);
pinMode(greenLed,OUTPUT);

pinMode(buzzer,OUTPUT);

pinMode(button1,INPUT_PULLUP);
pinMode(button2,INPUT_PULLUP);

pinMode(whiteLed1,OUTPUT);
pinMode(whiteLed2,OUTPUT);

pinMode(falseLed1,OUTPUT);
pinMode(falseLed2,OUTPUT);

randomSeed(analogRead(A0));
Serial.begin(9600);


}

void loop() {
  Serial.println("Get ready!");

  digitalWrite(redLed,HIGH);
  digitalWrite(buzzer,HIGH);
  delay(100);
  digitalWrite(buzzer,LOW);
  delay(900);
  digitalWrite(redLed,LOW);

  digitalWrite(yellowLed,HIGH);
  digitalWrite(buzzer,HIGH);
  delay(100);
  digitalWrite(buzzer,LOW);
  delay(900);
  digitalWrite(yellowLed,LOW);

  //Random waiting time
  delay(random(1000,4000));

  //GREEN LED AND START OF THE GAME
  digitalWrite(greenLed,HIGH);
  digitalWrite(buzzer,HIGH);
  delay(100);
  digitalWrite(buzzer,LOW);
  
  digitalWrite(whiteLed1,HIGH);
  digitalWrite(whiteLed2,HIGH);


  //both players can start pressing the button
  int winner = 0;

  while(winner == 0)
  {
    if(digitalRead(button1)==LOW)
    {
      winner = 1;
      digitalWrite(whiteLed2,LOW);
    }
    else if(digitalRead(button2)==LOW)
    {
      winner = 2;
      digitalWrite(whiteLed1,LOW);
    }
  }

  //End of round and Serial communicating who lost and who won

  digitalWrite(greenLed,LOW);
  if(winner ==1)
  {
    Serial.println("Player 1 wins");   
  } else {
    Serial.println("Player 2 wins");
  }

  delay(1500);

  digitalWrite(whiteLed1,LOW);
  digitalWrite(whiteLed2,LOW);

  delay(2000);

}
