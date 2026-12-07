// Quanto o robô anda
// Robótica Competitiva · variáveis
//
// Escreva a função distancia(). Ela recebe o diâmetro
// da roda (mm) e as voltas, e devolve os cm andados.
// Clique em ▶: o JUIZ testa sua função em vários
//   casos e diz ACEITO ou onde errou.
// Depois, no modo TESTE, digite a entrada do exemplo
//   no monitor serial, uma linha por vez.

float distancia(float diametro, float voltas) {
  // TODO: perímetro = PI * diametro (em mm).
  // Multiplique pelas voltas e passe para cm.
  return 0;
}

// ----- daqui para baixo não precisa mexer -----
const float CASO[7][3] = { // diâmetro, voltas, cm
  {32, 10, 100.531}, {40, 2.5, 31.416},
  {65, 1, 20.420},   {50, 0, 0},
  {100, 1000, 31415.927}, {10, 3, 9.425},
  {66, 7.5, 155.509}};

void juiz() {
  Serial.println("JUIZ: testando distancia()...");
  int ok = 0;
  for (int i = 0; i < 7; i++) {
    float r = distancia(CASO[i][0], CASO[i][1]);
    Serial.print("caso ");
    Serial.print(i + 1);
    if (fabs(r - CASO[i][2]) <= 0.05) {
      Serial.println(": OK");
      ok++;
      continue;
    }
    Serial.println(": ERRADO");
    Serial.print("  entrada: ");
    Serial.print(CASO[i][0], 1);
    Serial.print(" ");
    Serial.println(CASO[i][1], 1);
    Serial.print("  esperado: ");
    Serial.println(CASO[i][2], 1);
    Serial.print("  recebido: ");
    Serial.println(r, 1);
  }
  Serial.print("RESULTADO: ");
  Serial.print(ok == 7 ? "ACEITO (" : "");
  Serial.print(ok);
  Serial.println(ok == 7 ? "/7)" : "/7 casos certos");
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  juiz();
  Serial.println();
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
