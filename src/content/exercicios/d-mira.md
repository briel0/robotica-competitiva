---
letra: D
titulo: Mira
dificuldade: Intermediário
conceitos: ["vetores", "mínimo com desempate"]
modalidade: Sumô
resumo: Cinco sensores de distância apontam em ângulos diferentes. Escolha para onde virar e com que força atacar o adversário.
wokwi: "482728174631016449"
---

## Contexto

Um robô de sumô autônomo procura o adversário com **sensores de distância** espalhados na frente. No Mini Sumô da RoboCore, o dohyō tem 77 cm de diâmetro, então o adversário nunca está a mais de 80 cm. Com 5 sensores, ele sabe se o inimigo está à esquerda, à frente ou à direita, e a que distância.

Os sensores, da esquerda para a direita, apontam para **−60°, −30°, 0°, +30° e +60°**. Cada um mede a distância em centímetros, ou `0` se não vê nada.

## Tarefa

Para cada leitura dos 5 sensores:

1. Se todos leem `0`, imprima `BUSCA`.
2. Senão, escolha o sensor com a **menor distância positiva**. Em caso de empate, vale o sensor **mais perto do centro**; se ainda empatar (mesmo ângulo dos dois lados), vale o da **esquerda**.
3. Imprima, conforme o sensor escolhido:
   - 0°: `FRENTE 255` se a distância for no máximo 20 cm, senão `FRENTE 180`;
   - −30° ou +30°: `GIRA ESQ 120` ou `GIRA DIR 120`;
   - −60° ou +60°: `GIRA ESQ 200` ou `GIRA DIR 200`.

O número é a força do motor, de 0 a 255, como no `analogWrite()` do Arduino.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 1000). Cada uma das `N` linhas seguintes tem 5 inteiros entre 0 e 80, na ordem −60°, −30°, 0°, +30°, +60°.

## Saída

Para cada leitura, uma linha com o comando.

## Exemplo

| Entrada | Saída |
|---|---|
| <pre>8<br>0 0 0 0 0<br>0 0 15 0 0<br>0 0 50 0 0<br>0 40 0 0 0<br>0 0 0 0 25<br>30 0 30 0 0<br>0 35 0 35 0<br>12 0 40 0 0</pre> | <pre>BUSCA<br>FRENTE 255<br>FRENTE 180<br>GIRA ESQ 120<br>GIRA DIR 200<br>FRENTE 180<br>GIRA ESQ 120<br>GIRA ESQ 200</pre> |

## No robô de verdade

O regulamento proíbe robôs que emitam luz para **atrapalhar** os sensores do adversário, mas sensores de distância comuns são permitidos. 
Guarde os ângulos num vetor (`int angulo[5] = {-60, -30, 0, 30, 60};`) e percorra as leituras com um `for`. Assim, se o robô ganhar mais sensores, só o vetor muda. Junte com o exercício [C](../c-borda-do-dohyo/): a borda sempre tem prioridade sobre o ataque.
