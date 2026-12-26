/* dimB2.c -- engine B with level-dependent value ranges (same method as dimB.c)
   Level d only computes Sig on [L_d,H_d], L_{m-1}=-256, H_{m-1}=maxS+256, L_d=L_{d+1}-maxS-256, H_d=H_{d+1}+maxS+256,
   which contains every value later levels read (proof in comments of main).  Original header:
   dimB.c -- engine B (written separately from engine A) for Erdos #963, lane W12-01.
   Question: does a finite set S of distinct positive integers contain a dissociated subset of size m?
   (dissociated: all 2^|B| subset sums distinct  <=>  no relation sum c_b b = 0 with c in {-1,0,1}, c != 0)
   Method: depth-first search over subsets taken in INCREASING order. For the current subset B we keep
   the set of all signed sums  Sig(B) = { sum c_b b : c in {-1,0,1}^B }  as a plain bit array indexed by
   value + OFF, with only the range [-sum(B), sum(B)] ever written.  B u {y} (y > max B) is dissociated
   iff y is not in Sig(B): if y = sum c_b b then y - sum c_b b = 0 is a nontrivial relation, and
   conversely any nontrivial relation on B u {y} with B dissociated must use y with coefficient +-1.
   Sig(B u {y}) = Sig(B) u (Sig(B) + y) u (Sig(B) - y).
   Output: counts of dissociated subsets of each size 1..m (all of them are enumerated), and whether
   one of size m exists; a found m-subset is re-checked by listing its 2^m subset sums.
   usage: dimB m file
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long U;
static int n, m, OFF, NWORDS;
static int s[1024];
static U *lev[16];          /* lev[d] = Sig of current subset of size d */
static int sumlev[16];
static int ext_a[16], ext_z[16];
static int LL[16], HH[16];  /* word extent currently written at each level; all other words are zero */
static long long count[20];
static int chosen[16], found = 0, firstfound[16];

static inline int tst(const U *b, int v) { v += OFF; return (int)((b[v >> 6] >> (v & 63)) & 1ULL); }

/* dst = src | src<<y | src>>y on bit range covering values [-hi, hi] */
static void grow(const U *src, U *dst, int y, int hi, int lvl) {
  int lo = -hi; if (lo < LL[lvl]) lo = LL[lvl]; if (hi > HH[lvl]) hi = HH[lvl];
  int a = (OFF + lo) >> 6, z = (OFF + hi) >> 6;
  /* keep the invariant: words of dst outside [a,z] are zero */
  for (int w = ext_a[lvl]; w <= ext_z[lvl]; w++) if (w < a || w > z) dst[w] = 0;
  ext_a[lvl] = a; ext_z[lvl] = z;
  int q = y >> 6, r = y & 63;
  for (int w = a; w <= z; w++) {
    U up, dn;
    if (r == 0) { up = src[w - q]; dn = src[w + q]; }
    else {
      up = (src[w - q] << r) | (src[w - q - 1] >> (64 - r));
      dn = (src[w + q] >> r) | (src[w + q + 1] << (64 - r));
    }
    dst[w] = src[w] | up | dn;
  }
}
static void go(int d, int from) {
  for (int i = from; i < n; i++) {
    int y = s[i];
    if (tst(lev[d], y)) continue;          /* B u {y} not dissociated */
    count[d + 1]++;
    chosen[d] = y;
    if (d + 1 == m) { if (!found) { found = 1; memcpy(firstfound, chosen, sizeof(int) * m); } continue; }
    int hi = sumlev[d] + y;
    sumlev[d + 1] = hi;
    grow(lev[d], lev[d + 1], y, hi, d + 1);
    go(d + 1, i + 1);
  }
}
static int cmpi(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: dimB m file\n"); return 1; }
  m = atoi(argv[1]);
  FILE *f = fopen(argv[2], "r"); if (!f) { perror(argv[2]); return 1; }
  int x; n = 0; while (fscanf(f, "%d", &x) == 1) s[n++] = x; fclose(f);
  qsort(s, n, sizeof(int), cmpi);
  for (int i = 0; i < n; i++) { if (s[i] <= 0 || (i && s[i] == s[i - 1])) { fprintf(stderr, "bad input\n"); return 1; } }
  int maxsum = 0; for (int i = n - 1, c = 0; i >= 0 && c < m; i--, c++) maxsum += s[i];
  OFF = maxsum + 2 * s[n - 1] + 192; OFF = (OFF + 63) / 64 * 64;
  NWORDS = (2 * OFF) / 64 + 4;
  for (int d = 0; d <= m; d++) { lev[d] = calloc(NWORDS, sizeof(U)); }
  lev[0][OFF >> 6] |= 1ULL << (OFF & 63); sumlev[0] = 0;
  for (int d = 0; d <= m; d++) { ext_a[d] = OFF >> 6; ext_z[d] = OFF >> 6; }
  /* needed value ranges per level */
  LL[m - 1] = -256; HH[m - 1] = s[n - 1] + 256;
  for (int d = m - 2; d >= 0; d--) { LL[d] = LL[d + 1] - s[n - 1] - 256; HH[d] = HH[d + 1] + s[n - 1] + 256; }
  LL[m] = LL[m - 1]; HH[m] = HH[m - 1];
  int forced = argc > 3 ? atoi(argv[3]) : 0;
  if (forced) {
    /* only subsets containing 'forced': start from {forced}, search the other elements */
    int pos = -1; for (int i = 0; i < n; i++) if (s[i] == forced) pos = i;
    if (pos < 0) { fprintf(stderr, "forced element not in set\n"); return 1; }
    int maxS = s[n - 1];
    for (int i = pos; i < n - 1; i++) s[i] = s[i + 1]; n--;
    /* level 1 = {forced}; ranges unchanged (they only depend on the largest value) */
    (void)maxS;
    sumlev[1] = forced; chosen[0] = forced; count[1] = 1;
    grow(lev[0], lev[1], forced, forced, 1);
    go(1, 0);
    printf("forced %d: ", forced);
  } else go(0, 0);
  printf("n=%d max=%d m=%d counts:", n, s[n - 1], m);
  for (int j = 1; j <= m; j++) printf(" %lld", count[j]);
  printf("\n");
  if (found) {
    /* independent recheck of the witness: list its 2^m subset sums */
    int ok = 1; long long *ss = malloc(sizeof(long long) << m);
    for (int mask = 0; mask < (1 << m); mask++) { long long t = 0; for (int j = 0; j < m; j++) if (mask >> j & 1) t += firstfound[j]; ss[mask] = t; }
    for (int a = 0; a < (1 << m) && ok; a++) for (int b = a + 1; b < (1 << m); b++) if (ss[a] == ss[b]) { ok = 0; break; }
    printf("RESULT: S HAS a dissociated %d-subset%s:", m, forced ? " (containing the forced element, listed first)" : ""); for (int j = 0; j < m; j++) printf(" %d", firstfound[j]);
    printf("  (2^%d subset sums distinct: %s)\n", m, ok ? "yes" : "NO?!");
  } else if (forced) printf("RESULT: no dissociated %d-subset contains %d\n", m, forced);
  else printf("RESULT: no dissociated %d-subset (dim <= %d)\n", m, m - 1);
  return 0;
}
