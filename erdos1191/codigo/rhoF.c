/* rhoF.c -- fast exhaustive decision: does a Golomb ruler 0=b_0<...<b_n exist with b_k<=U_k ?
   U_k = floor(m k^2/q) (mode 0) or ceil(m k^2/q)-1 (mode 1).
   Bitset search in coordinates relative to the last mark p=b_k:
     list : bit o set  <=>  p-o is a mark            (o>=1)
     dist : bit d set  <=>  d is a difference of two marks
     comp : bit o set  <=>  p+o conflicts with the marks (p+o-b_i in dist for some i<=k)
   Step to p'=p+s (s allowed iff comp bit s clear):
     list' = (list<<s) | bit(s);  dist' = dist | list';  comp' = (comp>>s) | dist'.
   Pruning: (P1) s <= hi_{k+1}-p with hi_j = min_{i>=j} (U_i - tri(i-j)), tri(t)=t(t+1)/2.
   mode 2: branch and bound. Starts with the strict bound m/q; each ruler found replaces the
   bound by its own value max b_k/k^2 (strict), and the search continues; it stops when the
   tree is exhausted or the value reaches the stop bound lm/lq. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 64
#ifndef W
#define W 32
#endif
typedef uint64_t u64;
static int n;
static long U[MAXN + 2], hi[MAXN + 2], b[MAXN + 2];
static u64 LIST[MAXN + 2][W], DIST[MAXN + 2][W], COMP[MAXN + 2][W];
static unsigned long long nodes, lev[MAXN + 2];

static inline void shl(u64 *r, const u64 *a, long s) { /* r = a << s */
  long ws = s >> 6; int bs = s & 63;
  for (long i = W - 1; i >= 0; i--) {
    u64 v = 0;
    if (i - ws >= 0) { v = a[i - ws] << bs; if (bs && i - ws - 1 >= 0) v |= a[i - ws - 1] >> (64 - bs); }
    r[i] = v;
  }
}
static inline void shr(u64 *r, const u64 *a, long s) { /* r = a >> s */
  long ws = s >> 6; int bs = s & 63;
  for (long i = 0; i < W; i++) {
    u64 v = 0;
    if (i + ws < W) { v = a[i + ws] >> bs; if (bs && i + ws + 1 < W) v |= a[i + ws + 1] << (64 - bs); }
    r[i] = v;
  }
}
static long BM, BQ, LM, LQ; /* current strict bound BM/BQ, stop bound LM/LQ (mode 2) */
static int mode;
static unsigned long epoch;
static void setU(long m, long q, int md) {
  for (long k = 1; k <= n; k++) { long num = m * k * k; U[k] = md == 0 ? num / q : (num + q - 1) / q - 1; }
  for (int k = 1; k <= n; k++) {
    long v = U[k];
    for (int j = k; j <= n; j++) { long t = U[j] - (long)(j - k) * (j - k + 1) / 2; if (t < v) v = t; }
    hi[k] = v;
  }
}
static int found(void) { /* mode 2: a full ruler b_0..b_n with all b_k<=U_k was reached */
  long vm = 0, vq = 1;
  for (long k = 1; k <= n; k++) if (b[k] * vq > vm * k * k) { vm = b[k]; vq = k * k; }
  printf("IMPROVED value=%ld/%ld nodes=%llu\nW", vm, vq, nodes);
  for (int i = 0; i <= n; i++) printf(" %ld", b[i]);
  printf("\n"); fflush(stdout);
  BM = vm; BQ = vq;
  if (BM * LQ <= LM * BQ) return 1; /* reached the known lower bound: stop */
  setU(BM, BQ, 1); epoch++;
  return 0;
}
static int dfs(int k) { /* marks b_0..b_k placed, k<n */
  long p = b[k];
  long smax = hi[k + 1] - p;
  const u64 *c = COMP[k];
  unsigned long ep = epoch;
  for (long w = 0; (w << 6) <= smax; w++) {
    u64 x = ~c[w];
    if (w == 0) x &= ~1ULL;
    while (x) {
      long s = (w << 6) + __builtin_ctzll(x);
      x &= x - 1;
      if (s > smax) return 0;
      nodes++; lev[k + 1]++;
      b[k + 1] = p + s;
      if (k + 1 == n) { if (mode != 2) return 1; if (found()) return 1; }
      else {
      u64 *l2 = LIST[k + 1], *d2 = DIST[k + 1], *c2 = COMP[k + 1];
      shl(l2, LIST[k], s);
      l2[s >> 6] |= 1ULL << (s & 63);
      for (int i = 0; i < W; i++) d2[i] = DIST[k][i] | l2[i];
      shr(c2, c, s);
      for (int i = 0; i < W; i++) c2[i] |= d2[i];
      if (dfs(k + 1)) return 1;
      }
      if (ep != epoch) { /* bounds were tightened (mode 2) */
        for (int i = 1; i <= k; i++) if (b[i] > hi[i]) return 0;
        smax = hi[k + 1] - p; ep = epoch;
      }
    }
  }
  return 0;
}
int main(int argc, char **argv) {
  if (argc < 5) { fprintf(stderr, "usage: rhoF n m q mode [lm lq]\n  mode 0: b_k/k^2<=m/q; mode 1: <m/q; mode 2: minimise below m/q, stop at lm/lq\n"); return 2; }
  n = atoi(argv[1]);
  long m = atol(argv[2]), q = atol(argv[3]);
  mode = atoi(argv[4]);
  LM = argc > 6 ? atol(argv[5]) : 0; LQ = argc > 6 ? atol(argv[6]) : 1;
  if (n < 1 || n > MAXN) return 2;
  BM = m; BQ = q;
  setU(m, q, mode == 0 ? 0 : 1);
  if (U[n] + 64 >= 64L * W) { fprintf(stderr, "range too large for W\n"); return 2; }
  b[0] = 0;
  int r = dfs(0);
  if (mode == 2) { printf("OPT n=%d value=%ld/%ld start=%ld/%ld stop=%ld/%ld nodes=%llu %s\n", n, BM, BQ, m, q, LM, LQ, nodes, r ? "STOPPED_AT_LOWER_BOUND" : "EXHAUSTED"); return 0; }
  if (r) {
    printf("SAT n=%d bound=%ld/%ld mode=%d nodes=%llu\nW", n, m, q, mode, nodes);
    for (int i = 0; i <= n; i++) printf(" %ld", b[i]);
    printf("\n");
  } else printf("UNSAT n=%d bound=%ld/%ld mode=%d nodes=%llu\n", n, m, q, mode, nodes);
  return 0;
}
