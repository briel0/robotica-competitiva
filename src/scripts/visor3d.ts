// Visor 3D das peças de mecânica (gabarito). As peças são geradas aqui com as mesmas cotas do
// desenho técnico (src/components/Peca.astro), em mm, com Z para cima como num CAD.
import * as THREE from 'three';
import { OrbitControls } from 'three/examples/jsm/controls/OrbitControls.js';

type Peca = 'lamina' | 'suporte' | 'cubo';

const circulo = (cx: number, cy: number, r: number) => { const p = new THREE.Path(); p.absarc(cx, cy, r, 0, Math.PI * 2, false); return p; };
const retangulo = (x0: number, y0: number, x1: number, y1: number) => {
  const s = new THREE.Shape(); s.moveTo(x0, y0); s.lineTo(x1, y0); s.lineTo(x1, y1); s.lineTo(x0, y1); s.closePath(); return s;
};
// furo em D: círculo de Ø3 com o lado plano a 1 mm do centro (em +x)
const furoD = () => {
  const r = 1.5, a = Math.acos(1 / r), p = new THREE.Path();
  p.moveTo(r * Math.cos(a), r * Math.sin(a)); p.absarc(0, 0, r, a, Math.PI * 2 - a, false); p.closePath(); return p;
};
const extrudar = (s: THREE.Shape, h: number, curva = 12) => new THREE.ExtrudeGeometry(s, { depth: h, bevelEnabled: false, curveSegments: curva });
// troca de eixos: (u, v, w) do esboço -> (x, y, z) da peça
const eixos = (g: THREE.BufferGeometry, m: number[]) => g.applyMatrix4(new THREE.Matrix4().set(...(m as [number, number, number, number, number, number, number, number, number, number, number, number, number, number, number, number])));

function geometrias(peca: Peca): THREE.BufferGeometry[] {
  if (peca === 'lamina') {
    const topo = retangulo(0, 6, 96, 30); topo.holes.push(circulo(18, 20, 1.6), circulo(78, 20, 1.6));
    const cunha = new THREE.Shape(); cunha.moveTo(0, 0); cunha.lineTo(6, 0); cunha.lineTo(6, 3); cunha.closePath(); // perfil (y, z)
    const g = eixos(extrudar(cunha, 96), [0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1]); // (u,v,w) -> (w,u,v)
    return [extrudar(topo, 3), g];
  }
  if (peca === 'suporte') {
    const base = retangulo(0, 0, 60, 12); base.holes.push(circulo(15, 4.5, 1.5), circulo(30, 4.5, 1.5), circulo(45, 4.5, 1.5));
    const parede = retangulo(0, 3, 60, 15); parede.holes.push(circulo(5, 9, 1.6), circulo(55, 9, 1.6)); // esboço em (x, z)
    const g = eixos(extrudar(parede, 3), [1, 0, 0, 0, 0, 0, -1, 12, 0, 1, 0, 0, 0, 0, 0, 1]); // (u,v,w) -> (u, 12 - w, v)
    return [extrudar(base, 3), g];
  }
  const flange = new THREE.Shape(); flange.absarc(0, 0, 12, 0, Math.PI * 2, false);
  for (const [a, b] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) flange.holes.push(circulo(a * 8.5, b * 8.5, 1.1));
  flange.holes.push(furoD());
  const corpo = new THREE.Shape(); corpo.absarc(0, 0, 5, 0, Math.PI * 2, false); corpo.holes.push(furoD());
  return [extrudar(flange, 3, 48), extrudar(corpo, 9, 48).translate(0, 0, 3)];
}

export function montarVisor(el: HTMLElement, peca: Peca) {
  const calmo = matchMedia('(prefers-reduced-motion: reduce)').matches;
  const renderer = new THREE.WebGLRenderer({ antialias: true, alpha: true });
  renderer.setPixelRatio(Math.min(devicePixelRatio, 2));
  const cena = new THREE.Scene();
  const grupo = new THREE.Group();
  grupo.rotation.x = -Math.PI / 2; // Z do CAD vira Y (para cima) no three.js
  const mat = new THREE.MeshStandardMaterial({ color: 0x8ec49f, roughness: 0.55, metalness: 0.15, polygonOffset: true, polygonOffsetFactor: 1, polygonOffsetUnits: 1 });
  const linha = new THREE.LineBasicMaterial({ color: 0x062406 });
  for (const g of geometrias(peca)) {
    grupo.add(new THREE.Mesh(g, mat));
    grupo.add(new THREE.LineSegments(new THREE.EdgesGeometry(g, 25), linha));
  }
  // centraliza a peça na origem
  const caixa = new THREE.Box3().setFromObject(grupo);
  const centro = caixa.getCenter(new THREE.Vector3());
  grupo.position.sub(centro);
  const raio = caixa.getBoundingSphere(new THREE.Sphere()).radius;
  cena.add(grupo);
  cena.add(new THREE.HemisphereLight(0xffffff, 0x062406, 1.4));
  const sol = new THREE.DirectionalLight(0xffffff, 2.2); sol.position.set(1, 2, 1.5); cena.add(sol);
  const grade = new THREE.GridHelper(raio * 4, 20, 0x1a5933, 0x0b2f0d); grade.position.y = caixa.min.y - centro.y - 0.01; cena.add(grade);

  const cam = new THREE.PerspectiveCamera(35, 1, raio / 50, raio * 40);
  cam.position.set(raio * 1.9, raio * 1.6, raio * 2.4);
  const ctl = new OrbitControls(cam, renderer.domElement);
  ctl.enableDamping = true; ctl.autoRotate = !calmo; ctl.autoRotateSpeed = 1.5;
  ctl.minDistance = raio * 1.2; ctl.maxDistance = raio * 8;
  ctl.addEventListener('start', () => { ctl.autoRotate = false; });

  el.replaceChildren(renderer.domElement);
  const ajustar = () => {
    const w = el.clientWidth, h = el.clientHeight;
    renderer.setSize(w, h, false); cam.aspect = w / h; cam.updateProjectionMatrix();
  };
  new ResizeObserver(ajustar).observe(el);
  ajustar();
  const quadro = () => { ctl.update(); renderer.render(cena, cam); };
  // só anima quando o visor está na tela
  new IntersectionObserver(([e]) => renderer.setAnimationLoop(e.isIntersecting ? quadro : null)).observe(el);
}
