// Quanto o robô anda
// Robótica Competitiva · variáveis
//
// Escreva a função distancia(). Ela recebe o diâmetro
// da roda (mm) e as voltas, e devolve os cm andados.
// TESTE: clique em ▶ e digite a entrada do exemplo
//   no monitor serial, uma linha por vez.

float distancia(float diametro, float voltas) {
  // TODO: perímetro = PI * diametro (em mm).
  // Multiplique pelas voltas e passe para cm.
  return 0;
}

// ----- daqui para baixo não precisa mexer -----
void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  Serial.println("Modo TESTE: digite a entrada do");
  Serial.println("exemplo, uma linha por vez.");
  long n = Serial.parseInt();
  for (long i = 0; i < n; i++) {
    float d = Serial.parseFloat();
    float v = Serial.parseFloat();
    Serial.println(distancia(d, v), 1);
  }
}

void loop() {}
