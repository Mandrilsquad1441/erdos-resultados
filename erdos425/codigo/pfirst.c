/* pfirst.c -- Program B (independent of cfirst.c) for Erdos #425(ii).
 * Decides whether there is an r-good subset of {1..n} with at least FT elements.
 * Usage: pfirst n r FT [nsplit split]
 *
 * Search space (same mathematical reductions, different code, order and bounds):
 *   - large primes p > n/2: always present, in no relation;
 *   - medium primes s < p <= n/2 (s = isqrt n): pattern C_p = { c : p*c in A } subset of {1..n/p};
 *     either C_p = {1} (p alone, in no relation) or |C_p| >= 2 with gcd 1;
 *     active primes form a prefix of the medium primes in increasing order and the patterns are
 *     non-increasing for the total order  "larger max first, then larger sum, then larger
 *     sorted-descending element list"  (any total order refining max works, see write-up);
 *   - core K = s-smooth elements.
 * Pattern-first: depth-first over pattern multisets; at each one the maximum compatible core is computed
 * exactly by branch and bound (bound: Russian doll over the core order + number of compatible candidates).
 * Products of k-subsets (k<=r) are kept in hash tables with LIFO undo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#ifndef KBMAX
#define KBMAX 2
#endif

typedef uint64_t U;
static int N, R, FT, NSPLIT = 1, SPLIT = 0;

/* ---------- hash sets of products, one per subset size ---------- */
#define HBITS 22
#define HSIZE (1u << HBITS)
static U *htab[6];           /* 0 = empty */
static uint32_t *hlog[6]; static long hlogn[6];
static inline uint32_t hh(U v) { v ^= v >> 29; v *= 0xbf58476d1ce4e5b9ULL; v ^= v >> 32; return (uint32_t)v & (HSIZE - 1); }
static inline int hhas(int k, U v) { uint32_t i = hh(v); while (htab[k][i]) { if (htab[k][i] == v) return 1; i = (i + 1) & (HSIZE - 1); } return 0; }
static inline void hput(int k, U v) { uint32_t i = hh(v); while (htab[k][i]) i = (i + 1) & (HSIZE - 1); htab[k][i] = v; hlog[k][hlogn[k]++] = i; }
/* lists of subset products, by size */
static U *lst[6]; static long lstn[6];
static int elems[128], nel;
static long mark[128][6], markl[128][6];

static int can_add(U x) {
  for (int k = 1; k < R; k++) {           /* x times a k-subset product equal to a (k+1)-subset product? */
    U *L = lst[k]; long m = lstn[k];
    for (long i = 0; i < m; i++) if (hhas(k + 1, x * L[i])) return 0;
  }
  return 1;
}
static void push(U x) {
  for (int k = 1; k <= R; k++) { mark[nel][k] = hlogn[k]; markl[nel][k] = lstn[k]; }
  /* new (k+1)-products: x * (k-subset products), computed from the old lists */
  for (int k = R - 1; k >= 1; k--) {
    long m = markl[nel][k];
    for (long i = 0; i < m; i++) { U v = x * lst[k][i]; hput(k + 1, v); if (k + 1 < R) lst[k + 1][lstn[k + 1]++] = v; }
  }
  hput(1, x); lst[1][lstn[1]++] = x;
  elems[nel++] = (int)x;
}
static void pop(void) {
  nel--;
  for (int k = 1; k <= R; k++) {
    while (hlogn[k] > mark[nel][k]) { hlogn[k]--; htab[k][hlog[k][hlogn[k]]] = 0; }
    lstn[k] = markl[nel][k];
  }
}

/* ---------- problem data ---------- */
static int sq, core[256], ncore, cpos[2048];
static int mp[64], mcap[64], nm, nlarge;
static int VT;
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static int isprime(int p) { if (p < 2) return 0; for (int d = 2; d * d <= p; d++) if (p % d == 0) return 0; return 1; }

/* pattern order: return >0 if a > b */
static int pcmp(int a, int b) {
  int ma = 31 - __builtin_clz(a), mb = 31 - __builtin_clz(b);
  if (ma != mb) return ma > mb ? 1 : -1;
  int sa = 0, sb = 0; for (int c = 0; c < 31; c++) { if (a >> c & 1) sa += c; if (b >> c & 1) sb += c; }
  if (sa != sb) return sa > sb ? 1 : -1;
  for (int c = 30; c >= 0; c--) { int x = a >> c & 1, y = b >> c & 1; if (x != y) return x > y ? 1 : -1; }
  return 0;
}

/* ---------- ratio bits (B's own indexing: by a+b, then a) ---------- */
static int nrb, ra[128], rb[128], nsos; static U SOSM;
static int ridx[32][32];
static U patq[1 << 13];
static uint8_t *gtab;            /* g[M] = 1 + max core size with blocked set inside M (0 = none) */
static long long enumnodes = 0;
static int KB;                   /* subset sizes used for blocked bits: k <= KB */
static U newblocked(U x, U have) {
  U nb = 0;
  for (int j = 0; j < nrb; j++) {
    if (have >> j & 1) continue;
    U a = ra[j], b = rb[j]; int hit = 0;
    for (int k = 1; k <= KB && !hit; k++) {
      long m = (k == 1) ? 1 : lstn[k - 1];
      for (long i = 0; i < m; i++) {
        U w = x * ((k == 1) ? 1 : lst[k - 1][i]);
        U p1 = w * a; if (p1 % b == 0 && hhas(k, p1 / b)) { hit = 1; break; }
        U p2 = w * b; if (p2 % a == 0 && hhas(k, p2 / a)) { hit = 1; break; }
      }
    }
    if (hit) nb |= (U)1 << j;
  }
  return nb;
}
static int CMIN = 0;              /* cores smaller than CMIN can never reach the target */
static int rdoll[260];
static void coreenum(int start, U blk, int size) {
  enumnodes++;
  U key = blk & SOSM;
  if (size >= CMIN && gtab[key] < size + 1) gtab[key] = (uint8_t)(size + 1);
  for (int i = start; i < ncore; i++) {
    U x = (U)core[i];
    if (size + rdoll[i] < CMIN) break;       /* rdoll[i] = max free subset of core[i..] */
    if (!can_add(x)) continue;
    U nb = blk | newblocked(x, blk);
    push(x);
    coreenum(i + 1, nb, size + 1);
    pop();
  }
}
/* ---------- core branch and bound ---------- */
static long long cnodes = 0, pnodes = 0;
static int cbest, ccap; static int cbestset[128], ncbest;
static int ksize;
static void coredfs(int *cand, int nc) {
  cnodes++;
  if (ksize > cbest) { cbest = ksize; ncbest = nel; memcpy(cbestset, elems, sizeof(int) * nel); }
  if (cbest >= ccap) return;
  int *nx = malloc(sizeof(int) * (nc + 1));
  for (int j = 0; j < nc && cbest < ccap; j++) {
    int x = cand[j];
    int ub = ksize + rdoll[cpos[x]]; if (ksize + (nc - j) < ub) ub = ksize + (nc - j);
    if (ub <= cbest) break;
    push((U)x); ksize++;
    int m = 0; for (int t = j + 1; t < nc; t++) if (can_add((U)cand[t])) nx[m++] = cand[t];
    coredfs(nx, m);
    ksize--; pop();
  }
  free(nx);
}
/* max core given the current active pattern elements; returns min(max, cap) */
static int maxcore(int cap) {
  int cand[256], m = 0;
  for (int i = 0; i < ncore; i++) if (can_add((U)core[i])) cand[m++] = core[i];
  cbest = 0; ccap = cap; ksize = 0; ncbest = nel; memcpy(cbestset, elems, sizeof(int) * nel);
  coredfs(cand, m);
  return cbest;
}

/* ---------- pattern search ---------- */
static int maxfree[16]; /* largest free subset of {1..m} (standalone), for a crude pattern bound */
static int found = 0;
static void print_found(void) {
  int B[512], m = 0, has[2048] = {0};
  for (int i = 0; i < ncbest; i++) { B[m++] = cbestset[i]; }
  for (int i = 0; i < m; i++) has[B[i]] = 1;
  for (int i = 0; i < nm; i++) { int any = 0; for (int c = 1; c <= mcap[i]; c++) if (has[mp[i] * c]) any = 1; if (!any) B[m++] = mp[i]; }
  for (int p = N / 2 + 1; p <= N; p++) if (isprime(p)) B[m++] = p;
  for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) if (B[j] < B[i]) { int t = B[i]; B[i] = B[j]; B[j] = t; }
  printf("FOUND size=%d set:", m); for (int i = 0; i < m; i++) printf(" %d", B[i]); printf("\n"); fflush(stdout);
}
static U usable[16];
static int patub(int i, U q) { /* upper bound for sum(|C|-1) over primes i.. */
  if (i >= nm) return 0;
  int u = 0; for (int j = i; j < nm; j++) u += maxfree[mcap[j]] - 1;
  int v = __builtin_popcountll(usable[mcap[i]] & ~q); /* each active pattern brings >= |C|-1 new ratios */
  return u < v ? u : v;
}
static int gval(U q) { int g = gtab[(~q) & SOSM]; return g - 1; }
static void psearch(int i, int prevmask, int val, int depth, int Mparent, U q) {
  if (found) return;
  pnodes++;
  int need = VT - val;
  int ub = gval(q); if (Mparent < ub) ub = Mparent;
  int M = ub;
  if (ub >= need) {
    int cap = Mparent < need ? Mparent : need;
    M = maxcore(cap);
    if (M >= need) { print_found(); found = 1; return; }
  }
  if (i >= nm) return;
  if (val + patub(i, q) + M < VT) return;
  int m = mcap[i];
  for (int mask = 2; mask < (2 << m) && !found; mask += 2) {
    if (__builtin_popcount(mask) < 2) continue;
    if (prevmask && pcmp(mask, prevmask) > 0) continue;
    int g = 0; for (int c = 1; c <= m; c++) if (mask >> c & 1) g = gcd(g, c);
    if (g != 1) continue;
    if (patq[mask] & q) continue;               /* repeated ratio: a 2-relation */
    U nq = q | patq[mask];
    int nv = val + __builtin_popcount(mask) - 1;
    int cb = gval(nq); if (M < cb) cb = M;
    if (nv + patub(i + 1, nq) + cb < VT) continue;
    static int cnt0 = 0;
    if (depth == 0 && NSPLIT > 1) { if ((cnt0++ % NSPLIT) != SPLIT) continue; }
    int pushed = 0, ok = 1;
    for (int c = 1; c <= m; c++) if (mask >> c & 1) { U x = (U)mp[i] * c; if (!can_add(x)) { ok = 0; break; } push(x); pushed++; }
    if (ok) psearch(i + 1, mask, nv, depth + 1, M, nq);
    while (pushed--) pop();
  }
}

/* exact maximum of sum(|C|-1) over canonical pattern multisets (no core), by depth-first search */
static int pmaxval = 0;
static void patonly(int i, int prevmask, int val, U q) {
  if (val > pmaxval) pmaxval = val;
  if (i >= nm) return;
  int m = mcap[i];
  for (int mask = 2; mask < (2 << m); mask += 2) {
    if (__builtin_popcount(mask) < 2) continue;
    if (prevmask && pcmp(mask, prevmask) > 0) continue;
    int g = 0; for (int c = 1; c <= m; c++) if (mask >> c & 1) g = gcd(g, c);
    if (g != 1) continue;
    if (patq[mask] & q) continue;
    int pushed = 0, ok = 1;
    for (int c = 1; c <= m; c++) if (mask >> c & 1) { U x = (U)mp[i] * c; if (!can_add(x)) { ok = 0; break; } push(x); pushed++; }
    if (ok) patonly(i + 1, mask, val + __builtin_popcount(mask) - 1, q | patq[mask]);
    while (pushed--) pop();
  }
}
/* Russian doll over the core in the fixed order core[0..ncore-1] (no pattern elements present) */
static int rdtarget, rdhit;
static void rddfs(int *cand, int nc, int size) {
  if (size >= rdtarget) { rdhit = 1; return; }
  int *nx = malloc(sizeof(int) * (nc + 1));
  for (int j = 0; j < nc && !rdhit; j++) {
    int x = cand[j];
    if (size + 1 + rdoll[cpos[x] + 1] < rdtarget) break;
    if (size + (nc - j) < rdtarget) break;
    push((U)x);
    int m = 0; for (int t = j + 1; t < nc; t++) if (can_add((U)cand[t])) nx[m++] = cand[t];
    rddfs(nx, m, size + 1);
    pop();
  }
  free(nx);
}
static int free_subset_max(int m) { /* largest subset of {1..m} without k-relations, brute force */
  int best = 0;
  for (int mask = 1; mask < (1 << m); mask++) {
    int ok = 1, pushed = 0;
    for (int c = 1; c <= m; c++) if (mask >> (c - 1) & 1) { if (!can_add((U)c)) { ok = 0; break; } push((U)c); pushed++; }
    if (ok && pushed > best) best = pushed;
    while (pushed--) pop();
  }
  return best;
}

int main(int argc, char **argv) {
  if (argc < 4) { fprintf(stderr, "usage: pfirst n r FT [nsplit split]\n"); return 1; }
  N = atoi(argv[1]); R = atoi(argv[2]); FT = atoi(argv[3]);
  if (argc > 5) { NSPLIT = atoi(argv[4]); SPLIT = atoi(argv[5]); }
  clock_t t0 = clock();
  for (int k = 1; k <= R; k++) { htab[k] = calloc(HSIZE, sizeof(U)); hlog[k] = malloc(sizeof(uint32_t) * HSIZE); hlogn[k] = 0; lst[k] = malloc(sizeof(U) * 400000); lstn[k] = 0; }
  sq = 1; while ((sq + 1) * (sq + 1) <= N) sq++;
  nm = 0; nlarge = 0;
  for (int p = sq + 1; p <= N; p++) if (isprime(p)) { if (2 * p <= N) { mp[nm] = p; mcap[nm] = N / p; nm++; } else nlarge++; }
  ncore = 0;
  for (int x = N; x >= 1; x--) { int y = x, ok = 1; for (int p = 2; p <= y; p++) { if (y % p == 0 && p > sq) ok = 0; while (y % p == 0) y /= p; } if (ok) { cpos[x] = ncore; core[ncore++] = x; } }
  VT = FT - nlarge - nm;
  for (int m = 1; m <= 12; m++) maxfree[m] = (m <= 12) ? free_subset_max(m) : m;
  /* Russian doll */
  rdoll[ncore] = 0;
  for (int i = ncore - 1; i >= 0; i--) {
    rdtarget = rdoll[i + 1] + 1; rdhit = 0;
    int cand[256], m = 0;
    push((U)core[i]);
    for (int t = i + 1; t < ncore; t++) if (can_add((U)core[t])) cand[m++] = core[t];
    rddfs(cand, m, 1);
    pop();
    rdoll[i] = rdhit ? rdoll[i + 1] + 1 : rdoll[i + 1];
  }
  printf("pfirst n=%d r=%d FT=%d: s=%d core=%d medium=%d large=%d need V>=%d coremax=%d\n", N, R, FT, sq, ncore, nm, nlarge, VT, rdoll[0]);
  fflush(stdout);
  /* ratio bits, ordered by a+b then a */
  int mmax = nm ? mcap[0] : 1; nrb = 0;
  for (int sum = 3; sum <= 2 * mmax; sum++) for (int a = 2; a <= mmax; a++) { int b = sum - a; if (b < 1 || b >= a) continue; if (gcd(a, b) != 1) continue; ridx[a][b] = nrb; ra[nrb] = a; rb[nrb] = b; nrb++; }
  if (nrb > 64) { printf("too many bits\n"); return 1; }
  nsos = nrb < 27 ? nrb : 27; SOSM = ((U)1 << nsos) - 1;
  for (int mask = 0; mask < (1 << 13); mask++) { U q = 0; for (int c = 1; c <= 12; c++) if (mask >> c & 1) for (int d = 1; d < c; d++) if (mask >> d & 1) { int g = gcd(c, d); if (c / g <= mmax) q |= (U)1 << ridx[c / g][d / g]; } patq[mask] = q; }
  for (int m = 0; m < 16; m++) { usable[m] = 0; for (int j = 0; j < nrb; j++) if (ra[j] <= m) usable[m] |= (U)1 << j; }
  KB = R - 1 < KBMAX ? R - 1 : KBMAX;   /* default KBMAX 2; compile with -DKBMAX=3 for r = 4 */
  gtab = calloc((size_t)1 << nsos, 1);
  patonly(0, 0, 0, 0);
  CMIN = VT - pmaxval; if (CMIN < 0) CMIN = 0;
  printf("pattern-only max value %d -> cores of size < %d are useless\n", pmaxval, CMIN);
  coreenum(0, 0, 0);
  for (int bit = 0; bit < nsos; bit++) { size_t B0 = (size_t)1 << bit; for (size_t M0 = 0; M0 < ((size_t)1 << nsos); M0++) if ((M0 & B0) && gtab[M0 ^ B0] > gtab[M0]) gtab[M0] = gtab[M0 ^ B0]; }
  printf("core enumeration: %lld free cores, bits=%d (sos %d), KB=%d, t=%.1fs\n", enumnodes, nrb, nsos, KB, (double)(clock() - t0) / CLOCKS_PER_SEC);
  fflush(stdout);
  psearch(0, 0, 0, 0, 1 << 20, 0);
  if (!found) printf("NONE: no set of size %d (split %d/%d)\n", FT, SPLIT, NSPLIT);
  printf("stats patternnodes=%lld corenodes=%lld t=%.1fs\n", pnodes, cnodes, (double)(clock() - t0) / CLOCKS_PER_SEC);
  return 0;
}
