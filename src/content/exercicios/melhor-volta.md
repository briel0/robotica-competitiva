---
ordem: 3
titulo: "Melhor volta do treino"
tipo: "programacao"
robo: false
dificuldade: "Iniciante"
conceitos: ["laços (for)","contador","menor valor"]
modalidade: "Seguidor de linha"
resumo: "Com um laço for, leia os tempos de um treino, conte as voltas válidas e ache a mais rápida."
maratona: {"modelo":"#include <iostream>\nusing namespace std;\n\nint main() {\n    int n;\n    cin >> n;\n    // TODO: leia os n tempos com um laço for.\n    // Conte as voltas válidas (tempo > 0) e guarde o menor tempo válido.\n\n    cout << \"VALIDAS \" << 0 << endl;\n    cout << \"MELHOR \" << \"-\" << endl;\n    return 0;\n}\n","exemplo":"5\n15320\n0\n14890\n15010\n0\n","testes":[{"entrada":"5\n15320\n0\n14890\n15010\n0\n","saida":"VALIDAS 3\nMELHOR 14890\n"},{"entrada":"2\n0\n0\n","saida":"VALIDAS 0\nMELHOR -\n"},{"entrada":"1\n500\n","saida":"VALIDAS 1\nMELHOR 500\n"},{"entrada":"3\n0\n700\n300\n","saida":"VALIDAS 2\nMELHOR 300\n"},{"entrada":"4\n900\n800\n0\n800\n","saida":"VALIDAS 3\nMELHOR 800\n"},{"entrada":"6\n600000\n599999\n0\n1\n2\n0\n","saida":"VALIDAS 4\nMELHOR 1\n"}]}
---

## Contexto

Num treino de seguidor de linha, a equipe anota o tempo de cada volta, em milissegundos. Quando o robô sai da linha e não completa a volta, a equipe anota `0`. Para saber se uma mudança no código ajudou, a equipe quer duas coisas: **quantas voltas foram válidas** e **qual foi a mais rápida**.

## Tarefa

Leia os tempos com um laço `for`. Conte quantos são **maiores que zero** e encontre o **menor tempo maior que zero**.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 100). As `N` linhas seguintes têm os tempos, em ms (0 ≤ t ≤ 600 000).

## Saída

Duas linhas: `VALIDAS k` e `MELHOR x`. Se não houver volta válida, a segunda linha é `MELHOR -`.

## Exemplos

| Entrada | Saída |
|---|---|
| <pre>5<br>15320<br>0<br>14890<br>15010<br>0</pre> | <pre>VALIDAS 3<br>MELHOR 14890</pre> |
| <pre>2<br>0<br>0</pre> | <pre>VALIDAS 0<br>MELHOR -</pre> |

## Dica

Para achar o menor, comece com "nenhum ainda" (por exemplo, `-1`) e troque sempre que achar um tempo válido menor. Não comece o menor em `0`: nenhum tempo é menor que zero, e a resposta sairia sempre 0.
