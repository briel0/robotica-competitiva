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

// Três trilhas: programação (entrada e saída pela Serial), eletrônica (montar o circuito no Wokwi)
// e mecânica (modelar a peça num CAD a partir do desenho cotado e conferir pelo volume).
const exercicios = defineCollection({
  loader: glob({ pattern: '**/*.md', base: './src/content/exercicios' }),
  schema: z.object({
    ordem: z.number(), // só ordena os exercícios; não aparece no site
    titulo: z.string(),
    dificuldade: z.enum(['Iniciante', 'Intermediário']),
    conceitos: z.array(z.string()),
    modalidade: z.string(),
    resumo: z.string(),
    maratona: z.object({ // exercícios básicos: C++ puro, editor e juiz na página (src/components/Juiz.astro)
      modelo: z.string(),
      exemplo: z.string(),
      testes: z.array(z.object({ entrada: z.string(), saida: z.string() })),
    }).optional(),
    robo: z.boolean().default(true), // programação: tem modo robô (botões e LEDs) além do modo teste
    tipo: z.enum(["programacao", "eletronica", "mecanica"]).default("programacao"),
    wokwi: z.string().regex(/^[0-9]+$/).optional(), // id do projeto salvo no Wokwi (código em wokwi/<slug>/)
    peca: z.enum(["lamina", "suporte", "cubo"]).optional(), // desenho em src/components/Peca.astro
    volume: z.number().optional(), // mm³, resposta esperada (tolerância de 0,1%: o CAD dá o volume exato)
  }),
});

export const collections = { competicoes, exercicios };
