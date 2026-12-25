// fsk_search.c -- weighted local search for 2-colourings of [1..N] with no k-set A
// (distinct positive integers, sum(A) <= N) whose 2^k-1 nonempty subset sums all have one colour.
// After every flip it recomputes exactly, by a DFS over sets whose distinct subset sums have at
// most one value of the minority colour (bitset candidate generation at every level):
//   V = #monochromatic sets, M[x] = #mono sets with x in FS(A),
//   D1[x] = #sets whose distinct sums are all one colour except exactly one value, equal to x,
// and the same with constraint weights (Mw, D1w).  Flipping x changes V by exactly D1[x]-M[x].
// Move rule (breakout / PAWS style): flip the best x appearing in some monochromatic set if its
// weighted gain is negative (or zero, with probability pflat/1000); otherwise add 1 to the weight
// of every monochromatic set; every `smooth` increases, subtract 1 from all weights > 1.
// THE SEARCH IS NOT PART OF THE CERTIFICATE: outputs are checked by verify_direct.c and
// verify_grow.py, written separately.
// Compile: cc -O3 -march=native -DK=4 -o fsk4 fsk_search.c   (K=5 for five-sets)
// Usage: fsk4 N init.txt out.txt seed maxsec tenure pad pflat smooth
//   init.txt: 0/1 string; positions beyond its length get colour `pad` (-1 = random).
//   maxsec <= 0: report mode (prints V, total of D1, and up to 50 monochromatic sets).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#ifndef K
#define K 4
#endif
#define MAXN 4096
#define WW (MAXN/64 + 4)
static int N;
static unsigned char col[MAXN + 64];
static uint64_t Wd[2][WW];  // Wd[c] bit v set iff col[v] != c (defect w.r.t. colour c)
static long long M[MAXN + 64], D1[MAXN + 64], V;
static int curc;
// store mono sets (for focus)
#define MAXMONO 200000
static int mono[MAXMONO][K];
static int nmono;
static int elems[K];

// ---- constraint weights (hash table keyed by packed sorted k-tuple) ----
#define HB 22
#define HS (1u << HB)
static uint64_t *hkey; static int *hw; static long long nhw;
static inline uint64_t packkey(const int *e) { uint64_t k = 0; for (int i = 0; i < K; i++) k = (k << 12) | (uint64_t)e[i]; return k; }
static inline uint32_t hslot(uint64_t k) { k *= 0x9E3779B97F4A7C15ULL; return (uint32_t)(k >> (64 - HB)); }
static inline int wgt(uint64_t k) {
  if (nhw == 0) return 1;
  uint32_t h = hslot(k);
  while (hkey[h]) { if (hkey[h] == k) return hw[h]; h = (h + 1) & (HS - 1); }
  return 1;
}
static inline void addw(uint64_t k, int d) {
  uint32_t h = hslot(k);
  while (hkey[h]) { if (hkey[h] == k) { hw[h] += d; return; } h = (h + 1) & (HS - 1); }
  if (nhw > HS * 0.7) { fprintf(stderr, "hash full\n"); exit(5); }
  hkey[h] = k; hw[h] = 1 + d; nhw++;
}
static long long Mw[MAXN + 64], D1w[MAXN + 64], Vw;
static uint64_t monokey[MAXMONO];
static uint64_t rng_s;
static inline uint64_t rnd(void) { rng_s ^= rng_s << 13; rng_s ^= rng_s >> 7; rng_s ^= rng_s << 17; return rng_s; }

static inline uint64_t get64(const uint64_t *a, int off) {
  int w = off >> 6, b = off & 63;
  if (b == 0) return a[w];
  return (a[w] >> b) | (a[w + 1] << (64 - b));
}
static uint64_t *SH; static int NB, NW;  // SH[(c*NB + b)*NW + w] = 64 bits of Wd[c] from bit b+64w
static void build_bits(void) {
  memset(Wd, 0, sizeof(Wd));
  for (int v = 1; v <= N; v++) {
    if (col[v] != 0) Wd[0][v >> 6] |= 1ULL << (v & 63);
    if (col[v] != 1) Wd[1][v >> 6] |= 1ULL << (v & 63);
  }
  if (!SH) { NB = N + 2; NW = N / 64 + 2; SH = malloc(sizeof(uint64_t) * 2 * NB * NW); }
  for (int c = 0; c < 2; c++) for (int b = 0; b < NB; b++) {
    uint64_t *row = SH + ((size_t)(c * NB + b)) * NW;
    for (int w = 0; w < NW; w++) row[w] = get64(Wd[c], b + 64 * w);
  }
}

static int Qa[K + 1][1 << K], nqa[K + 1];   // sorted distinct subset sums (incl. 0) per level
static void record_mono_q(const int *Q, int nq) {
  V++;
  uint64_t key = packkey(elems); int w = wgt(key); Vw += w;
  if (nmono < MAXMONO) { for (int i = 0; i < K; i++) mono[nmono][i] = elems[i]; monokey[nmono] = key; nmono++; }
  for (int i = 1; i < nq; i++) { int v = Q[i]; M[v]++; Mw[v] += w; }
}
// merge sorted A (na) with sorted B=e+A into out; returns size; dedupe=1 removes equal values
static inline int merge_shift(const int *A, int na, int e, int *out) {
  int i = 0, t = 0, n = 0;
  while (i < na || t < na) {
    int x = i < na ? A[i] : 1 << 30, y = t < na ? A[t] + e : 1 << 30;
    if (x < y) { out[n++] = x; i++; }
    else if (y < x) { out[n++] = y; t++; }
    else { out[n++] = x; i++; t++; }
  }
  return n;
}
static void dfs(int j, int last, int sum, int ndef, int defv) {
  int r = K - j;
  int maxe = (N - sum - r * (r - 1) / 2) / r;
  int lo = last + 1;
  if (maxe < lo) return;
  const int *Q = Qa[j]; int nq = nqa[j];
  int L = maxe - lo + 1;
  int nw = (L + 63) >> 6;
  // Coincidence e+q = p (p an existing sum) only changes the defect count when p is the
  // existing defect value defv (a good p is not counted by the bitsets either).
  uint64_t spec[WW]; memset(spec, 0, nw * sizeof(uint64_t));
  if (ndef == 1) for (int b = 0; b < nq; b++) {
    int e = defv - Q[b];
    if (e >= lo && e <= maxe) { int t = e - lo; spec[t >> 6] |= 1ULL << (t & 63); }
  }
  uint64_t s1[WW], s2[WW];
  memset(s1, 0, nw * 8); memset(s2, 0, nw * 8);
  uint64_t lastmask = (L & 63) ? ((1ULL << (L & 63)) - 1) : ~0ULL;
  int alive = 1;
  for (int a = 0; a < nq && alive; a++) {
    int s = Q[a];
    uint64_t any = 0;
    const uint64_t *row = SH + ((size_t)(curc * NB + lo + s)) * NW;
    for (int w = 0; w < nw; w++) {
      uint64_t x = row[w];
      s2[w] |= s1[w] & x; s1[w] |= x;
      uint64_t al = (ndef == 0 ? ~s2[w] : ~s1[w]) & ~spec[w];
      if (w == nw - 1) al &= lastmask;
      any |= al;
    }
    if (!any) alive = 0;
  }
  int *Qn = Qa[j + 1];
  if (alive) for (int w = 0; w < nw; w++) {
    uint64_t good = (ndef == 0) ? ~s2[w] : ~s1[w];
    good &= ~spec[w];
    if (w == nw - 1) good &= lastmask;
    while (good) {
      int t = __builtin_ctzll(good); good &= good - 1;
      int e = lo + 64 * w + t;
      int nd = ndef, dv = defv;
      if ((s1[w] >> t) & 1) {
        nd = 1;
        for (int a = 0; a < nq; a++) { int v = e + Q[a]; if (col[v] != curc) { dv = v; break; } }
      }
      elems[j] = e;
      if (j == K - 1) {
        if (nd == 0) { int n2 = merge_shift(Q, nq, e, Qn); record_mono_q(Qn, n2); }
        else { D1[dv]++; D1w[dv] += wgt(packkey(elems)); }
      } else {
        nqa[j + 1] = merge_shift(Q, nq, e, Qn);
        dfs(j + 1, e, sum + e, nd, dv);
      }
    }
  }
  // special e: some e+q coincides with an existing sum
  for (int w = 0; w < nw; w++) {
    uint64_t sp = spec[w];
    if (w == nw - 1) sp &= lastmask;
    while (sp) {
      int t = __builtin_ctzll(sp); sp &= sp - 1;
      int e = lo + 64 * w + t;
      int n2 = merge_shift(Q, nq, e, Qn);
      // new values = Qn \ Q ; count defects among them
      int nd = ndef, dv = defv, i = 0;
      for (int q = 0; q < n2 && nd <= 1; q++) {
        int v = Qn[q];
        while (i < nq && Q[i] < v) i++;
        if (i < nq && Q[i] == v) continue;
        if (col[v] != curc) { nd++; dv = v; }
      }
      if (nd > 1) continue;
      elems[j] = e;
      if (j == K - 1) {
        if (nd == 0) record_mono_q(Qn, n2); else { D1[dv]++; D1w[dv] += wgt(packkey(elems)); }
      } else { nqa[j + 1] = n2; dfs(j + 1, e, sum + e, nd, dv); }
    }
  }
}

static void compute_all(void) {
  build_bits();
  memset(M, 0, sizeof(long long) * (N + 2));
  memset(D1, 0, sizeof(long long) * (N + 2));
  memset(Mw, 0, sizeof(long long) * (N + 2));
  memset(D1w, 0, sizeof(long long) * (N + 2));
  V = 0; Vw = 0; nmono = 0;
  Qa[0][0] = 0; nqa[0] = 1;
  for (curc = 0; curc < 2; curc++) dfs(0, 0, 0, 0, 0);
}

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }

static void save(const char *fn) {
  FILE *fp = fopen(fn, "w");
  for (int v = 1; v <= N; v++) fputc('0' + col[v], fp);
  fputc('\n', fp); fclose(fp);
}

int main(int argc, char **argv) {
  if (argc < 6) { fprintf(stderr, "usage: %s N init out seed maxsec [tenure] [pad]\n", argv[0]); return 1; }
  N = atoi(argv[1]);
  const char *init = argv[2], *out = argv[3];
  rng_s = 0x9E3779B97F4A7C15ULL ^ (uint64_t)atoll(argv[4]) * 0x2545F4914F6CDD1DULL; if (!rng_s) rng_s = 1;
  for (int i = 0; i < 10; i++) rnd();
  double maxsec = atof(argv[5]);
  int tenure = argc > 6 ? atoi(argv[6]) : 10;
  int pad = argc > 7 ? atoi(argv[7]) : -1;
  FILE *fp = fopen(init, "r");
  int n0 = 0, ch;
  while (fp && (ch = fgetc(fp)) != EOF && n0 < N) if (ch == '0' || ch == '1') col[++n0] = ch - '0';
  if (fp) fclose(fp);
  for (int v = n0 + 1; v <= N; v++) col[v] = pad >= 0 ? pad : (rnd() & 1);
  fprintf(stderr, "N=%d K=%d read %d bits\n", N, K, n0);
  double t0 = now();
  compute_all();
  double t1 = now();
  fprintf(stderr, "initial V=%lld (compute %.3fs)\n", V, t1 - t0);
  if (maxsec <= 0) {  // report mode
    long long totd = 0; for (int v = 1; v <= N; v++) totd += D1[v];
    printf("N=%d V=%lld D1tot=%lld\n", N, V, totd);
    for (int i = 0; i < nmono && i < 50; i++) { printf("mono:"); for (int t = 0; t < K; t++) printf(" %d", mono[i][t]); printf("\n"); }
    return 0;
  }
  hkey = calloc(HS, sizeof(uint64_t)); hw = calloc(HS, sizeof(int));
  int pflat = argc > 8 ? atoi(argv[8]) : 150;   // per-mille probability of a flat move
  int smooth = argc > 9 ? atoi(argv[9]) : 20;   // smoothing period (weight increases)
  static long long tabu[MAXN + 64];
  long long step = 0, best = V, nincr = 0;
  static unsigned char bestcol[MAXN + 64];
  memcpy(bestcol, col, N + 1);
  int cand[MAXN + 64];
  double lastrep = 0;
  while (V > 0 && now() - t0 < maxsec) {
    step++;
    long long bd = 1LL << 60; int nc = 0;
    for (int x = 1; x <= N; x++) if (Mw[x] > 0) {
      if (tabu[x] > step) continue;
      long long d = D1w[x] - Mw[x];
      if (d < bd) { bd = d; nc = 0; }
      if (d == bd) cand[nc++] = x;
    }
    if (nc > 0 && (bd < 0 || (bd == 0 && (int)(rnd() % 1000) < pflat))) {
      int x = cand[rnd() % nc];
      col[x] ^= 1;
      tabu[x] = step + tenure;
    } else {
      // breakout: increase weights of all violated sets
      for (int i = 0; i < nmono; i++) addw(monokey[i], 1);
      nincr++;
      if (smooth > 0 && nincr % smooth == 0) {
        for (uint32_t h = 0; h < HS; h++) if (hkey[h] && hw[h] > 1) hw[h]--;
      }
    }
    compute_all();
    if (V < best) { best = V; memcpy(bestcol, col, N + 1); fprintf(stderr, "step %lld best=%lld t=%.1f\n", step, best, now() - t0); }
    if (now() - lastrep > 30) { lastrep = now(); fprintf(stderr, "step %lld V=%lld Vw=%lld best=%lld nhw=%lld incr=%lld t=%.1f\n", step, V, Vw, best, nhw, nincr, now() - t0); }
  }
  memcpy(col, bestcol, N + 1);
  compute_all();
  fprintf(stderr, "done steps=%lld best=%lld V=%lld time=%.1f\n", step, best, V, now() - t0);
  save(out);
  printf("%lld\n", V);
  return V == 0 ? 0 : 2;
}
