/**
 * Cria o questionário de avaliação do site (relatório, seção 3.4).
 *
 * Como usar (uma vez só):
 *   1. Abra https://script.google.com logado na conta que vai ser dona do formulário.
 *   2. Novo projeto → apague o conteúdo → cole este arquivo inteiro → salve.
 *   3. Escolha a função `criarFormulario` e clique em Executar. Autorize o acesso ao Google Forms.
 *   4. Em "Registro de execução" aparecem dois links. Copie o "Responder" para src/config.ts (FORM_URL).
 */
function criarFormulario() {
  var form = FormApp.create('Robótica Competitiva: avaliação do site');
  form.setDescription(
    'Este questionário faz parte de um projeto de extensão da UFABC (disciplina Projeto Dirigido). ' +
    'Leva cerca de 2 minutos e as respostas são anônimas. Obrigado por ajudar!'
  );
  form.setCollectEmail(false);
  form.setLimitOneResponsePerUser(false);
  form.setProgressBar(false);
  form.setConfirmationMessage('Obrigado! Sua resposta ajuda a melhorar o site.');

  form.addMultipleChoiceItem()
    .setTitle('Você é:')
    .setChoiceValues([
      'Estudante do ensino fundamental',
      'Estudante do ensino médio ou técnico',
      'Estudante universitário',
      'Professor(a)',
      'Outro',
    ])
    .setRequired(true);

  form.addMultipleChoiceItem()
    .setTitle('Você já participou de alguma competição de robótica?')
    .setChoiceValues(['Sim', 'Não'])
    .setRequired(true);

  var escalas = [
    ['Clareza dos textos', 'Os textos foram fáceis de entender?', 'Muito difíceis', 'Muito fáceis'],
    ['Facilidade de navegação', 'Foi fácil encontrar o que você procurava?', 'Muito difícil', 'Muito fácil'],
    ['Utilidade do conteúdo', 'O conteúdo foi útil para você?', 'Nada útil', 'Muito útil'],
    ['Interesse em participar', 'Depois de ler o site, quanto você tem interesse em participar de uma competição de robótica?', 'Nenhum interesse', 'Muito interesse'],
  ];
  escalas.forEach(function (e) {
    form.addScaleItem()
      .setTitle(e[0])
      .setHelpText(e[1])
      .setBounds(1, 5)
      .setLabels(e[2], e[3])
      .setRequired(true);
  });

  form.addCheckboxItem()
    .setTitle('Quais partes do site você visitou?')
    .setChoiceValues(['Competições', 'Modalidades', 'O que se aprende', 'Primeiros passos e glossário', 'Exercícios (Pratique)', 'Para professores'])
    .setRequired(false);

  form.addParagraphTextItem()
    .setTitle('O que mais ajudou?')
    .setRequired(false);

  form.addParagraphTextItem()
    .setTitle('O que ficou confuso ou faltou no site?')
    .setRequired(false);

  form.addParagraphTextItem()
    .setTitle('Outras sugestões')
    .setRequired(false);

  Logger.log('Responder (vai no site): ' + form.getPublishedUrl());
  Logger.log('Editar (só para vocês): ' + form.getEditUrl());
}
