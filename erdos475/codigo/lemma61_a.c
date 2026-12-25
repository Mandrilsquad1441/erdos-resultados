/* Program 1 for the p = 61 finite lemma (lane W6-03).
 * Q = nonzero squares mod 61 (30 elements), N1 = nonsquares plus {1} (31 elements).
 * Families FA = {A subset of Q : sum A = 1}, FB = {B subset of N1 : sum B = 1},
 * enumerated by meet-in-the-middle (second half grouped by its sum).
 * For partitions F_61 minus {0,1} = U_i u W_i (U_i read as hex masks over bits 2..60)
 * it computes, for every A, a set I(A) of indices i for which a walk was FOUND:
 * an ordering of A whose partial sums, except the last (= 1), are distinct and lie in U_i
 * (randomised bit-mask DFS, fixed seed, restarts; every walk is replayed by replay()).
 * Likewise J(B) with W_i. It prints the counts per (size, pattern) and every pair of keys
 * (|A|, I) x (|B|, J) with |A| + |B| <= L and I, J disjoint ("BADPAIR").
 * Failures to find a walk only make the check more conservative.
 * Usage: lemma61_a partitions_file L
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define P 61
static uint64_t FULLP = (1ULL << P) - 1;
static int Q[30], N1[31];
static int m; static uint64_t U[16], W[16];
static long NL = 3000; static int RS = 4; static int LMAX = 60;
static uint64_t rs = 0x123456789abcdefULL;
static inline uint64_t xr(void){ rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static inline uint64_t rotr(uint64_t x, int s){ /* bit v -> bit (v - s) mod P */
  if (!s) return x; return ((x >> s) | (x << (P - s))) & FULLP; }
static int el[40], t; static long nodes; static int ordw[40];
static int dfs(int d, int s, uint64_t rem, uint64_t allowed){
  if (d == t - 1) { ordw[d] = __builtin_ctzll(rem); return 1; }
  if (++nodes > NL) return 0;
  uint64_t cand = rem & rotr(allowed, s);   /* x with (s+x) in allowed */
  int c = __builtin_popcountll(cand); if (!c) return 0;
  int st = xr() % c;
  uint64_t cc = cand; for (int j = 0; j < st; j++) cc &= cc - 1;
  for (int j = 0; j < c; j++) {
    if (!cc) cc = cand;
    int x = __builtin_ctzll(cc); cc &= cc - 1;
    int ns = (s + x) % P;
    ordw[d] = x;
    if (dfs(d + 1, ns, rem & ~(1ULL << x), allowed & ~(1ULL << ns))) return 1;
    if (nodes > NL) return 0;
  }
  return 0;
}
static int replay(int tt, const int *o, uint64_t setmask, uint64_t region){
  uint64_t seen = 0, sums = 0; int s = 0;
  for (int i = 0; i < tt; i++) {
    int x = o[i]; if (!((setmask >> x) & 1) || ((seen >> x) & 1)) return 0; seen |= 1ULL << x;
    s = (s + x) % P;
    if (i < tt - 1) { if (!((region >> s) & 1) || ((sums >> s) & 1)) return 0; sums |= 1ULL << s; }
    else if (s != 1) return 0;
  }
  return seen == setmask;
}
static int try_walk(uint64_t setmask, uint64_t region){
  t = __builtin_popcountll(setmask);
  if (t - 1 > __builtin_popcountll(region)) return 0;
  NL = t >= 20 ? 30000 : 5000; RS = t >= 20 ? 10 : 6;
  for (int r = 0; r < RS; r++) { nodes = 0; if (dfs(0, 0, setmask, region)) { if (!replay(t, ordw, setmask, region)) { fprintf(stderr, "replay fail\n"); exit(5);} return 1; } }
  return 0;
}
/* stats[size][pattern] */
static long statA[40][1 << 10], statB[40][1 << 10];
static void enumerate(const int *L, int len, long stat[40][1 << 10], uint64_t *R, FILE *fails, char tag){
  int h = len / 2, h2 = len - h;
  /* group second-half subsets by sum */
  int cnt2 = 1 << h2;
  int *sum2 = malloc(sizeof(int) * cnt2);
  for (int s = 0; s < cnt2; s++) { int v = 0; for (int i = 0; i < h2; i++) if ((s >> i) & 1) v += L[h + i]; sum2[s] = v % P; }
  int *byS = malloc(sizeof(int) * cnt2), start[P + 1]; memset(start, 0, sizeof start);
  for (int s = 0; s < cnt2; s++) start[sum2[s] + 1]++;
  for (int i = 0; i < P; i++) start[i + 1] += start[i];
  int pos[P]; memcpy(pos, start, sizeof pos);
  for (int s = 0; s < cnt2; s++) byS[pos[sum2[s]]++] = s;
  long total = 0;
  for (int s1 = 0; s1 < (1 << h); s1++) {
    int v = 0; uint64_t m1 = 0;
    for (int i = 0; i < h; i++) if ((s1 >> i) & 1) { v += L[i]; m1 |= 1ULL << L[i]; }
    int need = ((1 - v) % P + P) % P;
    for (int j = start[need]; j < start[need + 1]; j++) {
      int s2 = byS[j]; uint64_t mk = m1;
      for (int i = 0; i < h2; i++) if ((s2 >> i) & 1) mk |= 1ULL << L[h + i];
      if (!mk) continue;
      total++;
      int pat = 0;
      for (int i = 0; i < m; i++) if (try_walk(mk, R[i])) pat |= 1 << i;
      stat[__builtin_popcountll(mk)][pat]++;
      if (fails && __builtin_popcountll(pat) < 2 && __builtin_popcountll(pat) < m) fprintf(fails, "%c %llx %d\n", tag, (unsigned long long)mk, pat);
    }
  }
  fprintf(stderr, "%c family size %ld\n", tag, total);
  free(sum2); free(byS);
}
int main(int argc, char **argv){
  FILE *f = fopen(argv[1], "r"); LMAX = atoi(argv[2]);
  unsigned long long x; m = 0;
  while (fscanf(f, "%llx", &x) == 1) { U[m] = x & FULLP & ~3ULL; W[m] = FULLP & ~3ULL & ~U[m]; m++; }
  int isq[P] = {0}; for (int a = 1; a < P; a++) isq[a * a % P] = 1;
  int nq = 0, nn = 0; for (int a = 1; a < P; a++) { if (isq[a]) Q[nq++] = a; else N1[nn++] = a; }
  N1[nn++] = 1;
  if (nq != 30 || nn != 31 || !isq[P - 1] || isq[2]) { fprintf(stderr, "QR facts fail\n"); return 1; }
  FILE *fl = fopen("fails.txt", "w");
  enumerate(Q, 30, statA, U, fl, 'A');
  enumerate(N1, 31, statB, W, fl, 'B');
  fclose(fl);
  for (int s = 0; s < 40; s++) for (int pt = 0; pt < (1 << m); pt++) if (statA[s][pt]) printf("A %d %d %ld\n", s, pt, statA[s][pt]);
  for (int s = 0; s < 40; s++) for (int pt = 0; pt < (1 << m); pt++) if (statB[s][pt]) printf("B %d %d %ld\n", s, pt, statB[s][pt]);
  /* check all pattern pairs intersect */
  long badpairs = 0;
  for (int sa = 0; sa < 40; sa++) for (int pa = 0; pa < (1 << m); pa++) if (statA[sa][pa])
    for (int sb = 0; sb < 40; sb++) for (int pb = 0; pb < (1 << m); pb++) if (statB[sb][pb])
      if (sa + sb <= LMAX && !(pa & pb)) { badpairs++; if (badpairs < 30) printf("BADPAIR A(size %d pat %d, n=%ld) B(size %d pat %d, n=%ld)\n", sa, pa, statA[sa][pa], sb, pb, statB[sb][pb]); }
  printf("m=%d L=%d badpairs=%ld\n", m, LMAX, badpairs);
  return 0;
}
