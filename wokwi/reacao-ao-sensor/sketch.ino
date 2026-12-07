// Atacar, mirar ou procurar
// Robótica Competitiva · condicionais · Mini Sumô
//
// Escreva a função reagir(). Ela recebe a leitura do
// sensor de distância (cm; 0 = não vê nada) e devolve
// "NADA", "MIRA" ou "ATACA".
// Clique em ▶: o JUIZ testa sua função em vários
//   casos e diz ACEITO ou onde errou.
// Depois, no modo TESTE, digite a entrada do exemplo
//   no monitor serial, uma linha por vez.

String reagir(int cm) {
  // TODO: use if / else if / else.
  // 0 ou mais de 77 -> NADA; 1 a 20 -> ATACA;
  // 21 a 77 -> MIRA.
  return "NADA";
}

// ----- daqui para baixo não precisa mexer -----
const int N_CASOS = 9;
const int ENTRADA[N_CASOS] = {0, 1, 15, 20, 21, 50,
                              77, 78, 400};
const char *ESPERADO[N_CASOS] = {
  "NADA", "ATACA", "ATACA", "ATACA", "MIRA", "MIRA",
  "MIRA", "NADA", "NADA"};

void juiz() {
  Serial.println("JUIZ: testando reagir()...");
  int ok = 0;
  for (int i = 0; i < N_CASOS; i++) {
    String r = reagir(ENTRADA[i]);
    Serial.print("caso ");
    Serial.print(i + 1);
    if (r == ESPERADO[i]) {
      Serial.println(": OK");
      ok++;
      continue;
    }
    Serial.println(": ERRADO");
    Serial.print("  entrada: ");
    Serial.println(ENTRADA[i]);
    Serial.print("  esperado: ");
    Serial.println(ESPERADO[i]);
    Serial.print("  recebido: ");
    Serial.println(r);
  }
  Serial.print("RESULTADO: ");
  Serial.print(ok == N_CASOS ? "ACEITO (" : "");
  Serial.print(ok);
  Serial.print("/");
  Serial.print(N_CASOS);
  Serial.println(ok == N_CASOS ? ")" : " casos certos");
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
    int cm = Serial.parseInt();
    Serial.println(reagir(cm));
  }
}

void loop() {}
