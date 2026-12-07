---
ordem: 2
titulo: "Atacar, mirar ou procurar"
tipo: "programacao"
robo: false
dificuldade: "Iniciante"
conceitos: ["condicionais","if / else","comparação"]
modalidade: "Sumô"
resumo: "Use if e else para decidir o que o robô faz com cada leitura do sensor de distância."
maratona: {"modelo":"#include <iostream>\nusing namespace std;\n\nint main() {\n    int n;\n    cin >> n;\n    for (int i = 0; i < n; i++) {\n        int cm;\n        cin >> cm;\n        // TODO: use if / else if / else para imprimir\n        // NADA, MIRA ou ATACA.\n        cout << \"NADA\" << endl;\n    }\n    return 0;\n}\n","exemplo":"6\n0\n15\n20\n21\n77\n90\n","testes":[{"entrada":"6\n0\n15\n20\n21\n77\n90\n","saida":"NADA\nATACA\nATACA\nMIRA\nMIRA\nNADA\n"},{"entrada":"1\n1\n","saida":"ATACA\n"},{"entrada":"1\n78\n","saida":"NADA\n"},{"entrada":"1\n400\n","saida":"NADA\n"},{"entrada":"4\n50\n19\n0\n76\n","saida":"MIRA\nATACA\nNADA\nMIRA\n"},{"entrada":"9\n0\n1\n15\n20\n21\n50\n77\n78\n400\n","saida":"NADA\nATACA\nATACA\nATACA\nMIRA\nMIRA\nMIRA\nNADA\nNADA\n"}]}
---

## Contexto

O sensor de distância de um Mini Sumô diz quantos centímetros há até o que estiver na frente. Se não vê nada, ele devolve `0`. Pelo regulamento da RoboCore, o dohyō do Mini Sumô tem **77 cm** de diâmetro. Então, qualquer leitura acima disso é algo **fora** do ringue, como uma pessoa da plateia, e não o oponente.

## Tarefa

Para cada leitura, imprima o que o robô deve fazer:

| Leitura | Resposta |
|---|---|
| `0` (não vê nada) ou mais de 77 | `NADA` (continua procurando) |
| de 1 a 20 | `ATACA` |
| de 21 a 77 | `MIRA` (vira para o oponente e avança) |

Cuidado com os limites: 20 é `ATACA` e 77 é `MIRA`. O laço que lê as leituras já vem pronto no código inicial.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 1000). Cada uma das `N` linhas seguintes tem uma leitura `cm` (0 ≤ cm ≤ 400).

## Saída

`N` linhas, cada uma com `NADA`, `MIRA` ou `ATACA`.

## Exemplo

| Entrada | Saída |
|---|---|
| <pre>6<br>0<br>15<br>20<br>21<br>77<br>90</pre> | <pre>NADA<br>ATACA<br>ATACA<br>MIRA<br>MIRA<br>NADA</pre> |

## No robô de verdade

Teste os limites dos `if` com valores exatos, como 20, 21 e 77. Erro de "menor" contra "menor ou igual" é o bug mais comum em robô de competição.
