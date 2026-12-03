////Explanation:
/// First circuit - no microcontroller - just 5V, button, resistor, LED, GND
/// Second circuit - we check if electricity flows using microcontroller. if it does, we put a pin to high, so electricity flows and powers a LED
/// Third circuit - we use smart input pullup solutions that does everythung for us.

const int Pin_read = 2;
const int Pin_write = 3;
const int Pin_pullup = 4;
const int Pin_final = 5;

void setup() {
  pinMode(Pin_read,INPUT);
  pinMode(Pin_write,OUTPUT);
  pinMode(Pin_pullup,INPUT_PULLUP);
  pinMode(Pin_final, OUTPUT);

}


void loop() {
  if (digitalRead(Pin_read) == HIGH) 
    {
    digitalWrite(Pin_write, HIGH);
    } else
    {
    digitalWrite(Pin_write,LOW);
    }

    if(digitalRead(Pin_pullup) == LOW)
    {
      digitalWrite(Pin_final, HIGH);
    } else
    {
      digitalWrite(Pin_final,LOW);
    }
}
