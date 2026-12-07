// Atacar, mirar ou procurar
// Robótica Competitiva · condicionais · Mini Sumô
//
// Escreva a função reagir(). Ela recebe a leitura do
// sensor de distância (cm; 0 = não vê nada) e devolve
// "NADA", "MIRA" ou "ATACA".
// TESTE: clique em ▶ e digite a entrada do exemplo
//   no monitor serial, uma linha por vez.

String reagir(int cm) {
  // TODO: use if / else if / else.
  // 0 ou mais de 77 -> NADA; 1 a 20 -> ATACA;
  // 21 a 77 -> MIRA.
  return "NADA";
}

// ----- daqui para baixo não precisa mexer -----
void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  Serial.println("Modo TESTE: digite a entrada do");
  Serial.println("exemplo, uma linha por vez.");
  long n = Serial.parseInt();
  for (long i = 0; i < n; i++) {
    int cm = Serial.parseInt();
    Serial.println(reagir(cm));
  }
}

void loop() {}
