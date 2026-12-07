// Cotas do desenho técnico. A mesma função desenha a cota no build (Peca.astro) e no navegador,
// quando o aluno arrasta a cota (como no Fusion).
export type Cota = {
  tipo: 'h' | 'v'; // h: mede ao longo de x; v: ao longo de y
  a: number; b: number; // extremos medidos
  p: number; // posição da linha de cota (y para h, x para v)
  ref: number; // aresta da peça de onde saem as linhas de extensão
  txt: string;
  t?: number; // posição do número ao longo da linha (padrão: no meio)
};

const f = (n: number) => +n.toFixed(2);

export function desenharCota(c: Cota): string {
  const s = c.p < c.ref ? -1 : 1;
  const lo = Math.min(c.a, c.b), hi = Math.max(c.a, c.b);
  const t = c.t ?? (c.a + c.b) / 2;
  // se o número sai de entre as setas, a linha se estende até ele
  const l0 = Math.min(lo, t - 3), l1 = Math.max(hi, t + 3);
  if (c.tipo === 'h') {
    const y = f(c.p);
    return `<path d="M${c.a} ${f(c.ref + s)}V${f(c.p + s * 1.5)}M${c.b} ${f(c.ref + s)}V${f(c.p + s * 1.5)}M${f(t < lo || t > hi ? l0 : lo)} ${y}H${f(t < lo || t > hi ? l1 : hi)}"/>` +
      `<path class="seta" d="M${lo} ${y}l2.2 -.9v1.8zM${hi} ${y}l-2.2 -.9v1.8z"/>` +
      `<path class="alvo" d="M${f(Math.min(l0, lo))} ${y}H${f(Math.max(l1, hi))}"/>` +
      `<text x="${f(t)}" y="${f(c.p - 1.2)}" text-anchor="middle">${c.txt}</text>`;
  }
  const x = f(c.p);
  return `<path d="M${f(c.ref + s)} ${c.a}H${f(c.p + s * 1.5)}M${f(c.ref + s)} ${c.b}H${f(c.p + s * 1.5)}M${x} ${f(t < lo || t > hi ? l0 : lo)}V${f(t < lo || t > hi ? l1 : hi)}"/>` +
    `<path class="seta" d="M${x} ${lo}l-.9 2.2h1.8zM${x} ${hi}l-.9 -2.2h1.8z"/>` +
    `<path class="alvo" d="M${x} ${f(Math.min(l0, lo))}V${f(Math.max(l1, hi))}"/>` +
    `<text x="${f(c.p + s * 1.4)}" y="${f(t + 1.2)}" text-anchor="${s < 0 ? 'end' : 'start'}">${c.txt}</text>`;
}

export const cotaSvg = (c: Cota) => `<g class="cota" data-c='${JSON.stringify(c)}'>${desenharCota(c)}</g>`;

// Linha de chamada de uma nota: sai do começo do texto (x, y) e termina com seta na borda do furo (centro ax, ay; raio r).
export function desenharChamada(x: number, y: number, ax: number, ay: number, r: number): string {
  const sx = x - 1.2, sy = y - 1.1;
  const d = Math.hypot(sx - ax, sy - ay) || 1;
  const ux = (sx - ax) / d, uy = (sy - ay) / d;
  const ex = ax + ux * r, ey = ay + uy * r;
  const px = -uy, py = ux; // perpendicular, para a base da seta
  const bx = ex + ux * 2.2, by = ey + uy * 2.2;
  return `<path d="M${f(sx)} ${f(sy)}L${f(ex)} ${f(ey)}"/>` +
    `<path class="seta" d="M${f(ex)} ${f(ey)}L${f(bx + px * .9)} ${f(by + py * .9)}L${f(bx - px * .9)} ${f(by - py * .9)}Z"/>`;
}
