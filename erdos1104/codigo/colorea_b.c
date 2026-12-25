/* colorea_b (escrito aparte de colorea_a): k-colorabilidad exacta con ORDEN ESTATICO de vertices
   (grado decreciente, desempate por indice), matriz de adyacencia de bytes y comprobacion hacia
   delante: cada vertice no coloreado guarda la lista de colores prohibidos; si alguno se queda sin
   colores se poda.  Simetria: el color de un vertice es como mucho (max color usado)+1.
   Lee graph6 (una linea).  uso: colorea_b fichero.g6 k */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, K; static unsigned char A[64][64]; static int ord[64], col[64];
static int forb[64][16];          /* forb[v][c] = numero de vecinos coloreados de v con color c */
static long long nodes;
static int rec(int i, int maxc){
  int v, c, ok;
  nodes++;
  if (i == n) return 1;
  v = ord[i];
  for (c = 0; c < K && c <= maxc + 1; c++) {
    int u, dead = 0;
    if (forb[v][c]) continue;
    col[v] = c;
    for (u = 0; u < n; u++) if (A[v][u] && col[u] < 0) {
      forb[u][c]++;
      if (forb[u][c] == 1) { int cc, any = 0; for (cc = 0; cc < K; cc++) if (!forb[u][cc]) { any = 1; break; } if (!any) dead = 1; } }
    ok = !dead && rec(i + 1, c > maxc ? c : maxc);
    if (ok) return 1;
    for (u = 0; u < n; u++) if (A[v][u] && col[u] < 0) forb[u][c]--;
    col[v] = -1; }
  return 0; }
int main(int argc, char **argv){
  char s[8192]; FILE *f = fopen(argv[1], "r"); int i, j, k = 0, bit = 0, deg[64], t, e = 0, tri = 0, l;
  K = atoi(argv[2]);
  if (!fgets(s, sizeof s, f)) return 1; s[strcspn(s, "\r\n")] = 0;
  n = s[0] - 63;
  for (j = 1; j < n; j++) for (i = 0; i < j; i++) { int x = ((s[1 + k] - 63) >> (5 - bit)) & 1;
      A[i][j] = A[j][i] = (unsigned char)x; if (++bit == 6) { bit = 0; k++; } }
  for (i = 0; i < n; i++) { deg[i] = 0; for (j = 0; j < n; j++) deg[i] += A[i][j]; e += deg[i]; ord[i] = i; col[i] = -1; }
  for (i = 0; i < n; i++) for (j = i + 1; j < n; j++) for (l = j + 1; l < n; l++) if (A[i][j] && A[j][l] && A[i][l]) tri++;
  for (i = 0; i < n; i++) for (j = i + 1; j < n; j++)
    if (deg[ord[j]] > deg[ord[i]] || (deg[ord[j]] == deg[ord[i]] && ord[j] < ord[i])) { t = ord[i]; ord[i] = ord[j]; ord[j] = t; }
  printf("n=%d aristas=%d triangulos=%d\n", n, e / 2, tri);
  i = rec(0, -1);
  printf("k=%d: %s (nodos=%lld)\n", K, i ? "COLOREABLE" : "NO COLOREABLE", nodes);
  if (i) { int bad = 0; for (j = 0; j < n; j++) for (l = 0; l < n; l++) if (A[j][l] && col[j] == col[l]) bad = 1;
    printf("coloracion verificada=%d\n", !bad); }
  return 0; }
