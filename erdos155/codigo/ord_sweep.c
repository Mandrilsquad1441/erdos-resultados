/* ord_sweep.c -- programa B (Erdos #155), escrito aparte de dts_enum.c.
   Busca dos conjuntos de Sidon B={b_1<..<b_D}, C={c_1<..<c_D} en [0,s]
   cuyos conjuntos de diferencias positivas son disjuntos y con b_i <= c_i
   para todo i ("par ordenado").  Lista todos los que tienen b_1 = 0 y
   c_D = s: cualquier par ordenado de amplitud <= s se traslada a b_1 = 0
   (b_1 es el minimo) y, desplazando C a la derecha, a c_D = s.
   Las marcas se colocan por posicion creciente (en la misma posicion, la de
   B antes que la de C); b_i <= c_i equivale a que todo prefijo tenga al menos
   tantas marcas de B como de C.
   Poda: los huecos que faltan en B y en C son diferencias distintas aun no
   usadas, asi que la suma de las r mas pequenas libres no puede exceder el
   espacio que queda (para B, para C y para ambos juntos); y cada parte que
   falta necesita al menos la longitud de la regla de Golomb optima.
   Uso: ord_sweep D s [maxprint]  ->  lineas "SOL B=... C=..." y
        "RESULT D=.. s=.. solutions=.. nodes=..".                          */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned __int128 u128;
static int D, s, maxprint = 20;
static long long nsol = 0, nodes = 0;
static int bm[20], cm[20];
static const int ogr[] = {0, 0, 1, 3, 6, 11, 17, 25, 34, 44, 55, 72, 85, 106, 127, 151, 177};
static u128 FULL;                         /* bits 1..s */
/* suma de los m menores v en [1,s] con el bit v de dist libre */
static int minsum(u128 dist, int m) {
  u128 fr = ~dist & FULL;
  unsigned long long lo = (unsigned long long)fr, hi = (unsigned long long)(fr >> 64);
  int sum = 0;
  while (m > 0) {
    int v;
    if (lo) { v = __builtin_ctzll(lo); lo &= lo - 1; }
    else if (hi) { v = 64 + __builtin_ctzll(hi); hi &= hi - 1; }
    else return 1 << 20;
    sum += v; m--;
  }
  return sum;
}
static int feasible(int nb, int lastb, int nc, int lastc, int pos, u128 dist) {
  int rb = D - nb, roomB = s - lastb, rc, roomC;
  if (nc == 0) { rc = D - 1; roomC = s - pos; } else { rc = D - nc; roomC = s - lastc; }
  if (roomB < ogr[rb + 1] || roomC < ogr[rc + 1]) return 0;
  if (nc > 0 && rc == 0 && lastc != s) return 0;
  if (rb && minsum(dist, rb) > roomB) return 0;
  if (rc && minsum(dist, rc) > roomC) return 0;
  if (rb + rc && minsum(dist, rb + rc) > roomB + roomC) return 0;
  return 1;
}
static void out(void) {
  nsol++;
  if (nsol > maxprint) return;
  printf("SOL B=");
  for (int i = 0; i < D; i++) printf("%d%c", bm[i], i < D - 1 ? ',' : ' ');
  printf("C=");
  for (int i = 0; i < D; i++) printf("%d%c", cm[i], i < D - 1 ? ',' : '\n');
}
/* lastpos/lasttype: posicion y tipo (0=B, 1=C) de la ultima marca */
static void dfs(int nb, int lastb, u128 leftB, int nc, int lastc, u128 leftC,
                u128 dist, int lastpos, int lasttype) {
  nodes++;
  if (nb == D && nc == D) { if (lastc == s) out(); return; }
  for (int q = lastpos; q <= s; q++) {
    if (nb < D && q != lastpos) {                      /* marca de B en q */
      u128 nd = leftB << (q - lastb);
      if (!(nd & dist) && feasible(nb + 1, q, nc, lastc, q, dist | nd)) {
        bm[nb] = q;
        dfs(nb + 1, q, nd | 1, nc, lastc, leftC, dist | nd, q, 0);
      }
    }
    if (nc < D && nc + 1 <= nb && !(q == lastpos && lasttype == 1)) {  /* marca de C */
      if (nc == 0) {
        if (feasible(nb, lastb, 1, q, q, dist)) {
          cm[0] = q;
          dfs(nb, lastb, leftB, 1, q, (u128)1, dist, q, 1);
        }
      } else {
        u128 nd = leftC << (q - lastc);
        if (!(nd & dist) && feasible(nb, lastb, nc + 1, q, q, dist | nd)) {
          cm[nc] = q;
          dfs(nb, lastb, leftB, nc + 1, q, nd | 1, dist | nd, q, 1);
        }
      }
    }
  }
}
int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "uso: %s D s [maxprint]\n", argv[0]); return 1; }
  D = atoi(argv[1]); s = atoi(argv[2]); if (argc > 3) maxprint = atoi(argv[3]);
  if (D < 2 || D > 15 || s > 126) { fprintf(stderr, "fuera de rango\n"); return 1; }
  FULL = ((((u128)1) << (s + 1)) - 1) ^ (u128)1;
  bm[0] = 0;                                   /* b_1 = 0 */
  dfs(1, 0, (u128)1, 0, -1, (u128)0, (u128)0, 0, 0);
  printf("RESULT D=%d s=%d solutions=%lld nodes=%lld\n", D, s, nsol, nodes);
  return 0;
}
