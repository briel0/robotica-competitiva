# robotica-competitiva

Site do projeto de extensão **Robótica Competitiva**, da disciplina Projeto Dirigido (UFABC, 2026.3), de Gabriel Abreu Silva e Isabela Miller.
O relatório (proposta E2) promete um site informativo sobre competições de robótica no Brasil, publicado no GitHub Pages, com questionário de avaliação.
Site: https://briel0.github.io/robotica-competitiva/

> Rodar: `npm install` e `npm run dev` (abre em http://localhost:4321/robotica-competitiva/). `npm run build` gera `dist/`.
> Deploy: todo push na `main` publica pelo Action `.github/workflows/deploy.yml`.

## Layout

```
src/content/competicoes/*.md   uma ficha por competição (OBR, RCX, RoboCup, FIRST); schema em src/content.config.ts
src/content/exercicios/*.md    problemas estilo maratona (A–D), entrada e saída pela Serial
src/pages/                     index (página principal com âncoras), competicoes/[slug], pratique/, pratique/[slug]
src/components/                Arena (SVG animado do topo), Modalidade (ilustrações)
src/styles/global.css          paleta e tipografia (tudo em variáveis no :root)
src/config.ts                  FORM_URL do Google Forms
scripts/criar-formulario.gs    Apps Script que cria o questionário
```

## Decisões

Ao implementar algo que dependa de uma decisão, relembre qual caminho foi escolhido e as alternativas. Se outro parecer melhor, proponha antes.

| # | Decisão | Escolha | Alternativas descartadas |
|---|---|---|---|
| 1 | Escopo | Seguir o relatório (site informativo, todas as seções da Tabela 2) e somar a seção **Pratique** com exercícios de Arduino | Virar plataforma de exercícios (foge do relatório que o professor avalia); só o relatório, sem exercícios |
| 2 | Stack | **Astro** estático com content collections, CSS próprio, sem framework de UI, no GitHub Pages | HTML puro (sem geração das páginas por ficha/exercício); Next.js como o site da GRUB (export estático no Pages não traz vantagem sem backend) |
| 3 | Visual | Estrutura inspirada no grubufabc.com (rótulos em mono `{ ... }`, cards com caminho, lista de problemas em tabela) com a **paleta oficial da TamanduTech** (12 cores, em `sumo-sdk/brand/paleta.jpeg`). Fontes: Bricolage Grotesque, Figtree, JetBrains Mono | Paleta da GRUB |
| 4 | Contraste | Texto em `#C7D9CD`/`#FFFFFF`/`#8EC49F` sobre `#062406` (AA). O verde `#009541` só em preenchimento e borda, nunca em texto pequeno | Botão verde vivo com texto branco (≈3,9:1, abaixo do AA) |
| 5 | Marca | Só as **cores** da TamanduTech, sem o logo; a equipe é citada no rodapé. O site é do projeto de extensão, não da equipe | Usar o logo (pareceria site oficial da equipe) |
| 6 | Imagens | Ilustrações em SVG próprias (sem risco de direitos/autorização). Fotos ficam no backlog | Fotos de banco de imagens |
| 7 | Estrutura | Página principal com âncoras + páginas geradas por ficha e por exercício | 7 páginas separadas como na Tabela 2 (mais navegação, mesmo conteúdo) |
| 8 | Exercícios | Formato maratona: entrada e saída em texto pela Serial, exemplos com resposta. Isso permite um juiz automático no futuro. Simulador: **Wokwi embutido por iframe** em cada problema, com um projeto salvo por exercício (ids no frontmatter `wokwi`; fonte em `wokwi/<slug>/`). O código inicial tem dois modos com a mesma função do aluno: maratona (Serial) e robô (chaves/potenciômetros → LEDs) | Tinkercad (sem API para embutir/rodar); juiz automático agora (exige backend) |
| 9 | Questionário | Google Forms criado por Apps Script (`scripts/criar-formulario.gs`), embutido por iframe na seção Avaliação, com link de reserva | Formulário próprio (exige backend) |
| 10 | Dados voláteis | Datas e valores de inscrição não vão como fato: cada ficha manda conferir o site oficial e diz quando foi levantada (dez/2026) | Copiar valores do ano |
| 11 | Fonte das regras | Tudo o que o site diz sobre sumô, seguidor de linha e as outras categorias da RoboCore (inclusive os exercícios) segue os **regulamentos oficiais da RoboCore** usados na RCX 2026, em events.robocore.net: Sumô v3.1 (11/08/2025), Seguidor de Linha (03/09/2024), Perseguidor de Linha (12/12/2023) e Trekking. Ex.: a largada do Mini e do Mega Sumô autônomos é pelo controle IR do juiz (1 Pronto, 2 Start, 3 Stop permanente); a pausa de 5 s só existe no Sumô LEGO; a pista do seguidor é preta com linha branca de 19 mm | Regras genéricas de sumô (a pausa de 5 s foi um erro corrigido em 07/12/2026) |
| 12 | Código no Wokwi | Os sketches têm **no máximo 60 colunas** e o simulador ocupa a largura da tela, para o código caber sem rolagem horizontal no PC | Quebra de linha automática (o Wokwi não deixa configurar no embed) |
| 13 | Trilhas do Pratique | Três trilhas: **programação** (A–D, função TODO + modo teste pela Serial), **eletrônica** (E–F, código pronto e peças soltas no Wokwi; o aluno liga os fios) e **mecânica** (G–I, desenho cotado, modelar em qualquer CAD) | Só Arduino; contas de física com resposta numérica |
| 14 | Conferência da mecânica | O aluno digita o **volume** que o CAD mostra; tolerância de 0,1% (o CAD é exato; um furo a menos na lâmina muda 0,3%). Volumes calculados à mão e conferidos em node | Comparar a olho; tolerância de 1% (deixava passar peça sem furos) |
| 15 | Gabarito 3D | Peças geradas em three.js (`src/scripts/visor3d.ts`) com as mesmas cotas de `Peca.astro`, **sempre visível logo abaixo do desenho técnico** (o Gabriel achou charmoso demais para esconder) e carregado só quando chega perto da tela; sem WebGL fica a isométrica em SVG. Só o volume esperado fica escondido ("Ver resposta") | Arquivos STL/GLB (mais um formato para manter) |
| 16 | Desenho técnico interativo | Como no Fusion: cotas e notas arrastáveis (`src/scripts/cotas.ts` desenha a cota no build e no navegador), zoom pela roda (só depois de clicar no desenho, para não sequestrar a rolagem) e pelos botões, arrastar o fundo, camadas (cotas, linhas de centro, ocultas) e Restaurar. As medidas não são editáveis: a resposta do exercício depende delas | Desenho estático; cotas editáveis (paramétrico) |
| 17 | Sem letras nos exercícios | O site mostra só o título. A letra continua no frontmatter, só para ordenar | Numerar A, B, C… como maratona |
| 18 | Básicos de programação | 3 exercícios (variáveis, condicionais, laços) em **C++ puro, estilo maratona**, sem Arduino: editor na página, Rodar e Enviar com juiz (`src/components/Juiz.astro`). Compila no **Judge0 CE** (ce.judge0.com, g++ 14, sem chave, CORS liberado) e, se falhar, no **Wandbox**. Casos de teste no frontmatter (`maratona.testes`), saídas geradas com as soluções de referência. Comparação ignora espaços no fim de linha | Arduino no Wokwi (complicava o começo); C++ no navegador via interpretador (cobre pouco); Piston (fechou a API pública em 02/2026) |

## Backlog

- [x] Questionário criado em 07/12/2026 (conta pessoal do Gabriel, projeto "Projeto sem título" no Apps Script) e embutido
- [ ] Revisão de linguagem pela Isabela (público jovem), como diz o relatório
- [ ] Fotos de robôs da TamanduTech (com autorização) no topo e nas modalidades
- [ ] Se o Judge0 CE ou o Wandbox mudarem de regra, o juiz dos básicos para: ver `Juiz.astro`
- [ ] Projetos órfãos no Wokwi do Gabriel (dos básicos, antes de virarem C++): "Quanto o robô anda" e "Atacar, mirar ou procurar"; podem ser apagados
- [ ] Ao mudar as cotas de uma peça, mudar em 3 lugares: `Peca.astro` (desenho), `visor3d.ts` (3D) e `volume` no .md
- [ ] Exercício de eletrônica com motor e ponte H (o Wokwi não simula motor DC)
- [ ] Ao mudar `wokwi/<slug>/`, atualizar também o projeto salvo no Wokwi (conta do Gabriel), senão o embed fica desatualizado
- [ ] Juiz automático também nos exercícios do Wokwi (Wokwi CI ou compilar para x86 e comparar a saída); os básicos já têm
- [ ] Contador de acessos (o relatório cita): GoatCounter ou similar, sem cookies
- [ ] Teste com 5–10 estudantes antes da divulgação (relatório, 3.3)
- [ ] Conferir as faixas de idade da FIRST na temporada atual
