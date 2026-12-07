---
ordem: 6
titulo: Borda do dohyō
dificuldade: Intermediário
conceitos: ["máquina de estados", "contadores"]
modalidade: Sumô
resumo: O ringue tem borda branca. Ao vê-la, o robô dá ré, gira e volta a avançar, sem cair do ringue.
wokwi: "482728160459505665"
---

## Contexto

Pelo regulamento de Sumô da RoboCore, o ringue (o *dohyō*) é preto, com uma **linha branca na borda**, a *tawara*: 2,5 cm de largura num dohyō de 77 cm no Mini Sumô, e 5 cm num de 154 cm no Mega Sumô. Se qualquer parte do robô tocar fora do dohyō, o adversário ganha o ponto (*yuko*). Um sensor embaixo do robô avisa quando ele chega na borda. O robô não pode simplesmente parar: ele precisa **dar ré por um tempo, girar e só então voltar a avançar**. Esse "lembrar do que estava fazendo" é uma **máquina de estados**.

## Tarefa

O robô funciona em passos de tempo (*ticks*). Ele começa no estado `AVANCA`. A cada tick ele recebe a leitura `s` do sensor (`1` = viu a tawara branca, `0` = preto) e segue estas regras:

1. Se está em `AVANCA` ou em `GIRA` e `s = 1`, passa para `RE`, com **3 ticks** de duração.
2. Se está em `RE`, a leitura é ignorada (ele já está fugindo da borda).
3. O robô imprime o estado atual.
4. Depois de imprimir, o tick conta: quando os 3 ticks de `RE` acabam, ele passa para `GIRA`, com **2 ticks**; quando os 2 ticks de `GIRA` acabam, volta para `AVANCA`.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 10 000). As `N` linhas seguintes têm a leitura `s` de cada tick, em ordem.

## Saída

`N` linhas, cada uma com o estado do robô naquele tick: `AVANCA`, `RE` ou `GIRA`.

## Exemplos

| Entrada | Saída |
|---|---|
| <pre>10<br>0<br>0<br>1<br>0<br>0<br>0<br>0<br>0<br>0<br>0</pre> | <pre>AVANCA<br>AVANCA<br>RE<br>RE<br>RE<br>GIRA<br>GIRA<br>AVANCA<br>AVANCA<br>AVANCA</pre> |
| <pre>11<br>0<br>1<br>0<br>0<br>0<br>1<br>0<br>0<br>0<br>0<br>0</pre> | <pre>AVANCA<br>RE<br>RE<br>RE<br>GIRA<br>RE<br>RE<br>RE<br>GIRA<br>GIRA<br>AVANCA</pre> |

No segundo exemplo, o robô vê a borda de novo **enquanto gira** (6º tick) e volta para a ré.

## No robô de verdade

Um tick pode ser, por exemplo, 50 ms. Em vez de `delay()`, que deixa o robô "cego" durante a ré, guarde o estado e o contador em variáveis e atualize a cada volta do `loop()`. É assim que o robô continua lendo os sensores enquanto foge da borda.
