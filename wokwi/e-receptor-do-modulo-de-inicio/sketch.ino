// E · Receptor do módulo de início
// Robótica Competitiva · regra: RoboCore Sumô v3.1
//
// O CÓDIGO ESTÁ PRONTO. Sua tarefa é ligar os fios:
//   receptor IR: GND -> GND, VCC -> 5V, DAT -> pino 2
//   pino 8  -> resistor -> LED amarelo (PRONTO)
//   pino 9  -> resistor -> LED verde (LUTA)
//   pino 10 -> resistor -> LED vermelho (PARADO)
//   perna reta (catodo) de cada LED -> GND
// Fio: clique na ponta de um pino e depois na do
// outro. Apagar: clique no fio e aperte Delete.
//
// Depois clique em ▶: os LEDs piscam em ordem.
// Então clique no controle e aperte 1, 2, 3 e 0.
// (No robô real o controle é Sony; aqui é NEC.)

#include <IRremote.hpp>

const int RECEPTOR = 2;
const int LED[3] = {8, 9, 10};
const char *NOME[3] = {"PRONTO", "LUTA", "PARADO"};
int estado = -1; // -1 = AGUARDANDO

void mostrar() {
  for (int i = 0; i < 3; i++)
    digitalWrite(LED[i], i == estado);
  if (estado < 0) Serial.println("AGUARDANDO");
  else Serial.println(NOME[estado]);
}

int tecla(int cmd) { // teclas do controle do Wokwi
  if (cmd == 104) return 0;
  if (cmd == 48) return 1;
  if (cmd == 24) return 2;
  if (cmd == 122) return 3;
  return -1;
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) pinMode(LED[i], OUTPUT);
  Serial.println("Teste: cada LED deve piscar.");
  for (int i = 0; i < 3; i++) {
    Serial.print("  ");
    Serial.println(NOME[i]);
    digitalWrite(LED[i], HIGH);
    delay(700);
    digitalWrite(LED[i], LOW);
    delay(200);
  }
  Serial.println("Nao piscou? Confira o fio e o lado");
  Serial.println("do LED (perna dobrada vai no pino).");
  IrReceiver.begin(RECEPTOR);
  Serial.println("Agora use o controle: 1, 2, 3, 0.");
  mostrar();
}

void loop() {
  if (!IrReceiver.decode()) return;
  int cmd = IrReceiver.decodedIRData.command;
  IrReceiver.resume();
  int t = tecla(cmd);
  if (t < 0) {
    Serial.println("tecla sem funcao (use 1, 2, 3, 0)");
    return;
  }
  Serial.print("tecla ");
  Serial.print(t);
  Serial.print(" -> ");
  if (t == 0) estado = -1;
  else if (t == 3) estado = 2;
  else if (t == 1 && estado == -1) estado = 0;
  else if (t == 2 && estado == 0) estado = 1;
  mostrar();
}
