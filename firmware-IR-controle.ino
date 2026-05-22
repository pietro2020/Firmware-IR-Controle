// C++ code
//

#include <IRremote.h>

int sensor = 2;
int red = 11;
int green = 13;
int blue = 12;

void setup()
{
  pinMode(sensor, INPUT_PULLUP);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
  
  Serial.begin(9600);
  
  IrReceiver.begin(sensor);
}

void loop()
{
  if (IrReceiver.decode()) {

    unsigned long codigo =
      IrReceiver.decodedIRData.decodedRawData;

    if (codigo == 0) {
      IrReceiver.resume();
      return;
    }
    Serial.println(codigo);

    // Desliga tudo primeiro
    digitalWrite(red, LOW);
    digitalWrite(green, LOW);
    digitalWrite(blue, LOW);
    
    // Desligar
    if (codigo == 3860463360) {
      digitalWrite(red, LOW);
      digitalWrite(green, LOW);
      digitalWrite(blue, LOW);
    }
    
    // Branco
    else if (codigo == 3141861120) {
      digitalWrite(red, HIGH);
      digitalWrite(green, HIGH);
      digitalWrite(blue, HIGH);
    }

    // Vermelho
    else if (codigo == 3125149440) {
      digitalWrite(red, HIGH);
    }

    // Verde
    else if (codigo == 3108437760) {
      digitalWrite(green, HIGH);
    }

    // Azul
    else if (codigo == 3091726080) {
      digitalWrite(blue, HIGH);
    }
    
    // Piscar
    else if (codigo == 3810328320) {
      digitalWrite(red, HIGH);
      digitalWrite(green, LOW);
      digitalWrite(blue, LOW);
      delay(2000);
      digitalWrite(red, HIGH);
      digitalWrite(green, HIGH);
      digitalWrite(blue, LOW);
      delay(2000);
      digitalWrite(red, LOW);
      digitalWrite(green, HIGH);
      digitalWrite(blue, LOW);
      delay(2000);
      digitalWrite(red, LOW);
      digitalWrite(green, HIGH);
      digitalWrite(blue, HIGH);
      delay(2000);
      digitalWrite(red, LOW);
      digitalWrite(green, LOW);
      digitalWrite(blue, HIGH);
      delay(2000);
      digitalWrite(red, LOW);
      digitalWrite(green, LOW);
      digitalWrite(blue, LOW);
      delay(2000);
    }

    IrReceiver.resume();
  }
}