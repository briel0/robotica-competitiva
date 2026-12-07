// C · Borda do dohyō — Robótica Competitiva
// Escreva a função passo(). Ela recebe a leitura de um tick e devolve o estado.
// Use variáveis "static" (ou globais) para lembrar o estado entre as chamadas.
//  - MODO MARATONA: digite a entrada do problema no monitor serial (aqui embaixo).
//  - MODO ROBÔ: a chave é o sensor de borda (para a esquerda = BRANCO, s = 1).
//    Um tick a cada 0,5 s; os LEDs mostram o estado.

String passo(int s) {
  // TODO: máquina de estados AVANCA -> RE (3 ticks) -> GIRA (2 ticks) -> AVANCA
  return "AVANCA";
}

// ----- daqui para baixo você não precisa mexer -----
const int SENSOR = 2, LED_AVANCA = 10, LED_RE = 11, LED_GIRA = 12;
unsigned long ultimo = 0;

long lerInt() { while (!Serial.available()) {} return Serial.parseInt(); }

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  pinMode(SENSOR, INPUT_PULLUP);
  pinMode(LED_AVANCA, OUTPUT); pinMode(LED_RE, OUTPUT); pinMode(LED_GIRA, OUTPUT);
}

void loop() {
  if (Serial.available()) {                 // modo maratona
    long n = lerInt();
    for (long i = 0; i < n; i++) Serial.println(passo(lerInt()));
    return;
  }
  if (millis() - ultimo < 500) return;      // modo robô: 1 tick a cada 0,5 s
  ultimo = millis();
  String r = passo(digitalRead(SENSOR) == LOW ? 1 : 0);
  digitalWrite(LED_AVANCA, r == "AVANCA");
  digitalWrite(LED_RE, r == "RE");
  digitalWrite(LED_GIRA, r == "GIRA");
}
