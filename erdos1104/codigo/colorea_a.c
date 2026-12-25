/* colorea_a: comprobador exacto de k-colorabilidad (DSATUR con ramificacion completa), n <= 64.
   Lee un grafo en graph6 (una linea) o en lista de adyacencia "v: u1 u2 ..." (opcion -l).
   Comprueba simetria y ausencia de triangulos, y para k dado decide si hay k-coloracion;
   si la hay la imprime y la verifica.  uso: colorea_a [-l] fichero k */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n; static u64 adj[64]; static int col[64]; static long long nodes;
static int K;
static int read_g6(const char *s){
  int i, j, k = 0, bit = 0; const char *p = s + 1; n = s[0] - 63;
  memset(adj, 0, sizeof adj);
  for (j = 1; j < n; j++) for (i = 0; i < j; i++) {
    int x = (p[k] - 63) >> (5 - bit) & 1;
    if (x) { adj[i] |= 1ull << j; adj[j] |= 1ull << i; }
    if (++bit == 6) { bit = 0; k++; } }
  return n; }
static int read_list(FILE *f){
  char line[4096]; int maxv = -1; memset(adj, 0, sizeof adj);
  while (fgets(line, sizeof line, f)) { char *q = strchr(line, ':'); int v, u; char *tok;
    if (!q) continue; v = atoi(line); if (v > maxv) maxv = v;
    for (tok = strtok(q + 1, " \t\r\n"); tok; tok = strtok(0, " \t\r\n")) { u = atoi(tok);
      adj[v] |= 1ull << u; if (u > maxv) maxv = u; } }
  n = maxv + 1; return n; }
static int dsatur(int ncol){ /* ncol = colores ya usados (simetria: un color nuevo como mucho) */
  int v, best = -1, bsat = -1, bdeg = -1, c;
  nodes++;
  for (v = 0; v < n; v++) if (col[v] < 0) {
    u64 seen = 0; int s, d = 0; u64 m = adj[v];
    while (m) { int u = __builtin_ctzll(m); m &= m - 1; if (col[u] >= 0) seen |= 1ull << col[u]; else d++; }
    s = __builtin_popcountll(seen);
    if (s > bsat || (s == bsat && d > bdeg)) { bsat = s; bdeg = d; best = v; } }
  if (best < 0) return 1;
  for (c = 0; c < K && c <= ncol; c++) {
    u64 m = adj[best]; int ok = 1;
    while (m) { int u = __builtin_ctzll(m); m &= m - 1; if (col[u] == c) { ok = 0; break; } }
    if (!ok) continue;
    col[best] = c;
    if (dsatur(c == ncol ? ncol + 1 : ncol)) return 1;
    col[best] = -1; }
  return 0; }
int main(int argc, char **argv){
  int lst = 0, a = 1, i, j, l, tri = 0, e = 0, sym = 1, res; FILE *f;
  if (!strcmp(argv[1], "-l")) { lst = 1; a = 2; }
  f = fopen(argv[a], "r"); K = atoi(argv[a + 1]);
  if (lst) read_list(f); else { char s[8192]; if (!fgets(s, sizeof s, f)) return 1; s[strcspn(s, "\r\n")] = 0; read_g6(s); }
  for (i = 0; i < n; i++) for (j = 0; j < n; j++) if (((adj[i] >> j) & 1) != ((adj[j] >> i) & 1)) sym = 0;
  for (i = 0; i < n; i++) { if (adj[i] >> i & 1) sym = 0; e += __builtin_popcountll(adj[i]); }
  for (i = 0; i < n; i++) for (j = i + 1; j < n; j++) if (adj[i] >> j & 1) for (l = j + 1; l < n; l++)
    if ((adj[i] >> l & 1) && (adj[j] >> l & 1)) tri++;
  printf("n=%d aristas=%d simetrico_sin_lazos=%d triangulos=%d\n", n, e / 2, sym, tri);
  for (i = 0; i < n; i++) col[i] = -1;
  res = dsatur(0);
  printf("k=%d: %s (nodos=%lld)\n", K, res ? "COLOREABLE" : "NO COLOREABLE", nodes);
  if (res) { int bad = 0; for (i = 0; i < n; i++) { u64 m = adj[i]; if (col[i] < 0 || col[i] >= K) bad = 1;
      while (m) { int u = __builtin_ctzll(m); m &= m - 1; if (col[u] == col[i]) bad = 1; } }
    printf("coloracion verificada=%d :", !bad); for (i = 0; i < n; i++) printf(" %d", col[i]); printf("\n"); }
  return 0; }
