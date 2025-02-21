
#include <SoftwareSerial.h>


//GPS
 String gps=" ";
 //String gps_message;
 int gps_tx=12;
 int gps_rx=9;
 SoftwareSerial serial_gps(gps_tx,gps_rx);

//SIM
  int gsm_pin_tx=11;
  int gsm_pin_rx=10;
  SoftwareSerial serial_gsm(gsm_pin_tx,gsm_pin_rx);

//sensors
  int pinSensor1_echo=13;
  int pinSensor1_trig=8;
  int pinSensor2_echo=4;
  int pinSensor2_trig=5;

//led

int  pin_led=7;

//buzzer

int buzzer_pin=6;

//cm

int cm;
int cm1;


long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  long dur=pulseIn(echoPin, HIGH);
  long dist = (dur/2)*0.0343;
  return dist;
}

void update_gsm()
{
   while (serial_gsm.available()>0) {
    Serial.write(serial_gsm.read()); 
   }
}

void gsm_commands(String command_at)
{
  serial_gsm.println(command_at);
}

void setup() {

Serial.begin(9600);

serial_gsm.begin(9600);

serial_gps.begin(9600);

delay(5000);

pinMode(pin_led,OUTPUT);

pinMode(buzzer_pin,OUTPUT);

pinMode(pinSensor1_trig,OUTPUT);

pinMode(pinSensor1_echo,INPUT);

pinMode(pinSensor2_trig,OUTPUT);

pinMode(pinSensor2_echo,INPUT);



Serial.println("start SIM800L");


//SIM message
  delay(100);
  serial_gps.listen();
  while(serial_gps.available())
  {
    char data=serial_gps.read();
    gps+=data;
  }
  serial_gsm.listen();
  gsm_commands("AT");// handshake
  update_gsm();
  delay(2000);
  gsm_commands("AT+CREG=1");
  update_gsm();
  delay(2000);
  gsm_commands("AT+CSQ");
  update_gsm();
  delay(2000);
  gsm_commands("AT+CREG?");
  update_gsm();
  delay(2000);
  gsm_commands("AT+CMGF=1"); // conf_text
  if(cm<=4 && cm1<=4)
  {
  Serial.println("send at");
  serial_gsm.println("AT+CMGS=\"+11111111111112\""); // phone 
  update_gsm();
  delay(2000);
  serial_gsm.println("It was accident");
  serial_gsm.println("In place" + gps);
  serial_gsm.write(26);
  update_gsm();
  }
 
}

void loop() {
  
  cm=readUltrasonicDistance(5,4);
  cm1=readUltrasonicDistance(8,13);
  //Serial.println("cm is: ");
  //Serial.println(cm);
  //Serial.println("cm1 is: ");
  //Serial.println(cm1);
  
  update_gsm();
  
  if((cm>=0&&cm<=400)&&(cm1>=0&&cm1<=400))
  {
   digitalWrite(pin_led,HIGH);
   digitalWrite(buzzer_pin,LOW);
   
  }
  if((cm>=5&&cm>400)&&(cm1>=5&&cm1>400))
  {
    digitalWrite(pin_led,HIGH);
    digitalWrite(buzzer_pin,HIGH);
    delay(100);
    digitalWrite(buzzer_pin,LOW);
    delay(100);
    digitalWrite(buzzer_pin,HIGH);
  }
  delay(100);
}
