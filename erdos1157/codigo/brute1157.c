/* brute1157.c (program C): literal branch and bound, no reduction, no isomorphism.
 * Max number of r-subsets of {0..n-1} such that every k-subset contains <= s-1 of them.
 * Only symmetry used: if the answer is >= 1, some edge can be renamed to {0,...,r-1},
 * so the first edge is fixed.  usage: brute1157 r k s n */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static int r, k, s, n, ne, nk;
static uint32_t E[2000], Kset[20000];
static int *inK[2000], ninK[2000];
static int cnt[20000];
static int best = 0, cur = 0;
static long nodes = 0;

static void dfs(int i) {
  nodes++;
  if (cur > best) best = cur;
  if (i == ne) return;
  if (cur + (ne - i) <= best) return;
  /* include E[i] if allowed */
  int ok = 1;
  for (int j = 0; j < ninK[i]; j++) if (cnt[inK[i][j]] >= s - 1) { ok = 0; break; }
  if (ok) {
    for (int j = 0; j < ninK[i]; j++) cnt[inK[i][j]]++;
    cur++; dfs(i + 1); cur--;
    for (int j = 0; j < ninK[i]; j++) cnt[inK[i][j]]--;
  }
  dfs(i + 1);
}

int main(int argc, char **argv) {
  r = atoi(argv[1]); k = atoi(argv[2]); s = atoi(argv[3]); n = atoi(argv[4]);
  for (uint32_t x = 0; x < (1u << n); x++) {
    int c = __builtin_popcount(x);
    if (c == r) E[ne++] = x;
    if (c == k) Kset[nk++] = x;
  }
  /* order edges so that {0..r-1} comes first (it is the smallest mask with r bits) */
  for (int i = 0; i < ne; i++) {
    int c = 0; for (int q = 0; q < nk; q++) if ((E[i] & Kset[q]) == E[i]) c++;
    inK[i] = malloc(sizeof(int) * (c + 1)); ninK[i] = 0;
    for (int q = 0; q < nk; q++) if ((E[i] & Kset[q]) == E[i]) inK[i][ninK[i]++] = q;
  }
  /* first edge fixed: E[0] = {0..r-1} (if s >= 2 it is allowed) */
  if (s >= 2) {
    for (int j = 0; j < ninK[0]; j++) cnt[inK[0][j]]++;
    cur = 1; dfs(1);
  }
  printf("r=%d k=%d s=%d n=%d : max = %d  (nodes %ld)\n", r, k, s, n, best, nodes);
  return 0;
}
