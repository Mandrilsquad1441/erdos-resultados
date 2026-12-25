# Erdős #159: primeras cotas inferiores explícitas de $R(C_4,K_m)$ para $19\le m\le 30$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos159 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, constructivo y computacional. Doce cotas inferiores nuevas, cada una con un grafo testigo explícito, certificado por tres programas escritos por separado. **No** toca la pregunta asintótica ($R(C_4,K_n)\ll n^{2-c}$), que sigue abierta.

## 1. Enunciado y notación

#159 pregunta si existe $c>0$ con $R(C_4,K_n)\ll n^{2-c}$. $R(C_4,K_m)$ es el menor $N$ tal que todo grafo de $N$ vértices contiene un $C_4$ (no necesariamente inducido) o $m$ vértices independientes. Un **$(C_4,K_m;N)$-grafo** tiene $N$ vértices, no contiene $C_4$ y cumple $\alpha\le m-1$; si existe, $R(C_4,K_m)\ge N+1$ (lema 1).

$ER_q$ es el grafo de polaridad de Erdős–Rényi: sus vértices son los $q^2+q+1$ puntos de $PG(2,q)$, y $x\sim y$ si $x\ne y$ y $x_0y_0+x_1y_1+x_2y_2=0$. Numero los puntos así: $(1,x,y)\mapsto xq+y$, $(0,1,y)\mapsto q^2+y$, $(0,0,1)\mapsto q^2+q$. $GF(11)=\mathbb Z/11$; $GF(9)=GF(3)[t]/(t^2+1)$, y el entero $a+3b$ representa $a+bt$. Los puntos absolutos ($x\cdot x=0$) de $ER_9$ son los 10 de una cónica: $3,6,10,11,19,20,27,54,84,87$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 11:00–12:05 CET)

- **Encuesta de Radziszowski** (DS1, rev. 18, 2026), tabla Vb: valores exactos hasta $m=10$ ($R(C_4,K_{10})=36$), $40$–$43$ para $m=11$ y $43$–$51$ para $m=12$. Nada para $m\ge13$.
- **Envíos sobre #159 en este sitio.** Kawane (f5jz5d, t6atkd; Zenodo 10.5281/zenodo.24910030 y 24994559): testigos para $m=10,\dots,18$ y cotas superiores. Volokitin (ceahpk; github.com/jeckside/ramsey-c4-kn-records): $44$ ($m=12$, grafo de N. Marom), $53$ ($m=14$), $64$ ($m=16$, $ER_8$ sin núcleo ni puntos absolutos) y $67$ ($m=17$). Ivaj (h347ee): sin cotas numéricas.
- **Mejores cotas inferiores publicadas:** $L(2..18)=4,7,10,14,18,22,26,30,36,40,44,49,53,57,64,67,74$.
- **OEIS A403258** ($R(C_4,K_n)$) llega solo a $n=10$.
- **Para $m\ge19$ no encontré ninguna cota explícita.** Lo deducible de lo publicado es la cota por uniones disjuntas (lema 2), $B(m)=\max_{a+b=m+1}(L(a)+L(b)-1)$, aplicada repetidamente. Para ser generoso con ella le añado $ER_9$ y $ER_{11}$ completos ($\alpha=22$ y $29$, calculados aquí), que dan $R(C_4,K_{23})\ge92$ y $R(C_4,K_{30})\ge134$. No vi publicados esos dos valores de $\alpha$, pero son hechos directos sobre una construcción clásica y **no** los reclamo.
- **Dónde busqué:** /problem/159, /report/159 y los cuatro envíos de este sitio; las filas de MathMining (data.json del 25-12-2026; solo esos cuatro envíos); la wiki de plasma-ai/erdos; GitHub (repositorios: «erdos 159», «ramsey C4 Kn», «C4-free independence», «quadrilateral ramsey», «polarity graph ramsey», «ramsey-c4»; código: «R(C4,K19)», «R(C_4,K_{19})», «C4,K22»: nada relevante); los repositorios de Kawane, Volokitin y Marom; los issues de teorth/erdosproblems (#714 solo enlaza A403258); Zenodo; arXiv:1310.3017 (Lange–Livinsky–Radziszowski, hasta $m=12$); arXiv:1704.00487 (Mattheus–Pavese–Storme, cotas generales de $\alpha(ER_q)$); Xu–Shao–Radziszowski (RIT, artículo y transparencias de 2009, hasta $m=10$); una búsqueda web de «R(C4,K19)», «R(C4,K20)», «R(C4,K22)».

## 3. Resultados

### Resultado 1 (d), con los lemas 1–3 (a): doce cotas nuevas

| $m$ | testigo | $N$ | **nueva cota** $R(C_4,K_m)\ge$ | antes, $B(m)$ |
|---|---|---|---|---|
| 19 | $ER_9$ menos el subplano de Baer $PG(2,3)$ (13 puntos) | 78 | **79** | 77 |
| 20 | $ER_9$ menos 9 puntos | 82 | **83** | 80 |
| 21 | $G_{88}$ = $ER_9$ menos 3 puntos absolutos | 88 | **89** | 83 |
| 22 | $G_{88}\sqcup K_3$ | 91 | **92** | 87 |
| 23 | $G_{88}\sqcup 2K_3$ | 94 | **95** | 92 |
| 24 | $ER_{11}$ menos 36 puntos | 97 | **98** | 95 |
| 25 | $ER_{11}$ menos 29 puntos | 104 | **105** | 99 |
| 26 | $ER_{11}$ menos 22 puntos | 111 | **112** | 103 |
| 27 | $ER_{11}$ menos 16 puntos | 117 | **118** | 109 |
| 28 | $ER_{11}$ menos 8 puntos | 125 | **126** | 113 |
| 29 | $G_{132}$ = $ER_{11}$ menos 1 punto absoluto | 132 | **133** | 117 |
| 30 | $G_{132}\sqcup K_3$ | 135 | **136** | 134 |

Cada testigo no tiene $C_4$ y tiene $\alpha=m-1$ **exactamente**. Las listas de puntos borrados están en el programa de la sección 7 y en `datos/registros/certificacion.txt`; las aristas, en `datos/testigos/`.

**Lo nuevo es** esta tabla: no encontré ninguna cota publicada de $R(C_4,K_m)$ para $m\ge19$, y cada valor supera en entre 2 y 16 unidades la mejor cota que se deduce de los testigos publicados (más $ER_9$ y $ER_{11}$) por uniones disjuntas. No es nuevo: borrar vértices de un grafo de polaridad (Volokitin lo hizo para $m=16$), la construcción $ER_q$, el lema de uniones, ni ningún valor con $m\le18$.

### Resultado 2 (d): estructura de los testigos

- **$m=19$.** Los 13 puntos borrados son exactamente los de $PG(2,3)\subset PG(2,9)$, es decir, los puntos con las tres coordenadas en $GF(3)$. Así, $ER_9$ menos su subplano de Baer tiene 78 vértices y $\alpha=18$. La búsqueda local lo encontró sin buscar esta estructura.
- **Puntos absolutos.** En $ER_7$, $ER_9$ y $ER_{11}$, **todo** conjunto independiente máximo contiene la cónica entera (hay 24, 60 y 165 de tamaños 15, 22 y 29, y los enumeré todos). Por eso, borrar un punto absoluto baja $\alpha$ en uno. Para $q=7$ eso da $R(C_4,K_{15})\ge57$, que **ya era público** (Kawane). Borrar los puntos absolutos $(1,0,t)$, $(1,0,2t)$ y $(1,1,1)$ de $ER_9$ baja $\alpha$ a 20 ($G_{88}$). $G_{132}$ es $ER_{11}$ sin el punto absoluto $(1,1,8)$.
- **Lo que no mejoro.** Para $m\le18$, nada. Por ejemplo, ningún conjunto de 6 o menos vértices corta los 1638 conjuntos independientes de tamaño 17 de $ER_8$ (transversal mínimo exacto), así que sus subgrafos con $\alpha\le16$ tienen como mucho 66 vértices, lo que solo iguala $R(C_4,K_{17})\ge67$.

## 4. Lemas (a)

**Lema 1.** Si $G$ tiene $N$ vértices, no contiene $C_4$ y $\alpha(G)\le m-1$, entonces $R(C_4,K_m)\ge N+1$.
*Prueba.* Colorea de rojo las aristas de $K_N$ que están en $G$ y de azul las demás. Un $C_4$ rojo estaría en $G$, y un $K_m$ azul sería un conjunto independiente de $G$. $\square$

**Lema 2.** Si $G_1$ es un $(C_4,K_a;N_1)$-grafo y $G_2$ un $(C_4,K_b;N_2)$-grafo, entonces $G_1\sqcup G_2$ es un $(C_4,K_{a+b-1};N_1+N_2)$-grafo.
*Prueba.* Un $C_4$ es conexo y quedaría dentro de una componente; además $\alpha(G_1\sqcup G_2)=\alpha(G_1)+\alpha(G_2)\le a+b-2$. $\square$
Con $K_3$ ($\alpha=1$) se pasa de $m$ a $m+1$ añadiendo 3 vértices.

**Lema 3.** $ER_q$ y todos sus subgrafos inducidos no contienen $C_4$.
*Prueba.* Un vecino común de $x\ne y$ está en las rectas polares de $x$ y de $y$, que son distintas y se cortan en un solo punto. Un $C_4$ necesitaría dos vecinos comunes. $\square$

## 5. Método y comprobaciones

**Búsqueda (no certifica nada).** Una cadena voraz: en cada paso enumero **todos** los conjuntos independientes máximos y borro un transversal mínimo (exacto, o heurístico si el exacto pasaba de 40 s), con lo que $\alpha$ baja en uno. Después, una búsqueda local iterada que mejoró la fila $m=19$ de 77 a 78 vértices. Por último, el cierre por el lema 2 (filas 22, 23 y 30).

**Certificación.** Cada testigo es un fichero de aristas. Lo comprueban:
- **A** (`checkA.c`): comprueba que el grafo es simple, que **ningún** par de vértices tiene dos vecinos comunes, y calcula $\alpha$ exacto (ramificación y poda con recubrimiento voraz por cliques).
- **B** (`checkB.c` y su gemelo en Python `verify_py.py`; otro algoritmo): ramifica sobre un vértice de grado máximo, con la cota $\alpha\le|P|-|M|$ ($M$ emparejamiento maximal). Prueba que no hay $m$ vértices independientes y exhibe $m-1$.
- **C** (`ver159.c`, sección 7): **reconstruye** $ER_9$ y $ER_{11}$ desde cero, con su propia aritmética de $GF(9)$, sin usar los ficheros, y repite ambas comprobaciones.

Comprobaciones:
1. A, B y C certifican las 15 filas (las 12 nuevas, $G_{90}$ = $ER_9$ menos un punto absoluto, y $ER_9$, $ER_{11}$ completos): sin $C_4$ y $\alpha=m-1$. B en Python, hasta $N=104$.
2. Control negativo: con $m-1$ en lugar de $m$, A y B rechazan los 15 testigos.
3. `brute_test.py`: 400 grafos aleatorios con $n\le16$; A, B en C y B en Python coinciden con la fuerza bruta literal (todos los subconjuntos para $\alpha$, todas las 4-uplas para $C_4$). Cero discrepancias.
4. `brute_er.py`: fuerza bruta $\alpha(ER_2)=3$, $\alpha(ER_3)=5$, $\alpha(ER_4)=7$, sin $C_4$; A da lo mismo.
5. Valores conocidos: A reproduce $\alpha=15$ para el grafo de 63 vértices de Volokitin. $\alpha(ER_9)=22$ coincide con la cota inferior general de Mattheus–Pavese–Storme para $q=9$.
6. $B(m)$: `baseline.py` aplica el lema 2 repetidamente; lo comprobé a mano en $m=19$ ($74+4-1$) y $m=29$ ($74+44-1$).
7. Hashes SHA-256 de los testigos en `certificacion.txt`.
8. **Comprobación independiente** (Claude Opus 5.5, programas propios escritos sin leer los anteriores; `codigo/comprobacion_independiente.c` y `codigo/comprobacion_independiente_er.py`, salida en `datos/registros/comprobacion_independiente.txt`): (i) sobre los 15 ficheros de testigos, un programa nuevo comprueba que el grafo es simple, que ningún par de vértices tiene dos vecinos comunes, que **no** hay $m$ vértices independientes (ramificación sobre el vértice de grado máximo, reducción de vértices de grado $\le1$ y cota por recubrimiento con triángulos y aristas) y que sí hay $m-1$, conjunto que se comprueba aparte; coincide con la fuerza bruta en 600 casos aleatorios con $n\le15$. Las 15 filas pasan. (ii) Otro programa construye $ER_9$ y $ER_{11}$ con su propia aritmética, borra los puntos listados, añade los triángulos y comprueba con la forma canónica de nauty (`labelg`) que cada testigo es isomorfo a la descripción de la tabla; también que los 13 puntos de la fila $m=19$ son los de $PG(2,3)$ y que los borrados en $G_{88}$ y $G_{132}$ son absolutos.

## 6. Qué queda abierto

La pregunta de #159 no se toca: estas cotas son de orden $m^{3/2}$, como toda construcción de polaridad. La tabla casi seguro no es óptima: la búsqueda fue corta y solo dentro de $ER_9$ y $ER_{11}$. Pregunta (c): ¿sirve en general borrar el subplano de Baer de $ER_{q^2}$? Para $q=2$ no: $ER_4$ menos $PG(2,2)$ tiene 14 vértices y $\alpha=5$ (d), lejos de $R(C_4,K_6)\ge18$. Para $q=4$ ($ER_{16}$, 273 vértices) el cálculo exacto de $\alpha$ es caro, y $\alpha(ER_{13})$ no terminó en 12 minutos.

## 7. Reproducir

```
cc -O2 -o ver159 ver159.c && ./ver159     # unos 2 minutos en un núcleo; 15 líneas "OK"
sh certify.sh salida 104                  # A y B sobre los ficheros (codigo/ y datos/conjuntos/ en una carpeta); unos 12 minutos
python3 -I brute_test.py 1 200; python3 -I brute_test.py 2 200; python3 -I baseline.py 23:92,30:134
```

```c
/* ver159.c: rebuilds every witness for Erdos #159 from scratch and checks it.
   ER_q: points of PG(2,q) in the order (1,x,y) [index x*q+y], (0,1,y) [q*q+y], (0,0,1) [q*q+q];
   x ~ y iff x != y and x.y = 0.  GF(11) = Z/11Z.  GF(9) = GF(3)[t]/(t^2+1); element a+3b means a+b*t.
   Row: delete the listed points, renumber the rest in increasing order, add k disjoint triangles.
   Checks: no two vertices have 2 common neighbours (no C4), and alpha computed exactly
   (branch and bound, bound = greedy partition of the candidates into cliques).
   cc -O2 -o ver159 ver159.c && ./ver159 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#define MX 192
#define W 3
typedef struct { uint64_t w[W]; } S;
static int q, n, best; static S adj[MX];
static int fadd(int a, int b) { return q == 11 ? (a + b) % 11 : (a % 3 + b % 3) % 3 + 3 * ((a / 3 + b / 3) % 3); }
static int fmul(int a, int b) {
  if (q == 11) return a * b % 11;
  int a0 = a % 3, a1 = a / 3, b0 = b % 3, b1 = b / 3;      /* t^2 = -1 = 2 */
  return (a0 * b0 + 2 * a1 * b1) % 3 + 3 * ((a0 * b1 + a1 * b0) % 3);
}
static void put(S *s, int v) { s->w[v >> 6] |= 1ull << (v & 63); }
static void del(S *s, int v) { s->w[v >> 6] &= ~(1ull << (v & 63)); }
static int low(const S *s) { for (int i = 0; i < W; i++) if (s->w[i]) return 64 * i + __builtin_ctzll(s->w[i]); return -1; }
static int pc(const S *s) { int c = 0; for (int i = 0; i < W; i++) c += __builtin_popcountll(s->w[i]); return c; }
static void build(int qq, const int *dl, int nd, int k3) {
  q = qq; int N = q * q + q + 1, P[MX][3], id[MX], gone[MX] = {0};
  for (int x = 0; x < q; x++) for (int y = 0; y < q; y++) { P[x*q+y][0] = 1; P[x*q+y][1] = x; P[x*q+y][2] = y; }
  for (int y = 0; y < q; y++) { P[q*q+y][0] = 0; P[q*q+y][1] = 1; P[q*q+y][2] = y; }
  P[q*q+q][0] = 0; P[q*q+q][1] = 0; P[q*q+q][2] = 1;
  for (int i = 0; i < nd; i++) gone[dl[i]] = 1;
  n = 0; for (int i = 0; i < N; i++) id[i] = gone[i] ? -1 : n++;
  memset(adj, 0, sizeof adj);
  for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) if (id[i] >= 0 && id[j] >= 0) {
    int d = fadd(fadd(fmul(P[i][0], P[j][0]), fmul(P[i][1], P[j][1])), fmul(P[i][2], P[j][2]));
    if (d == 0) { put(&adj[id[i]], id[j]); put(&adj[id[j]], id[i]); } }
  for (int t = 0; t < k3; t++, n += 3) for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) if (a != b) put(&adj[n+a], n+b);
}
static void expand(S C, int sz) {
  int ord[MX], col[MX], k = 0, c = 0; S R = C;
  while (low(&R) >= 0) { c++; S Q = R; int v;
    while ((v = low(&Q)) >= 0) { del(&R, v); del(&Q, v); for (int i = 0; i < W; i++) Q.w[i] &= adj[v].w[i]; ord[k] = v; col[k++] = c; } }
  for (int i = k - 1; i >= 0; i--) {
    if (sz + col[i] <= best) return;
    int v = ord[i]; S C2 = C; del(&C2, v); for (int j = 0; j < W; j++) C2.w[j] &= ~adj[v].w[j];
    if (low(&C2) < 0) { if (sz + 1 > best) best = sz + 1; } else expand(C2, sz + 1);
    del(&C, v);
  }
}
static const int D19[] = {0,1,2,9,10,11,18,19,20,81,82,83,90};
static const int D20[] = {2,3,6,10,19,27,54,81,84};
static const int D21[] = {3,6,10};
static const int D24[] = {2,4,6,12,19,23,29,30,31,42,43,44,46,52,54,55,60,70,72,74,84,89,91,92,93,95,96,97,102,103,108,112,118,120,125,131};
static const int D25[] = {2,4,6,19,23,29,30,31,42,43,44,46,54,55,70,72,74,84,91,92,93,95,96,97,102,118,120,125,131};
static const int D26[] = {4,6,19,23,29,30,31,42,43,46,55,70,72,74,84,91,93,95,97,102,118,120};
static const int D27[] = {6,19,23,29,30,31,42,46,55,70,93,95,97,102,118,120};
static const int D28[] = {6,19,31,42,70,95,102,120};
static const int D29[] = {19};
static const int D22b[] = {3};
struct row { int m, q; const int *d; int nd, k3; } rows[] = {
  {19,9,D19,13,0}, {20,9,D20,9,0}, {21,9,D21,3,0}, {22,9,D21,3,1}, {23,9,D21,3,2},
  {24,11,D24,36,0}, {25,11,D25,29,0}, {26,11,D26,22,0}, {27,11,D27,16,0}, {28,11,D28,8,0},
  {29,11,D29,1,0}, {30,11,D29,1,1}, {22,9,D22b,1,0}, {23,9,D21,0,0}, {30,11,D29,0,0} };
int main(void) {
  int bad = 0;
  for (unsigned r = 0; r < sizeof rows / sizeof rows[0]; r++) {
    build(rows[r].q, rows[r].d, rows[r].nd, rows[r].k3);
    int c4 = 0, e = 0;
    for (int u = 0; u < n; u++) { e += pc(&adj[u]);
      for (int v = u + 1; v < n; v++) { S x; for (int i = 0; i < W; i++) x.w[i] = adj[u].w[i] & adj[v].w[i]; if (pc(&x) > 1) c4 = 1; } }
    S A; memset(&A, 0, sizeof A); for (int v = 0; v < n; v++) put(&A, v);
    best = 0; expand(A, 0);
    int ok = !c4 && best == rows[r].m - 1; bad += !ok;
    printf("m=%d ER_%d minus %d points + %d triangle(s): N=%d edges=%d C4-free=%s alpha=%d -> R(C4,K%d) >= %d %s\n",
      rows[r].m, rows[r].q, rows[r].nd, rows[r].k3, n, e / 2, c4 ? "NO" : "yes", best, rows[r].m, n + 1, ok ? "OK" : "FAIL");
  }
  return bad != 0;
}
```
