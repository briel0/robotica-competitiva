---
letra: A
titulo: Largada
dificuldade: Iniciante
conceitos: ["contagem de tempo", "arredondamento para cima"]
modalidade: Sumô
resumo: Pelo regulamento do sumô, o robô só pode se mexer 5 segundos depois do sinal de largada. Mostre a contagem regressiva.
wokwi: "482728095055603713"
---

## Contexto

No sumô de robôs, o juiz dá o sinal e os robôs **precisam esperar 5 segundos** antes de se mexer. Quem se mexe antes perde o round. Por isso, todo robô de sumô tem um pedaço de código que conta esse tempo e, enquanto espera, pisca um LED mostrando quantos segundos faltam.

## Tarefa

Você recebe vários instantes de tempo `t`, em milissegundos, medidos a partir do sinal de largada. Para cada um, diga o que o robô deve fazer:

- se `t < 5000`, o robô ainda espera: imprima `ESPERA k`, em que `k` é o número de **segundos que faltam, arredondado para cima**;
- se `t ≥ 5000`, imprima `LUTA`.

## Entrada

A primeira linha tem um inteiro `N` (1 ≤ N ≤ 1000), o número de consultas. Cada uma das `N` linhas seguintes tem um inteiro `t` (0 ≤ t ≤ 1 000 000).

## Saída

Para cada consulta, uma linha com `ESPERA k` ou `LUTA`.

## Exemplo

| Entrada | Saída |
|---|---|
| <pre>5<br>0<br>1200<br>4999<br>5000<br>7300</pre> | <pre>ESPERA 5<br>ESPERA 4<br>ESPERA 1<br>LUTA<br>LUTA</pre> |

Em `t = 1200` faltam 3800 ms, ou seja, 3,8 s. Arredondando para cima, `ESPERA 4`.

## No robô de verdade

Troque as consultas por `millis()`: guarde o instante do sinal, calcule `t = millis() - inicio` a cada volta do `loop()` e pisque o LED uma vez por segundo enquanto o resultado for `ESPERA`. Cuidado com a divisão de inteiros: em C++, `3800 / 1000` dá `3`, não `4`.
