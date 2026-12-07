// Melhor volta do treino
// Robótica Competitiva · laços · Seguidor de linha
//
// Escreva validas() e melhor(). As duas percorrem o
// vetor t (n tempos em ms; 0 = volta inválida).
// Clique em ▶: o JUIZ testa suas funções em vários
//   casos e diz ACEITO ou onde errou.
// Depois, no modo TESTE, digite a entrada do exemplo
//   no monitor serial, uma linha por vez.

int validas(long t[], int n) {
  // TODO: conte quantos tempos são maiores que 0.
  return 0;
}

long melhor(long t[], int n) {
  // TODO: menor tempo maior que 0, ou -1 se não
  // houver nenhum.
  return -1;
}

// ----- daqui para baixo não precisa mexer -----
const int N_CASOS = 5;
long CASO[N_CASOS][6] = { // n, depois os tempos
  {5, 15320, 0, 14890, 15010, 0},
  {2, 0, 0},
  {1, 500},
  {3, 0, 700, 300},
  {4, 900, 800, 0, 800}};
const int VAL[N_CASOS] = {3, 0, 1, 2, 3};
const long MEL[N_CASOS] = {14890, -1, 500, 300, 800};

void juiz() {
  Serial.println("JUIZ: testando validas() e melhor()...");
  int ok = 0;
  for (int i = 0; i < N_CASOS; i++) {
    int n = CASO[i][0];
    long *t = &CASO[i][1];
    int v = validas(t, n);
    long m = melhor(t, n);
    Serial.print("caso ");
    Serial.print(i + 1);
    if (v == VAL[i] && m == MEL[i]) {
      Serial.println(": OK");
      ok++;
      continue;
    }
    Serial.println(": ERRADO");
    Serial.print("  tempos:");
    for (int k = 0; k < n; k++) {
      Serial.print(" ");
      Serial.print(t[k]);
    }
    Serial.println();
    Serial.print("  esperado: validas ");
    Serial.print(VAL[i]);
    Serial.print(", melhor ");
    Serial.println(MEL[i]);
    Serial.print("  recebido: validas ");
    Serial.print(v);
    Serial.print(", melhor ");
    Serial.println(m);
  }
  Serial.print("RESULTADO: ");
  Serial.print(ok == N_CASOS ? "ACEITO (" : "");
  Serial.print(ok);
  Serial.print("/");
  Serial.print(N_CASOS);
  Serial.println(ok == N_CASOS ? ")" : " casos certos");
}

long t[100];

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  juiz();
  Serial.println();
  Serial.println("Modo TESTE: digite a entrada do");
  Serial.println("exemplo, uma linha por vez.");
  int n = Serial.parseInt();
  for (int i = 0; i < n; i++) t[i] = Serial.parseInt();
  Serial.print("VALIDAS ");
  Serial.println(validas(t, n));
  long m = melhor(t, n);
  Serial.print("MELHOR ");
  if (m < 0) Serial.println("-");
  else Serial.println(m);
}

void loop() {}
