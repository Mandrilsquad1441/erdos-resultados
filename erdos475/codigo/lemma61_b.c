/* Independent checker (program 2) for the p = 61 finite lemma (lane W6-03).
 * Q = squares, N1 = nonsquares u {1}, computed here by Euler's criterion.
 * Enumerates ALL subsets of Q (2^30) and of N1 (2^31) by Gray code with a running
 * sum mod 61; for each subset with sum 1, and each partition i (U_i from file,
 * W_i = F_61 \ ({0,1} u U_i)), looks for an ordering whose interior partial sums are
 * distinct and lie in U_i (subsets of Q) or W_i (subsets of N1); the last partial
 * sum is then 1. Search: iterative backtracking over a random priority order,
 * restarts. Every walk found is replayed by a separate routine.
 * Then checks: for all A-keys (|A|, I) and B-keys (|B|, J) with |A|+|B| <= L, I & J != 0.
 * Usage: lemma61_b partitions_file L [minsize]
 * With minsize, only subsets with at least minsize elements are searched and recorded
 * (used for a second pass on the largest subsets). When a walk would have to use every
 * element of the region (|X| - 1 = |R|), the search effort is raised (200 restarts).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define P 61
static int MINSIZE = 0;
static int m; static char inU[16][P], inW[16][P];
static uint64_t st = 0xD1B54A32D192ED03ULL;
static uint64_t rnd(void){ st ^= st >> 12; st ^= st << 25; st ^= st >> 27; return st * 0x2545F4914F6CDD1DULL; }
static int el[40], ne, pri[40], seq[40];
static int search(const char *reg, long limit){
  int pos[40], sums[40]; char usedE[40] = {0}, usedS[P] = {0};
  long nodes = 0; int d = 0; pos[0] = 0;
  if (ne == 1) { seq[0] = 0; return 1; }
  for (;;) {
    if (d == ne - 1) { for (int i = 0; i < ne; i++) if (!usedE[i]) { seq[d] = i; break; } return 1; }
    int prev = d ? sums[d - 1] : 0, found = 0;
    while (pos[d] < ne) {
      int i = pri[pos[d]++];
      if (usedE[i]) continue;
      int s = (prev + el[i]) % P;
      if (!reg[s] || usedS[s]) continue;
      seq[d] = i; sums[d] = s; usedE[i] = 1; usedS[s] = 1; found = 1; break;
    }
    if (found) { if (++nodes > limit) return 0; d++; pos[d] = 0; }
    else { if (d == 0) return 0; d--; usedE[seq[d]] = 0; usedS[sums[d]] = 0; }
  }
}
static int replay(const char *reg){
  char seenE[40] = {0}, seenS[P] = {0}; int s = 0;
  for (int k = 0; k < ne; k++) {
    int i = seq[k]; if (i < 0 || i >= ne || seenE[i]) return 0; seenE[i] = 1;
    s = (s + el[i]) % P;
    if (k < ne - 1) { if (!reg[s] || seenS[s] || s == 0 || s == 1) return 0; seenS[s] = 1; }
    else if (s != 1) return 0;
  }
  return 1;
}
static int find(const char *reg){
  int room = 0; for (int v = 0; v < P; v++) room += reg[v];
  if (ne - 1 > room) return 0;
  int R = ne >= 20 ? 12 : 6; long lim = ne >= 20 ? 20000 : 4000;
  if (ne - 1 == room) { R = 200; lim = 2000000; }
  for (int r = 0; r < R; r++) {
    for (int i = 0; i < ne; i++) pri[i] = i;
    for (int i = ne - 1; i > 0; i--) { int j = rnd() % (i + 1); int t = pri[i]; pri[i] = pri[j]; pri[j] = t; }
    if (search(reg, lim)) { if (!replay(reg)) { fprintf(stderr, "REPLAY FAILURE\n"); exit(7); } return 1; }
  }
  return 0;
}
static long keyA[40][1 << 10], keyB[40][1 << 10];
static void run(const int *L, int len, long key[40][1 << 10], char tag){
  uint64_t g = 0; int sum = 0; long fam = 0;
  for (uint64_t c = 1; c < (1ULL << len); c++) {
    int b = __builtin_ctzll(c);            /* Gray code: flip bit b */
    g ^= 1ULL << b;
    if ((g >> b) & 1) sum += L[b]; else sum -= L[b];
    sum %= P; if (sum < 0) sum += P;
    if (sum != 1) continue;
    fam++;
    if (__builtin_popcountll(g) < MINSIZE) continue;
    ne = 0; for (int i = 0; i < len; i++) if ((g >> i) & 1) el[ne++] = L[i];
    int pat = 0;
    for (int i = 0; i < m; i++) if (find(tag == 'A' ? inU[i] : inW[i])) pat |= 1 << i;
    key[ne][pat]++;
  }
  printf("family %c size %ld\n", tag, fam);
}
int main(int argc, char **argv){
  FILE *f = fopen(argv[1], "r"); int Lmax = atoi(argv[2]); if (argc > 3) MINSIZE = atoi(argv[3]); unsigned long long x; m = 0;
  while (fscanf(f, "%llx", &x) == 1) {
    for (int v = 0; v < P; v++) { int u = (v >= 2) && ((x >> v) & 1); inU[m][v] = u; inW[m][v] = (v >= 2) && !u; }
    m++;
  }
  int Q[30], N1[31], nq = 0, nn = 0;
  for (int a = 1; a < P; a++) { long r = 1; for (int e = 0; e < (P - 1) / 2; e++) r = r * a % P; if (r == 1) Q[nq++] = a; else N1[nn++] = a; }
  N1[nn++] = 1;
  if (nq != 30 || nn != 31) { fprintf(stderr, "QR\n"); return 1; }
  run(Q, 30, keyA, 'A'); run(N1, 31, keyB, 'B');
  long bad = 0;
  for (int a = 0; a < 40; a++) for (int pa = 0; pa < (1 << m); pa++) if (keyA[a][pa])
    for (int b = 0; b < 40; b++) for (int pb = 0; pb < (1 << m); pb++) if (keyB[b][pb] && a + b <= Lmax && !(pa & pb)) {
      bad++; if (bad <= 40) printf("VIOLATION A(size %d, pattern %d, count %ld) B(size %d, pattern %d, count %ld)\n", a, pa, keyA[a][pa], b, pb, keyB[b][pb]);
    }
  for (int a = 0; a < 40; a++) for (int pa = 0; pa < (1 << m); pa++) if (keyA[a][pa]) printf("KA %d %d %ld\n", a, pa, keyA[a][pa]);
  for (int b = 0; b < 40; b++) for (int pb = 0; pb < (1 << m); pb++) if (keyB[b][pb]) printf("KB %d %d %ld\n", b, pb, keyB[b][pb]);
  printf("m=%d L=%d violations=%ld\n", m, Lmax, bad);
  return 0;
}
