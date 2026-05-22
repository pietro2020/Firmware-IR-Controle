# Projeto Controle Remoto IR com Arduino e LED RGB

Este projeto demonstra como criar um sistema de controle de iluminação utilizando um **Controle Remoto Infravermelho (IR)**, um **Sensor Receptor** e um **LED RGB** gerenciados por um **Arduino Uno**. Com este guia, você aprenderá a ler comandos de qualquer controle remoto e utilizá-los para acionar diferentes cores e efeitos visuais.

---

## Índice
1. [Como Funciona a Comunicação IR?](#-como-funciona-a-comunicação-ir)
2. [A Biblioteca IRremote](#-a-biblioteca-irremote)
3. [Componentes Necessários](#-componentes-necessários)
4. [Esquema de Ligação (Pinagem)](#-esquema-de-ligação-pinagem)
5. [Como Usar (Passo a Passo)](#-como-usar-passo-a-passo)
6. [Código-Fonte Comentado](#-código-fonte-comentado)

---

## Como Funciona a Comunicação IR?

A comunicação por infravermelho utiliza luz invisível ao olho humano para transmitir dados. Quando você aperta um botão no controle remoto:

1. O controle pisca um LED interno de infravermelho em uma frequência específica (geralmente **38 kHz**).
2. Essas piscadas formam um padrão binário (uma sequência de zeros e uns) que representa um protocolo (como NEC, Sony, RC5).
3. O sensor receptor capta essa luz, filtra o ruído do ambiente e entrega esse sinal mastigado para o pino digital do Arduino.
4. O Arduino traduz esse sinal em um **número decimal/hexadecimal único** para cada botão.

---

## A Biblioteca `IRremote`

Nas versões mais recentes da biblioteca `IRremote` (versão 3.0 ou superior), a estrutura de código mudou para ficar mais moderna e eficiente, utilizando o objeto global `IrReceiver`.

Os 4 pilhas principais da biblioteca usados neste projeto são:
* `IrReceiver.begin(pino)`: Inicializa o receptor no pino configurado.
* `IrReceiver.decode()`: Retorna um valor verdadeiro (`true`) se o sensor tiver capturado e decodificado algum sinal do controle.
* `IrReceiver.decodedIRData.decodedRawData`: Armazena o código numérico limpo e bruto enviado pelo botão do controle.
* `IrReceiver.resume()`: Reinicia o receptor e limpa o buffer para que ele possa ler o próximo botão pressionado.

---

## Componentes Necessários

| Componente | Quantidade | Função |
| :--- | :---: | :--- |
| **Arduino Uno R3** | 1 | Microcontrolador principal |
| **Sensor de Infravermelho (Receptor)** | 1 | Capturar o sinal óptico do controle |
| **Controle Remoto IR** | 1 | Enviar os comandos de teste |
| **LED RGB** | 1 | Exibir as cores (Atuador) |
| **Resistores de 330 Ohms** | 3 | Proteger os pinos do LED RGB contra sobrecarga |
| **Protoboard & Jumpers** | - | Conexão física dos componentes |

---

## Esquema de Ligação (Pinagem)

Certifique-se de conectar os pinos de acordo com a tabela abaixo:

| Componente | Pino do Componente | Pino do Arduino |
| :--- | :--- | :---: |
| **Sensor IR** | Sinal (Out) | **Pino 2** |
| **LED RGB** | Terminal Vermelho (R) | **Pino 11** (com resistor de 330 Ohm) |
| **LED RGB** | Terminal Azul (B) | **Pino 12** (com resistor de 330 Ohm) |
| **LED RGB** | Terminal Verde (G) | **Pino 13** (com resistor de 330 Ohm) |
| **LED RGB** | Cátodo Comum (GND) | **GND** |

> **Nota:** Se o seu LED RGB for **Anodo Comum**, o pino mais longo deve ir no `5V`, e as lógicas de `HIGH` e `LOW` no código serão invertidas! O código abaixo foi feito pensando em um LED **Cátodo Comum** (pino longo no `GND`).

---

## Como Usar (Passo a Passo)

### 1. Descobrir os códigos do SEU controle
Controles remotos diferentes enviam códigos diferentes. Para mapear o seu controle:
1. Monte o circuito e carregue o código abaixo no Arduino.
2. Abra o **Monitor Serial** da IDE do Arduino (ajuste a velocidade para **9600 bps**).
3. Aponte o controle para o sensor e aperte os botões.
4. Anote os números gigantes que vão aparecer na tela.

### 2. Substituir no código
No arquivo do código, procure pelas linhas de validação `if (codigo == ...)` e substitua os números que estão lá pelos números que você acabou de anotar no Monitor Serial para as funções de Desligar, Branco, Vermelho, Verde, Azul e Piscar.

---

## Código-Fonte Comentado

```cpp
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