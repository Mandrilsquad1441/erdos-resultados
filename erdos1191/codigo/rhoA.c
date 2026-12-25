/* rhoA.c -- decide whether a Golomb ruler 0=b_0<b_1<...<b_n exists with b_k <= U_k,
   where U_k = floor(m k^2/q)        (mode 0:  b_k/k^2 <= m/q)
      or U_k = ceil(m k^2/q) - 1     (mode 1:  b_k/k^2 <  m/q).
   Exhaustive depth-first search, b_k tried in increasing order.
   Pruning. (P1) is Lemma 3 of the write-up. (P2) is optional and is NOT used for the certificates:
   they were run with TMAX=0, which disables it, so that the tree equals the one of rhoF.c.
     (P1) b_j >= b_k + (j-k)(j-k+1)/2 ... static cap hi_k;
     (P2) window bound: for the m gaps after b_k and 1<=T<=min(m,TMAX),
          (U_{k+m}-b_k) * T(T+1)/2 >= sum of the N smallest unused differences,
          N = T*m - T(T-1)/2.
   Usage: rhoA n m q mode [TMAX]   -> prints SAT + witness or UNSAT, and node count. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 64
#define MAXW 128
static int n, TMAX = 3;
static long U[MAXN + 1], hi[MAXN + 1], b[MAXN + 1];
static uint64_t used[MAXW];
static unsigned long long nodes;
static long P[MAXN * MAXN + 2];
static int NN[MAXN + 1][MAXN + 1]; /* NN[m][T] */
static long TT[MAXN + 1];

static inline int isused(long d) { return (used[d >> 6] >> (d & 63)) & 1; }

static int look(int k) {
  int rem = n - k;
  int T0 = rem < TMAX ? rem : TMAX;
  int need = NN[rem][T0];
  long R = U[n] - b[k];
  /* collect prefix sums of the smallest unused differences in [1,R] */
  int cnt = 0;
  long s = 0;
  long W = R >> 6;
  for (long w = 0; w <= W && cnt < need; w++) {
    uint64_t x = ~used[w];
    if (w == 0) x &= ~1ULL;
    while (x && cnt < need) {
      long d = (w << 6) + __builtin_ctzll(x);
      x &= x - 1;
      if (d > R) { w = W + 1; break; }
      s += d;
      P[++cnt] = s;
    }
  }
  for (int m = 1; m <= rem; m++) {
    long room = U[k + m] - b[k];
    int Tm = m < TMAX ? m : TMAX;
    for (int T = 1; T <= Tm; T++) {
      int N = NN[m][T];
      if (N > cnt) return 0;           /* not enough unused differences <= R */
      if (room * TT[T] < P[N]) return 0;
    }
  }
  return 1;
}

static int dfs(int k) {
  long lo = b[k - 1] + 1, h = hi[k];
  for (long x = lo; x <= h; x++) {
    int ok = 1;
    for (int i = k - 1; i >= 0; i--)
      if (isused(x - b[i])) { ok = 0; break; }
    if (!ok) continue;
    nodes++;
    b[k] = x;
    if (k == n) return 1;
    for (int i = 0; i < k; i++) { long d = x - b[i]; used[d >> 6] |= 1ULL << (d & 63); }
    if ((TMAX == 0 || look(k)) && dfs(k + 1)) return 1;
    for (int i = 0; i < k; i++) { long d = x - b[i]; used[d >> 6] &= ~(1ULL << (d & 63)); }
  }
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 5) { fprintf(stderr, "usage: rhoA n m q mode [TMAX]\n"); return 2; }
  n = atoi(argv[1]);
  long m = atol(argv[2]), q = atol(argv[3]);
  int mode = atoi(argv[4]);
  if (argc > 5) TMAX = atoi(argv[5]);
  if (n < 1 || n > MAXN) return 2;
  for (long k = 1; k <= n; k++) {
    long num = m * k * k;
    U[k] = mode == 0 ? num / q : (num + q - 1) / q - 1;
  }
  if (U[n] / 64 + 1 >= MAXW) { fprintf(stderr, "range too large\n"); return 2; }
  for (int k = 1; k <= n; k++) {
    long v = U[k];
    for (int j = k; j <= n; j++) { long t = U[j] - (long)(j - k) * (j - k + 1) / 2; if (t < v) v = t; }
    hi[k] = v;
  }
  for (int mm = 1; mm <= n; mm++)
    for (int T = 1; T <= mm; T++) NN[mm][T] = T * mm - T * (T - 1) / 2;
  for (int T = 1; T <= n; T++) TT[T] = (long)T * (T + 1) / 2;
  b[0] = 0;
  int r = dfs(1);
  if (r) {
    printf("SAT n=%d bound=%ld/%ld mode=%d nodes=%llu\nW", n, m, q, mode, nodes);
    for (int i = 0; i <= n; i++) printf(" %ld", b[i]);
    printf("\n");
  } else printf("UNSAT n=%d bound=%ld/%ld mode=%d nodes=%llu\n", n, m, q, mode, nodes);
  return 0;
}
