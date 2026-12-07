// D · Mira — Robótica Competitiva
// Escreva a função mira(). d[0..4] são as distâncias (cm) dos sensores em
// -60, -30, 0, +30 e +60 graus; 0 = não vê nada.
//  - MODO MARATONA: digite a entrada do problema no monitor serial (aqui embaixo).
//  - MODO ROBÔ: os 5 potenciômetros são os sensores (todo para a esquerda = 0, nada).
//    O brilho dos LEDs mostra a força do motor.

String mira(int d[5]) {
  // TODO: devolva "BUSCA", "FRENTE v", "GIRA ESQ v" ou "GIRA DIR v"
  return "BUSCA";
}

// ----- daqui para baixo você não precisa mexer -----
const int POT[5] = {A0, A1, A2, A3, A4};
const int LED_ESQ = 9, LED_FRENTE = 10, LED_DIR = 11;   // pinos com PWM

long lerInt() { while (!Serial.available()) {} return Serial.parseInt(); }

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(60000);
  pinMode(LED_ESQ, OUTPUT); pinMode(LED_FRENTE, OUTPUT); pinMode(LED_DIR, OUTPUT);
}

void loop() {
  int d[5];
  if (Serial.available()) {                 // modo maratona
    long n = lerInt();
    for (long i = 0; i < n; i++) {
      for (int k = 0; k < 5; k++) d[k] = lerInt();
      Serial.println(mira(d));
    }
    return;
  }
  for (int k = 0; k < 5; k++) {             // modo robô
    int v = map(analogRead(POT[k]), 0, 1023, 0, 80);
    d[k] = v < 3 ? 0 : v;
  }
  String r = mira(d);
  int forca = r.substring(r.lastIndexOf(' ') + 1).toInt();
  bool pisca = millis() % 600 < 300;
  analogWrite(LED_ESQ,    r.startsWith("GIRA ESQ") ? forca : (r == "BUSCA" && pisca ? 60 : 0));
  analogWrite(LED_FRENTE, r.startsWith("FRENTE") ? forca : 0);
  analogWrite(LED_DIR,    r.startsWith("GIRA DIR") ? forca : (r == "BUSCA" && pisca ? 60 : 0));
}
