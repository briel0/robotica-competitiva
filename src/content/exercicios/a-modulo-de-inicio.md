---
letra: A
titulo: Módulo de início
dificuldade: Iniciante
conceitos: ["estados", "eventos"]
modalidade: Sumô
resumo: No Mini e no Mega Sumô autônomos, quem dá a largada é o controle remoto do juiz. Programe o receptor que obedece às 3 teclas.
wokwi: "482728095055603713"
---

## Contexto

Pelo [regulamento de Sumô da RoboCore](https://events.robocore.net) (v3.1), os robôs **autônomos** do Mini Sumô e do Mega Sumô não ligam sozinhos: eles começam e param pelo **controle remoto do juiz**, um controle infravermelho (padrão Sony, 38–40 kHz). O controle tem 3 teclas:

| Tecla | Significado |
|---|---|
| `1` | **Pronto** |
| `2` | **Start**: começa a luta |
| `3` | **Stop**: para o robô |

O regulamento diz ainda que o **Stop é permanente**: depois dele, o robô só volta a funcionar se o operador **desligar e religar** a eletrônica.

## Tarefa

O receptor do robô começa no estado `AGUARDANDO`. Ele recebe uma sequência de eventos e, depois de cada um, imprime o estado em que ficou:

- tecla `1`: se está `AGUARDANDO`, passa para `PRONTO`;
- tecla `2`: se está `PRONTO`, passa para `LUTA`;
- tecla `3`: de **qualquer** estado, passa para `PARADO`;
- evento `0` (desligar e religar): de qualquer estado, volta para `AGUARDANDO`.

Qualquer outro caso não muda nada. Por exemplo, a tecla `2` não faz efeito em quem ainda está `AGUARDANDO`, e nenhuma tecla tira o robô de `PARADO`.

## Entrada

A primeira linha tem `N` (1 ≤ N ≤ 1000). Cada uma das `N` linhas seguintes tem um evento: `0`, `1`, `2` ou `3`.

## Saída

`N` linhas, cada uma com o estado depois do evento: `AGUARDANDO`, `PRONTO`, `LUTA` ou `PARADO`.

## Exemplo

| Entrada | Saída |
|---|---|
| <pre>9<br>2<br>1<br>2<br>1<br>3<br>2<br>0<br>1<br>2</pre> | <pre>AGUARDANDO<br>PRONTO<br>LUTA<br>LUTA<br>PARADO<br>PARADO<br>AGUARDANDO<br>PRONTO<br>LUTA</pre> |

O primeiro `2` é ignorado porque o robô ainda não estava pronto. Depois do `3`, nem o `2` faz efeito: só o `0` (religar) destrava.

## No robô de verdade

O sinal chega por um receptor infravermelho, e a maioria das equipes usa um **módulo de início** pronto, que já entrega um sinal digital de "pode lutar". O que importa é a lógica: o robô **não pode se mexer antes do Start** e **tem que parar no Stop**, senão a equipe é punida. No **Sumô LEGO** é diferente: o próprio operador liga o robô quando o juiz manda, e ele precisa esperar 5 segundos antes de se mexer.
