// A · Largada — Robótica Competitiva
// Escreva a função largada(). Ela é usada de dois jeitos:
//  - MODO MARATONA: digite a entrada do problema no monitor serial (aqui embaixo).
//  - MODO ROBÔ: aperte o botão verde (sinal de largada) e veja os LEDs.

String largada(long t) {
  // TODO: devolva "ESPERA k" (k = segundos que faltam, arredondado para cima) ou "LUTA"
  return "LUTA";
}

// ----- daqui para baixo você não precisa mexer -----
const int BOTAO = 2, LED_ESPERA = 12, LED_LUTA = 13;
long inicio = -1;

long lerInt() { while (!Serial.available()) {} return Serial.parseInt(); }

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  pinMode(BOTAO, INPUT_PULLUP);
  pinMode(LED_ESPERA, OUTPUT);
  pinMode(LED_LUTA, OUTPUT);
}

void loop() {
  if (Serial.available()) {                 // modo maratona
    long n = lerInt();
    for (long i = 0; i < n; i++) Serial.println(largada(lerInt()));
    return;
  }
  if (digitalRead(BOTAO) == LOW) inicio = millis();   // modo robô
  if (inicio < 0) return;
  String r = largada(millis() - inicio);
  bool esperando = r.startsWith("ESPERA");
  digitalWrite(LED_ESPERA, esperando && (millis() - inicio) % 1000 < 300);
  digitalWrite(LED_LUTA, !esperando);
}
