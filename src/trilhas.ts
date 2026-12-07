import type { CollectionEntry } from 'astro:content';

type Tipo = CollectionEntry<'exercicios'>['data']['tipo'];

// As três trilhas do Pratique, na ordem em que aparecem.
export const TRILHAS: Record<Tipo, { nome: string; ferramenta: string; desc: string }> = {
  programacao: { nome: 'Programação', ferramenta: 'Wokwi', desc: 'Escreva uma função do código do robô e teste com entrada e saída pelo monitor serial.' },
  eletronica: { nome: 'Eletrônica', ferramenta: 'Wokwi', desc: 'O código está pronto: ligue os fios do circuito e veja o robô responder.' },
  mecanica: { nome: 'Mecânica', ferramenta: 'CAD', desc: 'Modele uma peça de robô a partir do desenho cotado e confira pelo volume.' },
};

export const ordenar = (xs: CollectionEntry<'exercicios'>[]) => [...xs].sort((a, b) => a.data.letra.localeCompare(b.data.letra));
