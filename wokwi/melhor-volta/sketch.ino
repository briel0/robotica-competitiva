// Melhor volta do treino
// Robótica Competitiva · laços · Seguidor de linha
//
// Escreva validas() e melhor(). As duas percorrem o
// vetor t (n tempos em ms; 0 = volta inválida).
// TESTE: clique em ▶ e digite a entrada do exemplo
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
long t[100];

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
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
