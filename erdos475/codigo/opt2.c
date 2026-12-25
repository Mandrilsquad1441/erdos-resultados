/* Exact small-subset optimizer for p=61 partitions (lane W6-03, experimental).
 * For every A subset Q (sum 1) and B subset N u {1} (sum 1) with size <= SMALL, all
 * orderings are enumerated and the distinct interior-sum masks stored. A succeeds in
 * partition i iff some mask is inside U_i (B: inside W_i). Simulated annealing on
 * single-residue flips, keeping LO <= |U_i| <= HI, minimizing #subsets with <2 successes.
 * Usage: opt2 m SMALL iters seed LO HI init_file
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#define P 61
static const uint64_t INTER = ((1ULL << P) - 1) & ~3ULL;
static uint64_t rs;
static inline uint64_t xr(void){ rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static int ns; static int *off, *cntm; static char *typ; static uint64_t *masks; static long nm = 0, cap = 50000000;
static uint64_t tmpm[100000]; static int ntmp;
static int el[10], t;
static void perm(int d, int s, uint64_t used, uint64_t im){
  if (d == t - 1) { int last = -1; for (int i = 0; i < t; i++) if (!((used >> i) & 1)) last = i; (void)last;
    for (int q = 0; q < ntmp; q++) if (tmpm[q] == im) return; tmpm[ntmp++] = im; return; }
  for (int i = 0; i < t; i++) if (!((used >> i) & 1)) { int s2 = (s + el[i]) % P; if (s2 == 0 || s2 == 1) continue; if ((im >> s2) & 1) continue;
    perm(d + 1, s2, used | (1ULL << i), im | (1ULL << s2)); }
}
static void collect(const int *L, int len, int small, char tg){
  for (uint64_t s = 1; s < (1ULL << len); s++) { int pc = __builtin_popcountll(s); if (pc > small) continue;
    int v = 0; t = 0; for (int i = 0; i < len; i++) if ((s >> i) & 1) { v += L[i]; el[t++] = L[i]; }
    if (v % P != 1) continue;
    ntmp = 0; perm(0, 0, 0, 0);
    /* keep minimal masks only */
    off[ns] = nm; int c = 0;
    for (int a = 0; a < ntmp; a++) { int dom = 0; for (int b = 0; b < ntmp; b++) if (b != a && (tmpm[b] & ~tmpm[a]) == 0 && (tmpm[b] != tmpm[a])) { dom = 1; break; }
      if (!dom) { masks[nm++] = tmpm[a]; c++; } }
    cntm[ns] = c; typ[ns] = tg; ns++;
  }
}
static int m, NEED = 2; static uint64_t U[16];
static inline int ok(int h, int i){ uint64_t R = typ[h] ? (INTER & ~U[i]) : U[i]; for (int q = 0; q < cntm[h]; q++) if ((masks[off[h] + q] & ~R) == 0) return 1; return 0; }
int main(int argc, char **argv){
  m = atoi(argv[1]); int SMALL = atoi(argv[2]); long iters = atol(argv[3]); rs = strtoull(argv[4], 0, 10) * 0x9E3779B97F4A7C15ULL + 7; int LO = atoi(argv[5]), HI = atoi(argv[6]); if (argc > 8) NEED = atoi(argv[8]);
  int isq[P] = {0}; for (int a = 1; a < P; a++) isq[a * a % P] = 1;
  int Q[30], N1[31], nq = 0, nn = 0; for (int a = 1; a < P; a++) { if (isq[a]) Q[nq++] = a; else N1[nn++] = a; } N1[nn++] = 1;
  off = malloc(sizeof(int) * 400000); cntm = malloc(sizeof(int) * 400000); typ = malloc(400000); masks = malloc(sizeof(uint64_t) * cap);
  collect(Q, 30, SMALL, 0); collect(N1, 31, SMALL, 1);
  fprintf(stderr, "small subsets %d masks %ld\n", ns, nm);
  FILE *f = fopen(argv[7], "r"); for (int i = 0; i < m; i++) { unsigned long long x; if (fscanf(f, "%llx", &x) != 1) { x = 0; for (int v = 2; v < P; v++) if (xr() & 1) x |= 1ULL << v; } U[i] = x & INTER; } fclose(f);
  unsigned char *sc = malloc((size_t)ns * 16);
  long obj = 0; for (int h = 0; h < ns; h++) { int c = 0; for (int i = 0; i < m; i++) { sc[(size_t)h * 16 + i] = ok(h, i); c += sc[(size_t)h * 16 + i]; } obj += c < NEED; }
  fprintf(stderr, "init obj %ld\n", obj);
  long best = obj; uint64_t bestU[16]; memcpy(bestU, U, sizeof U);
  unsigned char *nc = malloc(ns);
  double T0 = 2.0;
  for (long it = 0; it < iters && best > 0; it++) {
    int i = xr() % m, v = 2 + xr() % (P - 2);
    uint64_t old = U[i]; U[i] ^= 1ULL << v; int sz = __builtin_popcountll(U[i]);
    if (sz < LO || sz > HI) { U[i] = old; continue; }
    long nobj = 0;
    for (int h = 0; h < ns; h++) { nc[h] = ok(h, i); int c = nc[h]; for (int j = 0; j < m; j++) if (j != i) c += sc[(size_t)h * 16 + j]; nobj += c < NEED; }
    double T = T0 * (1.0 - (double)it / iters) + 0.01;
    if (nobj <= obj || (double)(xr() % 1000000) / 1e6 < exp(-(nobj - obj) / T)) {
      obj = nobj; for (int h = 0; h < ns; h++) sc[(size_t)h * 16 + i] = nc[h];
      if (obj < best) { best = obj; memcpy(bestU, U, sizeof U); fprintf(stderr, "it %ld best %ld\n", it, best);
        FILE *g = fopen("best2.txt", "w"); for (int j = 0; j < m; j++) fprintf(g, "%llx\n", (unsigned long long)bestU[j]); fclose(g); }
    } else U[i] = old;
  }
  FILE *g = fopen("best2.txt", "w"); for (int j = 0; j < m; j++) fprintf(g, "%llx\n", (unsigned long long)bestU[j]); fclose(g);
  printf("best %ld\n", best); for (int j = 0; j < m; j++) printf("%llx %d\n", (unsigned long long)bestU[j], __builtin_popcountll(bestU[j]));
}
