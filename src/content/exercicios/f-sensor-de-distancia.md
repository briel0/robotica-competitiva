---
letra: F
titulo: Sensor de distância
tipo: eletronica
wokwi: "482731027328049153"
dificuldade: Iniciante
conceitos: ["sensor ultrassônico", "pinos digitais", "LED e resistor"]
modalidade: Sumô
resumo: "Ligue um sensor ultrassônico HC-SR04 e um LED. Quando o oponente chegar a menos de 20 cm, o LED acende."
---

## Contexto

Para achar o oponente no dohyō, muitos robôs de sumô usam um **sensor ultrassônico**. Ele emite um som agudo demais para o ouvido humano e mede quanto tempo o eco leva para voltar. Num Mini Sumô, o dohyō tem 77 cm de diâmetro. Então, se o sensor vê algo a menos de uns 20 cm, provavelmente é o adversário, e é hora de atacar.

## Tarefa

O código do simulador já está pronto. **Você só liga os fios.**

| Peça | Ligação |
|---|---|
| HC-SR04 | `VCC` → 5V · `GND` → GND · `TRIG` → pino 9 · `ECHO` → pino 10 |
| LED vermelho (ATACA) | pino 7 → resistor → perna **dobrada** do LED (anodo) |
| LED | perna **reta** (catodo) → GND |

O `TRIG` é a entrada do sensor: o Arduino manda um pulso curto ali para disparar o som. O `ECHO` é a saída: fica ligado pelo mesmo tempo que o eco levou para voltar.

## Como saber se acertou

1. Clique em ▶. O LED pisca uma vez no começo, para testar a ligação dele.
2. O monitor serial mostra a distância medida a cada meio segundo. Se aparecer **"Sem eco"**, o programa não recebeu resposta do sensor: confira `VCC`, `GND`, `TRIG` e `ECHO`.
3. Clique no sensor durante a simulação e arraste a distância para menos de 20 cm. O LED acende e o monitor mostra `ATACA`.

## No robô de verdade

O som se espalha num cone, então o sensor também vê coisas um pouco para os lados. Por isso muitos robôs usam sensores infravermelhos de distância, que têm o feixe mais estreito. Com vários sensores apontando para lados diferentes, o robô consegue mirar no oponente. É o que você programa no exercício [Mira](../d-mira/).
