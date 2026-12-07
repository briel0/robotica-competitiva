// F · Sensor de distância
// Robótica Competitiva · Mini Sumô (dohyō de 77 cm)
//
// O CÓDIGO ESTÁ PRONTO. Sua tarefa é ligar os fios:
//   HC-SR04: VCC -> 5V, GND -> GND,
//            TRIG -> pino 9, ECHO -> pino 10
//   pino 7 -> resistor -> LED vermelho (ATACA)
//   perna reta (catodo) do LED -> GND
// Fio: clique na ponta de um pino e depois na do
// outro. Apagar: clique no fio e aperte Delete.
//
// Depois clique em ▶ e, com a simulação rodando,
// clique no sensor para mudar a distância.
// Abaixo de 20 cm o LED acende: hora de atacar!

const int TRIG = 9, ECHO = 10, LED = 7;
const int ALCANCE = 20; // cm

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  Serial.println("Teste: o LED deve piscar uma vez.");
  digitalWrite(LED, HIGH);
  delay(800);
  digitalWrite(LED, LOW);
  Serial.println("Medindo a cada 0,5 s.");
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); // pulso de 10 us dispara
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000); // ate ~5 m
  if (t == 0) {
    digitalWrite(LED, LOW);
    Serial.println("Sem eco. Confira VCC, GND,");
    Serial.println("TRIG (pino 9) e ECHO (pino 10).");
  } else {
    int cm = t / 58; // som: ida e volta, 29 us/cm
    bool perto = cm < ALCANCE;
    digitalWrite(LED, perto);
    Serial.print(cm);
    Serial.println(perto ? " cm  -> ATACA" : " cm");
  }
  delay(500);
}
