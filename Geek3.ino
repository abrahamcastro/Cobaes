#include <Wire.h>
#include <Servo.h>

#define SLAVE_ADDRESS 0x08

Servo s1;
Servo s2;

volatile bool nuevoDato = false; 
int grados[9];
int val = 0;
int anterior = 0;

void setup() 
{
  Serial.begin(9600);

  Wire.begin(SLAVE_ADDRESS);
  Wire.onReceive(receiveData);

  // Posición inicial
  s1.attach(9, 500, 2500); 
  s1.writeMicroseconds(map(anterior, 0, 360, 500, 2500));

  delay(500);
}

void loop() 
{
  if (nuevoDato) {
    nuevoDato = false;

    int comando = grados[0];
    int angulo = map(grados[1], 0, 90, 0, 180);

    if (comando == 1) {
      if (angulo > anterior) {
        // Ascendente
        for (int k = anterior; k <= angulo; k++) {
          s1.writeMicroseconds(map(k, 0, 360, 500, 2500));
          delay(7);
        }
      } else {
        // Descendente ✅ CORREGIDO
        for (int k = anterior; k >= angulo; k--) {
          s1.writeMicroseconds(map(k, 0, 360, 500, 2500));
          delay(7);
        }
      }
      anterior = angulo; // ✅ CORREGIDO
      Serial.println(grados[1]);
    }
    else if (comando == 2) {
      // Tu lógica para comando 2 aquí
    }
  }
}

// -------- I2C --------

void receiveData(int byteCount)
{
  int i = 0;
  while (Wire.available() > 0 && i < 9) {
    grados[i++] = Wire.read();
  }
  nuevoDato = true;
}