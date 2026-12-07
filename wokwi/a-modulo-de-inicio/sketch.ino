// A · Módulo de início
// Robótica Competitiva · regra: RoboCore Sumô v3.1
//
// Escreva a função receber(). Ela é usada de 2 jeitos:
// TESTE: digite a entrada do exemplo no monitor serial.
// ROBÔ: os 3 botões são as teclas do controle do
//   juiz (1 Pronto, 2 Start, 3 Stop). O botão
//   RESET do Arduino é "desligar e religar".

String estado = "AGUARDANDO";

String receber(int tecla) {
  // TODO: atualize "estado" e devolva o novo valor
  return estado;
}

// ----- daqui para baixo não precisa mexer -----
const int BOTAO[3] = {2, 3, 4};
const int LED_PRONTO = 10, LED_LUTA = 11;
const int LED_PARADO = 12;

long lerInt() {
  while (!Serial.available()) {}
  return Serial.parseInt();
}

void mostrar(String e) {
  digitalWrite(LED_PRONTO, e == "PRONTO");
  digitalWrite(LED_LUTA, e == "LUTA");
  digitalWrite(LED_PARADO, e == "PARADO");
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  Serial.println("Modo TESTE: digite a entrada do");
  Serial.println("exemplo, uma linha por vez.");
  for (int i = 0; i < 3; i++) {
    pinMode(BOTAO[i], INPUT_PULLUP);
  }
  pinMode(LED_PRONTO, OUTPUT);
  pinMode(LED_LUTA, OUTPUT);
  pinMode(LED_PARADO, OUTPUT);
}

void loop() {
  if (Serial.available()) {          // teste   
    long n = lerInt();
    for (long i = 0; i < n; i++) {
      Serial.println(receber(lerInt()));
    }
    return;
  }
  for (int i = 0; i < 3; i++) {      // robô
    if (digitalRead(BOTAO[i]) == LOW) {
      mostrar(receber(i + 1));
      delay(250);                    // anti-repique
    }
  }
}
