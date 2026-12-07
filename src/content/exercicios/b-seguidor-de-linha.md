---
letra: B
titulo: Seguidor de linha
dificuldade: Iniciante
conceitos: ["condicionais", "ordem dos testes"]
modalidade: Seguidor de linha · Resgate (OBR)
resumo: Três sensores olham o chão. A partir das leituras, decida se o robô vai para a esquerda, para a direita ou em frente.
wokwi: "482728133286694913"
---

## Contexto

Um seguidor de linha tem sensores de refletância virados para o chão. Cada um lê `1` quando está sobre a **linha preta** e `0` quando está sobre o **chão branco**. Com três sensores (esquerda, centro, direita), o robô descobre para onde a linha está indo.

## Tarefa

Para cada leitura `E C D`, imprima a decisão do robô, testando as regras **nesta ordem** (vale a primeira que servir):

1. os três sensores veem preto (`1 1 1`): `CRUZAMENTO`;
2. nenhum sensor vê preto (`0 0 0`): `PERDIDO`;
3. a esquerda vê preto e a direita não: `ESQ`;
4. a direita vê preto e a esquerda não: `DIR`;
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

Leia os sensores com `digitalRead()` (ou `analogRead()` comparado com um limite) e troque cada palavra por um comando de motor. Na OBR, o `CRUZAMENTO` é justamente onde aparecem as marcações verdes que dizem para qual lado virar.
