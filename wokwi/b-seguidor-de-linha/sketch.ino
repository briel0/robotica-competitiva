// B · Seguidor de linha — Robótica Competitiva
// Escreva a função decidir(). Ela é usada de dois jeitos:
//  - MODO MARATONA: digite a entrada do problema no monitor serial (aqui embaixo).
//  - MODO ROBÔ: as 3 chaves são os sensores (esquerda, centro, direita). Chave para a
//    esquerda = sensor vendo PRETO (1). Os LEDs mostram a decisão.

String decidir(int e, int c, int d) {
  // TODO: devolva "CRUZAMENTO", "PERDIDO", "ESQ", "DIR" ou "FRENTE"
  return "FRENTE";
}

// ----- daqui para baixo você não precisa mexer -----
const int SENSOR[3] = {2, 3, 4};
const int LED_ESQ = 10, LED_FRENTE = 11, LED_DIR = 12;

long lerInt() { while (!Serial.available()) {} return Serial.parseInt(); }

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  for (int i = 0; i < 3; i++) pinMode(SENSOR[i], INPUT_PULLUP);
  pinMode(LED_ESQ, OUTPUT); pinMode(LED_FRENTE, OUTPUT); pinMode(LED_DIR, OUTPUT);
}

void loop() {
  if (Serial.available()) {                 // modo maratona
    long n = lerInt();
    for (long i = 0; i < n; i++) {
      int e = lerInt(), c = lerInt(), d = lerInt();
      Serial.println(decidir(e, c, d));
    }
    return;
  }
  int s[3];                                 // modo robô
  for (int i = 0; i < 3; i++) s[i] = digitalRead(SENSOR[i]) == LOW ? 1 : 0;
  String r = decidir(s[0], s[1], s[2]);
  bool pisca = millis() % 400 < 200;
  if (r == "CRUZAMENTO") { digitalWrite(LED_ESQ, HIGH); digitalWrite(LED_FRENTE, HIGH); digitalWrite(LED_DIR, HIGH); }
  else if (r == "PERDIDO") { digitalWrite(LED_ESQ, pisca); digitalWrite(LED_FRENTE, LOW); digitalWrite(LED_DIR, pisca); }
  else { digitalWrite(LED_ESQ, r == "ESQ"); digitalWrite(LED_FRENTE, r == "FRENTE"); digitalWrite(LED_DIR, r == "DIR"); }
}
