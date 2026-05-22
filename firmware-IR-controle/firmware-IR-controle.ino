#include <IRremote.h>

int sensor = 2;
int red = 9;
int green = 11;
int blue = 10;

int brilhoMax = 255;
int estadoCor = 0;

bool piscando = false;
int passoPisca = 0;
unsigned long tempoUltimoPasso = 0;

void setup() {
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);

  Serial.begin(9600);
  IrReceiver.begin(sensor);

  desligarTudo();
}

void loop() {
  if (IrReceiver.decode()) {
    unsigned long codigo = IrReceiver.decodedIRData.decodedRawData;

    if (codigo == 0) {
      IrReceiver.resume();
      return;
    }
    Serial.println(codigo);

    // Seta Cima - Aumentar brilho (ignorado se estiver piscando)
    if (codigo == 3877175040) {
      if (!piscando) {
        brilhoMax = brilhoMax + 50;
        if (brilhoMax > 255) brilhoMax = 255;
        atualizarCor();
      }
    }
    // Seta Baixo - Diminuir brilho (ignorado se estiver piscando)
    else if (codigo == 2907897600) {
      if (!piscando) {
        brilhoMax = brilhoMax - 50;
        if (brilhoMax < 0) brilhoMax = 0;
        atualizarCor();
      }
    }
    // Desligar
    else if (codigo == 3860463360) {
      desligarTudo();
      piscando = false;
    }
    // Branco
    else if (codigo == 3141861120) {
      estadoCor = 1;
      piscando = false;
      atualizarCor();
    }
    // Vermelho
    else if (codigo == 3125149440) {
      estadoCor = 2;
      piscando = false;
      atualizarCor();
    }
    // Verde
    else if (codigo == 3108437760) {
      estadoCor = 3;
      piscando = false;
      atualizarCor();
    }
    // Azul
    else if (codigo == 3091726080) {
      estadoCor = 4;
      piscando = false;
      atualizarCor();
    }
    // Piscar
    else if (codigo == 3810328320) {
      piscando = true;
      passoPisca = 0;
      tempoUltimoPasso = millis();
    }

    IrReceiver.resume();
  }

  if (piscando) {
    rodarPisca();
  }
}

void desligarTudo() {
  estadoCor = 0;
  analogWrite(red, 0);
  analogWrite(green, 0);
  analogWrite(blue, 0);
}

void atualizarCor() {
  if (estadoCor == 0) {
    analogWrite(red, 0);
    analogWrite(green, 0);
    analogWrite(blue, 0);
  }
  else if (estadoCor == 1) {  // Branco (azul fixo em 255)
    analogWrite(red, brilhoMax);
    analogWrite(green, brilhoMax);
    analogWrite(blue, 255);   // <-- azul sempre máximo
  }
  else if (estadoCor == 2) {  // Vermelho
    analogWrite(red, brilhoMax);
    analogWrite(green, 0);
    analogWrite(blue, 0);
  }
  else if (estadoCor == 3) {  // Verde
    analogWrite(red, 0);
    analogWrite(green, brilhoMax);
    analogWrite(blue, 0);
  }
  else if (estadoCor == 4) {  // Azul (fixo em 255)
    analogWrite(red, 0);
    analogWrite(green, 0);
    analogWrite(blue, 255);   // <-- azul sempre máximo
  }
}

void rodarPisca() {
  const unsigned long intervalo = 900;

  if (millis() - tempoUltimoPasso >= intervalo) {
    tempoUltimoPasso = millis();

    if (passoPisca == 0) { // vermelho
      analogWrite(red, brilhoMax);
      analogWrite(green, 0);
      analogWrite(blue, 0);
    }
    else if (passoPisca == 1) { // amarelo
      analogWrite(red, brilhoMax);
      analogWrite(green, brilhoMax);
      analogWrite(blue, 0);
    }
    else if (passoPisca == 2) { // verde
      analogWrite(red, 0);
      analogWrite(green, brilhoMax);
      analogWrite(blue, 0);
    }
    else if (passoPisca == 3) { // ciano (azul fixo)
      analogWrite(red, 0);
      analogWrite(green, brilhoMax);
      analogWrite(blue, 255);   // azul sempre no máximo
    }
    else if (passoPisca == 4) { // azul (fixo)
      analogWrite(red, 0);
      analogWrite(green, 0);
      analogWrite(blue, 255);
    }
    else if (passoPisca == 5) { // apagado
      analogWrite(red, 0);
      analogWrite(green, 0);
      analogWrite(blue, 0);
    }

    passoPisca++;

    if (passoPisca > 5) {
      piscando = false;
      atualizarCor();  // restaura a cor que estava antes da piscada
    }
  }
}