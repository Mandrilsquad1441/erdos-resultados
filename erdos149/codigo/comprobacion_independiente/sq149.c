// Coordinator's independent census for Erdos #149 on circulants (written without reading sei1.c/seiv.c).
// For each n: every nonempty S in {1..floor(n/2)} (bitmask, bit d-1 = distance d). Delta = sum over d in S of
// (2, or 1 if d = n/2). Trivial if #edges <= B(Delta) (one colour per edge). Otherwise S is processed only if it is the
// minimum of its orbit under multiplication by units; the class gets a strong edge colouring by DSATUR on the conflict
// graph (random restarts if needed) and the colouring is checked from the definition: for every vertex p, each edge at p
// has a colour that no other edge meeting the closed neighbourhood N[p] has.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef unsigned long long u64;
static int n, h;
static int B_of(int D) { return D % 2 == 0 ? 5 * D * D / 4 : (5 * D * D - 2 * D + 1) / 4; }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
#define MAXE 1600
#define CW 12            // colour words: up to 768 colours
static int ea[MAXE], eb[MAXE], m, col[MAXE], deg[MAXE], *nb[MAXE], nbuf[MAXE * 1200];
static int inc[64][64], ninc[64]; static u64 N[64];
static u64 forb[MAXE][CW]; static int sat[MAXE];
static unsigned rs = 12345u; static unsigned rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int dsatur(int limit, int randomize) {
  memset(forb, 0, sizeof(u64) * CW * m); memset(sat, 0, sizeof(int) * m);
  for (int i = 0; i < m; i++) col[i] = -1;
  for (int step = 0; step < m; step++) {
    int best = -1, bs = -1, bd = -1; unsigned br = 0;
    for (int i = 0; i < m; i++) if (col[i] < 0) {
      unsigned r = randomize ? rnd() : 0;
      if (sat[i] > bs || (sat[i] == bs && (deg[i] > bd || (deg[i] == bd && r > br)))) { best = i; bs = sat[i]; bd = deg[i]; br = r; } }
    int c = 0; while (c < CW * 64 && (forb[best][c >> 6] >> (c & 63) & 1)) c++;
    if (c >= limit) return 0;
    col[best] = c;
    for (int j = 0; j < deg[best]; j++) { int f = nb[best][j]; if (col[f] < 0 && !(forb[f][c >> 6] >> (c & 63) & 1)) { forb[f][c >> 6] |= 1ULL << (c & 63); sat[f]++; } }
  }
  return 1;
}
static int stamp[MAXE], st = 0, cnt[CW * 64];
static int check(int limit) {
  for (int i = 0; i < m; i++) if (col[i] < 0 || col[i] >= limit) return 0;
  for (int p = 0; p < n; p++) {
    st++; int list[MAXE], nl = 0;
    u64 T = N[p]; while (T) { int w = __builtin_ctzll(T); T &= T - 1;
      for (int j = 0; j < ninc[w]; j++) { int f = inc[w][j]; if (stamp[f] != st) { stamp[f] = st; list[nl++] = f; } } }
    for (int i = 0; i < nl; i++) cnt[col[list[i]]]++;
    int ok = 1; for (int j = 0; j < ninc[p]; j++) if (cnt[col[inc[p][j]]] != 1) ok = 0;
    for (int i = 0; i < nl; i++) cnt[col[list[i]]] = 0;
    if (!ok) return 0;
  }
  return 1;
}
int main(int argc, char **argv) {
  n = atoi(argv[1]); h = n / 2;
  int units[64], nu = 0; for (int u = 1; u <= h; u++) if (gcd(u, n) == 1) units[nu++] = u;
  long trivial = 0, nontriv_sets = 0, classes = 0, fails = 0, restarts = 0; long byD[64] = {0}, byDc[64] = {0};
  unsigned long long edges = 0; int maxk = 0; clock_t t0 = clock();
  unsigned long NS = 1UL << h;
  for (unsigned long S = 1; S < NS; S++) {
    int D = 0; for (int d = 1; d <= h; d++) if (S >> (d - 1) & 1) D += (2 * d == n) ? 1 : 2;
    int me = n * D / 2, B = B_of(D);
    if (me <= B) { trivial++; continue; }
    nontriv_sets++;
    int canon = 1;
    for (int k = 1; k < nu && canon; k++) { unsigned long T = 0; int u = units[k];
      for (int d = 1; d <= h; d++) if (S >> (d - 1) & 1) { int e = (int)((long)u * d % n); if (e > h) e = n - e; T |= 1UL << (e - 1); }
      if (T < S) canon = 0; }
    if (!canon) continue;
    classes++; byD[D]++; int g = n; for (int d = 1; d <= h; d++) if (S >> (d - 1) & 1) g = gcd(g, d); if (g == 1) byDc[D]++;
    // build graph and edges
    m = 0; memset(ninc, 0, sizeof ninc);
    for (int x = 0; x < n; x++) N[x] = 1ULL << x;
    for (int d = 1; d <= h; d++) if (S >> (d - 1) & 1)
      for (int x = 0; x < n; x++) { if (2 * d == n && x >= h) continue; int y = (x + d) % n;
        ea[m] = x; eb[m] = y; inc[x][ninc[x]++] = m; inc[y][ninc[y]++] = m; N[x] |= 1ULL << y; N[y] |= 1ULL << x; m++; }
    if (m != me || m > MAXE) { printf("BUG n=%d S=%lu m=%d\n", n, S, m); return 1; }
    int *bp = nbuf;
    for (int e = 0; e < m; e++) { st++; stamp[e] = st; nb[e] = bp; int c = 0; u64 T = N[ea[e]] | N[eb[e]];
      while (T) { int w = __builtin_ctzll(T); T &= T - 1; for (int j = 0; j < ninc[w]; j++) { int f = inc[w][j]; if (stamp[f] != st) { stamp[f] = st; bp[c++] = f; } } }
      deg[e] = c; bp += c; }
    int ok = dsatur(B, 0);
    for (int r = 0; !ok && r < 50; r++) { restarts++; ok = dsatur(B, 1); }
    if (!ok || !check(B)) { fails++; printf("FAIL n=%d S=%lu D=%d B=%d\n", n, S, D, B); continue; }
    int k = 0; for (int i = 0; i < m; i++) if (col[i] + 1 > k) k = col[i] + 1;
    if (k > maxk) maxk = k; edges += m;
  }
  printf("%s n=%d sets=%lu trivial=%ld nontrivial_sets=%ld classes=%ld fails=%ld restarts=%ld edges=%llu maxk=%d cpu=%.1fs byD:",
         fails ? "SQ149_FAIL" : "SQ149_OK", n, NS - 1, trivial, nontriv_sets, classes, fails, restarts, edges, maxk, (double)(clock() - t0) / CLOCKS_PER_SEC);
  for (int D = 1; D < 64; D++) if (byD[D]) printf(" %d:%ld:%ld", D, byD[D], byDc[D]);
  printf("\n"); return 0;
}
