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
# 🎮 Projeto Controle Remoto IR com Arduino e LED RGB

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

## 🗺️ Esquema de Ligação (Pinagem)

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
// C++ code - Projeto Controle Remoto IR com LED RGB
#include <IRremote.h>

// Definição dos Pinos
int sensor = 2;
int red = 11;
int green = 13;
int blue = 12;

void setup()
{
  // Configura os pinos como entrada/saída
  pinMode(sensor, INPUT_PULLUP);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
  
  // Inicializa a comunicação Serial para ver os códigos no PC
  Serial.begin(9600);
  
  // Inicializa o receptor IR no pino do sensor
  IrReceiver.begin(sensor);
}

void loop()
{
  // Verifica se recebeu algum sinal do controle
  if (IrReceiver.decode()) {

    // Guarda o código recebido em uma variável do tipo unsigned long (números grandes)
    unsigned long codigo = IrReceiver.decodedIRData.decodedRawData;

    // Ignora leituras inválidas ou ruídos (código 0)
    if (codigo == 0) {
      IrReceiver.resume();
      return;
    }
    
    // Mostra o código do botão pressionado no Monitor Serial
    Serial.print("Código recebido: ");
    Serial.println(codigo);

    // Reseta o estado dos LEDs para que uma cor não se misture com a outra
    digitalWrite(red, LOW);
    digitalWrite(green, LOW);
    digitalWrite(blue, LOW);

    // --- MAPEAMENTO DOS BOTÕES ---
    
    // Comando: Desligar tudo
    if (codigo == 3860463360) {
      digitalWrite(red, LOW);
      digitalWrite(green, LOW);
      digitalWrite(blue, LOW);
    }
    
    // Comando: Cor Branca (Liga todas as cores juntas)
    else if (codigo == 3141861120) {
      digitalWrite(red, HIGH);
      digitalWrite(green, HIGH);
      digitalWrite(blue, HIGH);
    }

    // Comando: Cor Vermelha
    else if (codigo == 3125149440) {
      digitalWrite(red, HIGH);
    }

    // Comando: Cor Verde
    else if (codigo == 3108437760) {
      digitalWrite(green, HIGH);
    }

    // Comando: Cor Azul
    else if (codigo == 3091726080) {
      digitalWrite(blue, HIGH);
    }
    
    // Comando: Efeito Piscar (Troca sequencial de cores com delay)
    else if (codigo == 3810328320) {
      digitalWrite(red, HIGH);
      delay(2000);
      digitalWrite(green, HIGH);
      delay(2000);
      digitalWrite(red, LOW);
      delay(2000);
      digitalWrite(blue, HIGH);
      delay(2000);
      digitalWrite(green, LOW);
      delay(2000);
      digitalWrite(blue, LOW);
    }

    // Prepara o sensor para receber o próximo comando
    IrReceiver.resume();
  }
}
