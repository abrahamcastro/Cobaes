#include <Wire.h>
#include <Servo.h>

#define SLAVE_ADDRESS 0x08
const unsigned long TIMEOUT_MS = 400; 
Servo s1;
Servo s2;
byte respuesta = 0;
volatile bool nuevoDato = false; 
int grados[9];
int gad = 0;
int gad2 = 0;
int val = 0;

void setup() 
{
 Serial.begin(9600);
  for (int k=0;k<9;k++){
    grados[k]=0;
  }
  s1.attach(9);
  s2.attach(10);

  Wire.begin(SLAVE_ADDRESS);
  Wire.onReceive(receiveData);
  Wire.onRequest(sendData);


s1.write(180);
s2.write(0);
unsigned long inicio = millis();
while (millis() - inicio < TIMEOUT_MS) {delay(10);}
s1.detach();
s2.detach();
}

void loop() 
{
  
  if (nuevoDato) {
    nuevoDato = false;
    if (grados[0]==1){
      s1.attach(9);
 

    gad =grados[1]; //map(grados[1], 0, 127, 0, 180);
    Serial.println(grados[0]);
    Serial.println(grados[1]);
    s1.write(gad);
    unsigned long inicio = millis();
    while (millis() - inicio < TIMEOUT_MS) {delay(10);}
    s1.detach();
    }
    if (grados[0]==2){
       s2.attach(10);
    gad = grados[1]; //map(grados[1], 0, 127, 0, 180);
    Serial.println(grados[0]);
    Serial.println(grados[1]);
    s2.write(gad);
    unsigned long inicio = millis();
    while (millis() - inicio < TIMEOUT_MS) {
    delay(10);
      }
    s2.detach();
    }

   
  }
}


void receiveData(int byteCount)
{
  int i = 0;
  while (Wire.available() > 0 && i < 9) {
    val = Wire.read();
    grados[i] = val;
    i++;
  }

  nuevoDato = true; 
}


void sendData()
{
    Wire.write(&respuesta,1);
}
