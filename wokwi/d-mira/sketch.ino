// D · Mira
// Robótica Competitiva · regra: RoboCore Sumô v3.1
//
// Escreva a função mira(). d[0..4] são as distâncias
// (cm) dos sensores em -60, -30, 0, +30 e +60 graus;
// 0 = não vê nada.
// TESTE: digite a entrada do exemplo no monitor serial.
// ROBÔ: os 5 potenciômetros são os sensores (todo
//   para a esquerda = 0). O brilho dos LEDs é a
//   força do motor.

String mira(int d[5]) {
  // TODO: "BUSCA", "FRENTE v", "GIRA ESQ v"
  // ou "GIRA DIR v"
  return "BUSCA";
}

// ----- daqui para baixo não precisa mexer -----
const int POT[5] = {A0, A1, A2, A3, A4};
const int LED_ESQ = 9, LED_FRENTE = 10;  // PWM
const int LED_DIR = 11;

long lerInt() {
  while (!Serial.available()) {}
  return Serial.parseInt();
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  Serial.println("Modo TESTE: digite a entrada do");
  Serial.println("exemplo, uma linha por vez.");
  pinMode(LED_ESQ, OUTPUT);
  pinMode(LED_FRENTE, OUTPUT);
  pinMode(LED_DIR, OUTPUT);
}

void loop() {
  int d[5];
  if (Serial.available()) {          // teste   
    long n = lerInt();
    for (long i = 0; i < n; i++) {
      for (int k = 0; k < 5; k++) d[k] = lerInt();
      Serial.println(mira(d));
    }
    return;
  }
  for (int k = 0; k < 5; k++) {      // robô
    int v = analogRead(POT[k]);
    v = map(v, 0, 1023, 0, 80);
    d[k] = v < 3 ? 0 : v;
  }
  String r = mira(d);
  int sp = r.lastIndexOf(' ');
  int forca = r.substring(sp + 1).toInt();
  int busca = (r == "BUSCA" && millis() % 600 < 300)
              ? 60 : 0;
  bool esq = r.startsWith("GIRA ESQ");
  bool dir = r.startsWith("GIRA DIR");
  analogWrite(LED_ESQ, esq ? forca : busca);
  analogWrite(LED_FRENTE,
              r.startsWith("FRENTE") ? forca : 0);
  analogWrite(LED_DIR, dir ? forca : busca);
}
