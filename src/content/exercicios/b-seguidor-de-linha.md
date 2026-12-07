---
letra: B
titulo: Seguidor de linha
dificuldade: Iniciante
conceitos: ["condicionais", "ordem dos testes"]
modalidade: Seguidor de linha
resumo: Três sensores olham o chão. A partir das leituras, decida se o robô vai para a esquerda, para a direita ou em frente.
wokwi: "482728133286694913"
---

## Contexto

No [Seguidor de Linha da RoboCore](https://events.robocore.net), a pista é uma **manta preta** e o percurso é uma **linha branca de 19 mm**. O robô tem sensores de refletância virados para o chão: cada um lê `1` quando está sobre a **linha branca** e `0` quando está sobre a **pista preta**. Com três sensores (esquerda, centro, direita), ele descobre para onde a linha está indo.

O regulamento também diz que a linha **pode cruzar sobre si mesma**, sempre a 90°, com trechos retos de 250 mm antes e depois do cruzamento. No cruzamento, o certo é seguir reto.

## Tarefa

Para cada leitura `E C D`, imprima a decisão do robô, testando as regras **nesta ordem** (vale a primeira que servir):

1. os três sensores veem a linha (`1 1 1`): `CRUZAMENTO` (o robô segue reto);
2. nenhum sensor vê a linha (`0 0 0`): `PERDIDO`;
3. a esquerda vê a linha e a direita não: `ESQ`;
4. a direita vê a linha e a esquerda não: `DIR`;
5. qualquer outro caso: `FRENTE`.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 1000). Cada uma das `N` linhas seguintes tem três inteiros `E C D`, cada um `0` ou `1`.

## Saída

Para cada leitura, uma linha com `CRUZAMENTO`, `PERDIDO`, `ESQ`, `DIR` ou `FRENTE`.

## Exemplo

| Entrada | Saída |
|---|---|
| <pre>6<br>0 1 0<br>1 1 0<br>0 0 1<br>0 0 0<br>1 1 1<br>1 0 1</pre> | <pre>FRENTE<br>ESQ<br>DIR<br>PERDIDO<br>CRUZAMENTO<br>FRENTE</pre> |

## No robô de verdade

Leia os sensores com `analogRead()`, compare com um limite e troque cada palavra por um comando de motor. Cuidado com o `PERDIDO`: pelo regulamento, se o robô sair **completamente** de cima da linha, a volta é invalidada. Por isso, robôs de competição lembram para que lado a linha sumiu e voltam para ela.

Na RoboCore, ganha a **volta válida mais rápida**: o robô sai da marcação de partida, completa o percurso e precisa **parar sozinho** na área de chegada, ficando parado por pelo menos 2 segundos.
