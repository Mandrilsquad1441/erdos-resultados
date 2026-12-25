/* pequenos: comprobacion literal en casos pequenos.  Lee por stdin TODOS los grafos sin triangulos de
   n vertices en graph6 (salida de "geng -t n") y, con alpha y chi calculados por fuerza bruta, comprueba:
   (1) alpha(G) >= a(n) = max{t : R(3,t) <= n}, con R(3,2)=3, R(3,3)=6, R(3,4)=9, R(3,5)=14
   (2) n - alpha(G) >= h(chi(G)-1), con h(0..4) = 0,1,2,5,11  [lema principal]
   (3) para TODO G con chi >= 3 (sin exigir criticidad): n-1-Delta >= h(chi-1) y Delta >= D(chi) (Brooks);
       ademas, para cada vertice v, chi(G-N[v]) >= chi-1 (lema 2); se cuentan aparte los criticos
   e imprime el minimo de alpha y el maximo de chi (= f(n)).   uso: geng -tq n | pequenos n */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t u32;
static int n; static u32 adj[32];
static int mis(u32 cand){            /* alpha de G[cand] por ramificacion */
  int v, a, b; if (!cand) return 0;
  v = __builtin_ctz(cand);
  a = mis(cand & ~(1u << v));
  b = 1 + mis(cand & ~(1u << v) & ~adj[v]);
  return a > b ? a : b; }
static int bip(u32 set){            /* G[set] bipartito: 2-coloracion por BFS */
  u32 side = 0, seen = 0;
  while (set & ~seen) { int r = __builtin_ctz(set & ~seen); u32 fr = 1u << r; seen |= fr;
    while (fr) { int u = __builtin_ctz(fr); u32 nb = adj[u] & set; fr &= fr - 1;
      { u32 m = nb; while (m) { int w = __builtin_ctz(m); m &= m - 1;
          if (seen >> w & 1) { if (((side >> w) & 1) == ((side >> u) & 1)) return 0; }
          else { seen |= 1u << w; if (!((side >> u) & 1)) side |= 1u << w; fr |= 1u << w; } } } } }
  return 1; }
static int colk(u32 set, int k);
static int mis_ext(u32 set, int k, u32 cls, u32 cand){ /* extiende cls (independiente) a maximal en G[set] */
  u32 c2 = cand; int u;
  if (!cand) { /* cls maximal si ningun vertice de set\cls es no adyacente a todo cls */
    u32 out = set & ~cls, t = out;
    while (t) { int w = __builtin_ctz(t); t &= t - 1; if (!(adj[w] & cls)) return 0; }
    return colk(set & ~cls, k - 1); }
  u = __builtin_ctz(c2);
  if (mis_ext(set, k, cls | (1u << u), cand & ~(1u << u) & ~adj[u])) return 1;
  return mis_ext(set, k, cls, cand & ~(1u << u)); }
static int colk(u32 set, int k){     /* G[set] k-coloreable; la clase del menor vertice v se toma maximal */
  int v; u32 t;
  if (!set) return 1; if (k <= 0) return 0;
  if (k == 1) { t = set; while (t) { int u = __builtin_ctz(t); t &= t - 1; if (adj[u] & set) return 0; } return 1; }
  if (k == 2) return bip(set);
  v = __builtin_ctz(set);
  return mis_ext(set, k, 1u << v, set & ~(1u << v) & ~adj[v]); }
static int chi(u32 set){ int k = 0; while (!colk(set, k)) k++; return k; }
int main(int argc, char **argv){
  char s[256]; int R3[6] = {0, 1, 3, 6, 9, 14}, h[6] = {0, 1, 2, 5, 11, 22};
  long long cnt = 0, bad1 = 0, bad2 = 0, bad3 = 0, ncrit = 0; int minal = 99, maxchi = 0, a = 0, t;
  n = 0;
  while (fgets(s, sizeof s, stdin)) {
    int i, j, k = 0, bit = 0, al, c, D = 0; u32 all;
    s[strcspn(s, "\r\n")] = 0; n = s[0] - 63; memset(adj, 0, sizeof adj);
    for (j = 1; j < n; j++) for (i = 0; i < j; i++) { if (((s[1 + k] - 63) >> (5 - bit)) & 1) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
      if (++bit == 6) { bit = 0; k++; } }
    all = (n == 32) ? 0xffffffffu : ((1u << n) - 1);
    al = mis(all); c = chi(all); cnt++;
    for (i = 0; i < n; i++) if (__builtin_popcount(adj[i]) > D) D = __builtin_popcount(adj[i]);
    a = 0; for (t = 1; t <= 5; t++) if (R3[t] <= n) a = t;
    if (al < a) bad1++;
    if (n - al < h[c - 1]) bad2++;
    if (al < minal) minal = al; if (c > maxchi) maxchi = c;
    if (c >= 3) { int crit = 1, Dk = (c == 3) ? 2 : c;
      if (n - 1 - D < h[c - 1] || D < Dk) bad3++;
      for (i = 0; i < n; i++) if (chi(all & ~(1u << i) & ~adj[i]) < c - 1) bad3++;
      for (i = 0; i < n && crit; i++) if (chi(all & ~(1u << i)) >= c) crit = 0;
      if (crit) ncrit++; } }
  printf("n=%d grafos=%lld min_alpha=%d (a(n)=%d) max_chi=f(n)=%d criticos(chi>=3)=%lld fallos: (1)=%lld (2)=%lld (3)=%lld\n",
         n, cnt, minal, a, maxchi, ncrit, bad1, bad2, bad3);
  return 0; }
