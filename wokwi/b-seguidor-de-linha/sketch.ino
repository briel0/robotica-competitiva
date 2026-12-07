// B · Seguidor de linha
// Robótica Competitiva · regra: RoboCore Seguidor
//
// Escreva a função decidir(). Ela é usada de 2 jeitos:
// TESTE: digite a entrada do exemplo no monitor serial.
// ROBÔ: as 3 chaves são os sensores (esquerda,
//   centro, direita). Chave para a esquerda =
//   sensor vendo a LINHA BRANCA (1).

String decidir(int e, int c, int d) {
  // TODO: "CRUZAMENTO", "PERDIDO", "ESQ", "DIR"
  // ou "FRENTE"
  return "FRENTE";
}

// ----- daqui para baixo não precisa mexer -----
const int SENSOR[3] = {2, 3, 4};
const int LED_ESQ = 10, LED_FRENTE = 11;
const int LED_DIR = 12;

long lerInt() {
  while (!Serial.available()) {}
  return Serial.parseInt();
}

void acender(bool esq, bool frente, bool dir) {
  digitalWrite(LED_ESQ, esq);
  digitalWrite(LED_FRENTE, frente);
  digitalWrite(LED_DIR, dir);
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  Serial.println("Modo TESTE: digite a entrada do");
  Serial.println("exemplo, uma linha por vez.");
  for (int i = 0; i < 3; i++) {
    pinMode(SENSOR[i], INPUT_PULLUP);
  }
  pinMode(LED_ESQ, OUTPUT);
  pinMode(LED_FRENTE, OUTPUT);
  pinMode(LED_DIR, OUTPUT);
}

void loop() {
  if (Serial.available()) {          // teste   
    long n = lerInt();
    for (long i = 0; i < n; i++) {
      int e = lerInt(), c = lerInt();
      int d = lerInt();
      Serial.println(decidir(e, c, d));
    }
    return;
  }
  int s[3];                          // robô
  for (int i = 0; i < 3; i++) {
    s[i] = digitalRead(SENSOR[i]) == LOW;
  }
  String r = decidir(s[0], s[1], s[2]);
  bool pisca = millis() % 400 < 200;
  if (r == "CRUZAMENTO") acender(1, 1, 1);
  else if (r == "PERDIDO") acender(pisca, 0, pisca);
  else acender(r == "ESQ", r == "FRENTE", r == "DIR");
}
