---
ordem: 1
titulo: "Quanto o robô anda"
tipo: "programacao"
robo: false
dificuldade: "Iniciante"
conceitos: ["variáveis","double","contas"]
modalidade: "Todas"
resumo: "Leia números, guarde em variáveis e calcule quantos centímetros o robô anda com as voltas da roda."
maratona: {"modelo":"#include <iostream>\n#include <cstdio>\nusing namespace std;\n\nint main() {\n    double diametro, voltas;\n    cin >> diametro >> voltas;\n\n    // TODO: calcule a distância em cm e guarde\n    // numa variável. Dica: o perímetro é 3.14159 * diametro.\n    double cm = 0;\n\n    printf(\"%.1f\\n\", cm); // imprime com 1 casa decimal\n    return 0;\n}\n","exemplo":"32 10\n","testes":[{"entrada":"32 10\n","saida":"100.5\n"},{"entrada":"40 2.5\n","saida":"31.4\n"},{"entrada":"65 1\n","saida":"20.4\n"},{"entrada":"50 0\n","saida":"0.0\n"},{"entrada":"100 1000\n","saida":"31415.9\n"},{"entrada":"10 3\n","saida":"9.4\n"},{"entrada":"66 7.5\n","saida":"155.5\n"},{"entrada":"80 12.5\n","saida":"314.2\n"}]}
---

## Contexto

Em várias modalidades, saber **quanto o robô andou** ajuda: no resgate da OBR, para avançar uma distância certa; no micromouse, para contar as casas do labirinto. Cada volta completa da roda faz o robô andar o comprimento da borda dela, o **perímetro**. Para uma roda de diâmetro `D`, o perímetro é `π × D`. Então, depois de `V` voltas, o robô andou `π × D × V`.

Esses robôs contam as voltas do motor com um sensor, o *encoder*, e fazem exatamente essa conta.

## Tarefa

Escreva um programa que lê o diâmetro da roda em **milímetros** e o número de voltas, que pode ser quebrado, como 2,5. O programa imprime a distância percorrida em **centímetros**. Lembre que 1 cm = 10 mm. Use π = 3,14159.

Dica: crie variáveis com nomes claros, como `perimetro` e `totalMm`, em vez de fazer a conta toda numa linha só.

## Entrada

Uma linha com dois números: o diâmetro `D` (10 ≤ D ≤ 100) e as voltas `V` (0 ≤ V ≤ 1000).

## Saída

A distância em centímetros, com **uma casa decimal**. O código inicial já imprime assim. O C++ usa **ponto** como separador decimal.

## Exemplos

| Entrada | Saída |
|---|---|
| <pre>32 10</pre> | <pre>100.5</pre> |
| <pre>40 2.5</pre> | <pre>31.4</pre> |

No primeiro exemplo, o perímetro é π × 32 ≈ 100,53 mm. Em 10 voltas, dá 1005,3 mm, ou seja, 100,5 cm.

## No robô de verdade

O mesmo motor com uma roda maior anda mais rápido, mas tem menos força para empurrar. É uma das escolhas mais importantes num robô de sumô.
