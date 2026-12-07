---
letra: E
titulo: Receptor do módulo de início
tipo: eletronica
wokwi: "482730905745614849"
dificuldade: Iniciante
conceitos: ["receptor infravermelho", "LED e resistor", "5V e GND"]
modalidade: Sumô
resumo: "Ligue o receptor infravermelho e os três LEDs de estado. O código já está pronto. Se a montagem estiver certa, o controle do juiz liga o robô."
---

## Contexto

No Mini Sumô e no Mega Sumô autônomos da RoboCore, quem dá a largada é o juiz, com um **controle remoto infravermelho**. No robô vai um **receptor infravermelho**, ligado ao microcontrolador. A tecla 1 deixa o robô **PRONTO**, a 2 dá a largada (**LUTA**) e a 3 manda **PARADO**. É a mesma lógica do exercício de programação [Módulo de início](../a-modulo-de-inicio/). Agora você monta o hardware.

## Tarefa

O código do simulador já está pronto. **Você só liga os fios.** Para criar um fio, clique na ponta de um pino e depois na ponta do outro.

| Peça | Ligação |
|---|---|
| Receptor IR | `GND` → GND do Arduino · `VCC` → 5V · `DAT` → pino 2 |
| LED amarelo (PRONTO) | pino 8 → resistor → perna **dobrada** do LED (anodo) |
| LED verde (LUTA) | pino 9 → resistor → anodo |
| LED vermelho (PARADO) | pino 10 → resistor → anodo |
| Os três LEDs | perna **reta** (catodo) → GND |

O resistor de 220 Ω limita a corrente. Sem ele, num circuito de verdade, o LED ou o pino do Arduino queimam.

## Como saber se acertou

1. Clique em ▶. O programa **pisca os LEDs em ordem**: amarelo, verde e vermelho. Se algum não piscou, confira o fio dele e o lado do LED.
2. Clique no controle remoto do simulador e aperte **1**, depois **2**. O amarelo acende e depois o verde. O monitor serial mostra cada tecla recebida.
3. Aperte **3** (PARADO) e depois **0** (volta a AGUARDANDO). Se o monitor serial não mostra nada quando você aperta as teclas, confira os três fios do receptor.

## No robô de verdade

O controle oficial da RoboCore usa o protocolo **Sony** (38 a 40 kHz). O do simulador usa o protocolo NEC, mas a ligação é a mesma. O receptor precisa ficar **visível por fora do robô**, para o sinal do juiz chegar até ele.
