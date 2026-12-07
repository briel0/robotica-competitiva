import { defineCollection } from 'astro:content';
import { glob } from 'astro/loaders';
import { z } from 'astro/zod';

// Uma ficha por competição (relatório, seção 3.1: público, modalidades, etapas, inscrição, custos, calendário, links).
const competicoes = defineCollection({
  loader: glob({ pattern: '**/*.md', base: './src/content/competicoes' }),
  schema: z.object({
    nome: z.string(),
    sigla: z.string(),
    ordem: z.number(),
    resumo: z.string(),
    publico: z.string(),
    modalidades: z.array(z.string()),
    cor: z.enum(['green', 'red', 'blue', 'grass']).default('green'),
    site: z.string().url(),
  }),
});

// Problemas no estilo maratona: entrada e saída pela Serial, para um juiz automático no futuro.
const exercicios = defineCollection({
  loader: glob({ pattern: '**/*.md', base: './src/content/exercicios' }),
  schema: z.object({
    letra: z.string().length(1),
    titulo: z.string(),
    dificuldade: z.enum(['Iniciante', 'Intermediário']),
    conceitos: z.array(z.string()),
    modalidade: z.string(),
    resumo: z.string(),
    wokwi: z.string().regex(/^[0-9]+$/), // id do projeto salvo no Wokwi (código em wokwi/<slug>/)
  }),
});

export const collections = { competicoes, exercicios };
