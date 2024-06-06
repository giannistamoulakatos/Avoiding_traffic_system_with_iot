
#include<LiquidCrystal.h>

//sensors
  int pinSensor1_echo=10;
  int pinSensor1_trig=13;
  int pinSensor2_echo=8;
  int pinSensor2_trig=11;

//led

int  pin_led=1;

//buzzer

int buzzer_pin=9;

// led display

const int rs_pin=6; 
const int db4=2; 
const int db5=3;
const int db6=4; 
const int db7=5;
const int e=7;
// int VO=9;

LiquidCrystal leddisplayfun(rs_pin,e,db4,db5,db6,db7);

//cm

int cm;
int cm1;



long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);  // Clear the trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  // Sets the trigger pin to HIGH state for 10 microseconds
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  // Reads the echo pin, and returns the sound wave travel time in microseconds
  long dur=pulseIn(echoPin, HIGH);
  long dist = (dur / 2.0) * 0.0343;
  return dist;
}


void setup() {

Serial.begin(9600);

leddisplayfun.begin(16,2);

pinMode(pin_led,OUTPUT);

pinMode(buzzer_pin,OUTPUT);

pinMode(pinSensor1_trig,OUTPUT);

pinMode(pinSensor1_echo,INPUT);

pinMode(pinSensor2_trig,OUTPUT);

pinMode(pinSensor2_echo,INPUT);

}

void loop() {

  cm=readUltrasonicDistance(13,10);
  cm1=readUltrasonicDistance(11,8);
  Serial.print(cm);
  Serial.print(cm1);
  
  
  
  if((cm>=0&&cm<=400)&&(cm1>=0&&cm1<=400))
  {
   leddisplayfun.setCursor(0,0);
   leddisplayfun.print("WARNING");
   leddisplayfun.setCursor(0,1);
   leddisplayfun.print(cm);
   leddisplayfun.setCursor(6,1);
   leddisplayfun.print(cm1);
   digitalWrite(pin_led,HIGH);
   digitalWrite(buzzer_pin,LOW);
   
  }
  else
  {
    leddisplayfun.setCursor(0,0);
    leddisplayfun.print("WARNING");
    leddisplayfun.setCursor(0,1);
    leddisplayfun.print(cm);
    leddisplayfun.setCursor(6,1);
    leddisplayfun.print(cm1);
    digitalWrite(pin_led,HIGH);
    digitalWrite(buzzer_pin,HIGH);
    delay(100);
    digitalWrite(buzzer_pin,LOW);
    delay(100);
    digitalWrite(buzzer_pin,HIGH);
  }

  delay(1000);

}
