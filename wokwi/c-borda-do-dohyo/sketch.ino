// C · Borda do dohyō
// Robótica Competitiva · regra: RoboCore Sumô v3.1
//
// Escreva a função passo(). Ela recebe a leitura de
// um tick e devolve o estado. Use variáveis globais
// (ou static) para lembrar o estado entre chamadas.
// MARATONA: digite a entrada no monitor serial.
// ROBÔ: a chave é o sensor de borda (para a
//   esquerda = viu a tawara BRANCA, s = 1).
//   1 tick a cada 0,5 s.

String passo(int s) {
  // TODO: AVANCA -> RE (3 ticks) -> GIRA (2 ticks)
  return "AVANCA";
}

// ----- daqui para baixo não precisa mexer -----
const int SENSOR = 2;
const int LED_AVANCA = 10, LED_RE = 11;
const int LED_GIRA = 12;
unsigned long ultimo = 0;

long lerInt() {
  while (!Serial.available()) {}
  return Serial.parseInt();
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  pinMode(SENSOR, INPUT_PULLUP);
  pinMode(LED_AVANCA, OUTPUT);
  pinMode(LED_RE, OUTPUT);
  pinMode(LED_GIRA, OUTPUT);
}

void loop() {
  if (Serial.available()) {          // maratona
    long n = lerInt();
    for (long i = 0; i < n; i++) {
      Serial.println(passo(lerInt()));
    }
    return;
  }
  if (millis() - ultimo < 500) return;   // robô
  ultimo = millis();
  int s = digitalRead(SENSOR) == LOW;
  String r = passo(s);
  digitalWrite(LED_AVANCA, r == "AVANCA");
  digitalWrite(LED_RE, r == "RE");
  digitalWrite(LED_GIRA, r == "GIRA");
}
