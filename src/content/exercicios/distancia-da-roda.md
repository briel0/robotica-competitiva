---
ordem: 1
titulo: Quanto o robô anda
tipo: programacao
robo: false
wokwi: "482733367368775681"
dificuldade: Iniciante
conceitos: ["variáveis", "float", "contas"]
modalidade: Todas
resumo: "Primeiro passo: guarde números em variáveis e calcule quantos centímetros o robô anda com as voltas da roda."
---

## Contexto

Todo robô precisa saber **quanto andou**. Cada volta completa da roda faz o robô andar o comprimento da borda dela, o **perímetro**. Para uma roda de diâmetro `D`, o perímetro é `π × D`. Então, depois de `V` voltas, o robô andou `π × D × V`.

O encoder é um sensor que conta as voltas do motor. Com essa conta, o programa do robô sabe, por exemplo, que já atravessou metade do dohyō.

## Tarefa

Escreva a função `distancia(diametro, voltas)`. Ela recebe o diâmetro da roda em **milímetros** e o número de voltas, que pode ser quebrado, como 2,5. A função devolve a distância percorrida em **centímetros**. Lembre que 1 cm = 10 mm. No Arduino, a constante `PI` já existe.

Dica: crie variáveis com nomes claros, como `perimetro` e `totalMm`, em vez de fazer tudo numa linha só.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 100). Cada uma das `N` linhas seguintes tem dois números: o diâmetro `D` em mm (10 ≤ D ≤ 100) e as voltas `V` (0 ≤ V ≤ 1000).

## Saída

`N` linhas, cada uma com a distância em centímetros, com **uma casa decimal**. O código pronto já imprime assim. O Arduino usa **ponto** como separador decimal.

## Exemplo

| Entrada | Saída |
|---|---|
| <pre>3<br>32 10<br>40 2.5<br>65 1</pre> | <pre>100.5<br>31.4<br>20.4</pre> |

Na primeira linha: o perímetro é π × 32 ≈ 100,53 mm. Em 10 voltas, dá 1005,3 mm, ou seja, 100,5 cm.

## No robô de verdade

O mesmo motor com uma roda maior anda mais rápido, mas tem menos força para empurrar. É uma das escolhas mais importantes num robô de sumô.
