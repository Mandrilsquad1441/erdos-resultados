// cfirst.c  --  Program A for Erdos #425(ii): decide whether some r-good A in {1..n} has |A| >= FT.
//
// Usage: cfirst n r FT forced [nsplit split]
//   forced=1: additionally require n in A (valid when FT = F_r(n-1)+1, see notes).
//
// Model (see notes in the write-up):
//   s = floor(sqrt n); core S = s-smooth numbers <= n (1 included);
//   medium primes s < p <= n/2 with m_p = floor(n/p); large primes p > n/2 (always solitary).
//   A normalized set = core part K  +  for each medium prime p a pattern C_p subset of {1..m_p}
//   (A contains p*c for c in C_p), where either C_p = {1} (inactive, p alone) or |C_p|>=2 and gcd(C_p)=1,
//   and active patterns sit on the smallest medium primes with keys (max, bitmask) non-increasing.
//   |A| = (#large) + (#medium) + |K| + sum_active (|C_p|-1).  V = |K| + sum(|C_p|-1).
//   Freeness: no k-relation (disjoint X,Y, |X|=|Y|=k, prod X = prod Y) with 2<=k<=r among the
//   non-solitary elements (K and the active pattern elements).
//
// Algorithm: (1) enumerate all canonical pattern multisets (pattern elements free among themselves) as a trie;
// (2) for every ratio-set q (bits = reduced fractions a/b, 1<=b<a<=mmax), best[q] = max value; SOS gives
//     h[M] = max value of a pattern multiset with ratio set inside M;
// (3) DFS over free cores K; blocked(K) = ratios a/b equal to prod Y / prod X for disjoint k-subsets X,Y of K,
//     k <= r-1 (such a ratio in a pattern gives a (k+1)-relation).  Bound |K| + RD + h[~blocked];
// (4) at each core node with |K| + h[~blocked] >= VT, exact search of the trie with the full product test.
// v4 (r>=3): every trie node also carries f = fractions (c1*d1)/(c2*d2) (c1!=c2 in one pattern, d1!=d2 in
//     another) and (c1*c2)/(c3*c4) (four distinct elements of one pattern); such a fraction equal to
//     prod Y / prod X with |X|=|Y|=k<=r-2 gives a (k+2)-relation.  blocked2(K) = those quotients with
//     k<=r-2, h2[M] = max value with (q|f) inside M, and the bound uses min(h[~blocked], h2[~blocked2]).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef unsigned long long u64;
typedef long long ll;

static int n, r, FT, forced, nsplit = 1, split = 0;
static int s;
static int S[256], ns, posS[1024];
static int med[64], mm[64], nmed, L, npi;
static int ip = -1, fcof = 0, coreForced = 0;
static int VT;
// ratio bits
static int nR, Rnum[128], Rden[128];
static int nRs; // number of bits used in SOS (<= 27)
static u64 qmaskOf[1 << 12]; // ratio bits of a pattern mask (bit c <-> element c)

// ---------------- active set with product tables ----------------
#define MAXA 80
static int A[MAXA], na;
static ll *T[6]; static int Tn[6];
static u64 *Pb[6];
static int oldn[MAXA][6];
static inline int tb(const u64 *b, ll v) { return (int)((b[v >> 6] >> (v & 63)) & 1); }
static inline void sb(u64 *b, ll v) { b[v >> 6] |= 1ULL << (v & 63); }
static inline void cb(u64 *b, ll v) { b[v >> 6] &= ~(1ULL << (v & 63)); }
static u64 cntok = 0;
static int okx(int x) {
  cntok++;
  for (int k = 2; k <= r; k++) {
    const ll *t = T[k - 1]; int m = Tn[k - 1]; const u64 *P = Pb[k];
    for (int i = 0; i < m; i++) if (tb(P, x * t[i])) return 0;
  }
  return 1;
}
static void addx(int x) {
  for (int k = 0; k <= r; k++) oldn[na][k] = Tn[k];
  for (int k = r; k >= 2; k--) {
    const ll *t = T[k - 1]; int m = oldn[na][k - 1];
    for (int i = 0; i < m; i++) { ll v = x * t[i]; sb(Pb[k], v); if (k <= r - 1) T[k][Tn[k]++] = v; }
  }
  sb(Pb[1], x); T[1][Tn[1]++] = x;
  A[na++] = x;
}
static void delx(void) {
  na--; int x = A[na];
  for (int k = 2; k <= r; k++) {
    const ll *t = T[k - 1]; int m = oldn[na][k - 1];
    for (int i = 0; i < m; i++) cb(Pb[k], x * t[i]);
  }
  cb(Pb[1], x);
  for (int k = 0; k <= r; k++) Tn[k] = oldn[na][k];
}

// ---------------- definitional check of a full set ----------------
static int cmpll(const void *a, const void *b) { ll x = *(ll *)a, y = *(ll *)b; return x < y ? -1 : x > y; }
static int defcheck(int *B, int m) { // all r-subsets have distinct products
  if (m < r) return 1;
  ll cnt = 1; for (int i = 0; i < r; i++) cnt = cnt * (m - i) / (i + 1);
  ll *pr = malloc(sizeof(ll) * cnt); ll q = 0;
  int idx[8]; for (int i = 0; i < r; i++) idx[i] = i;
  while (1) {
    ll p = 1; for (int i = 0; i < r; i++) p *= B[idx[i]];
    pr[q++] = p;
    int i = r - 1; while (i >= 0 && idx[i] == m - r + i) i--;
    if (i < 0) break;
    idx[i]++; for (int j = i + 1; j < r; j++) idx[j] = idx[j - 1] + 1;
  }
  qsort(pr, q, sizeof(ll), cmpll);
  int ok = 1; for (ll i = 1; i < q; i++) if (pr[i] == pr[i - 1]) { ok = 0; break; }
  free(pr); return ok;
}

// ---------------- pattern trie ----------------
typedef struct { int parent, prime, mask, val, valid, submax, c0, c1; u64 q, f; } Node;
static Node *tr; static int ntr, captr;
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static int keyof(int mask) { int mx = 31 - __builtin_clz(mask); return (mx << 12) | mask; }
static int newnode(int parent, int prime, int mask, int val, u64 q, int valid) {
  if (ntr == captr) { captr = captr ? captr * 2 : 1024; tr = realloc(tr, sizeof(Node) * captr); }
  Node *d = &tr[ntr]; d->parent = parent; d->prime = prime; d->mask = mask; d->val = val; d->q = q; d->valid = valid;
  d->submax = -1; d->c0 = d->c1 = 0; d->f = 0; return ntr++;
}
// f-bits (r>=3): reduced fractions (c1*d1)/(c2*d2) for c1!=c2 in one pattern and d1!=d2 in another (different
// primes), and (c1*c2)/(c3*c4) for four distinct elements of one pattern.  If such a fraction is a quotient y/x of
// two core elements (or prod Y/prod X of disjoint 2-subsets, r=4) there is a 3-relation (4-relation).
static int fbit(ll a, ll b) { // bit of the reduced fraction max/min if it is in R, else -1
  if (a == b) return -1; if (a < b) { ll t = a; a = b; b = t; }
  ll g = a, hh = b; while (hh) { ll t = g % hh; g = hh; hh = t; } a /= g; b /= g;
  for (int j = 0; j < nR; j++) if (Rnum[j] == a && Rden[j] == b) return j;
  return -1;
}
static u64 crossbits(int A1, int B1) {
  u64 f = 0;
  for (int c1 = 1; c1 < 12; c1++) if (A1 >> c1 & 1) for (int c2 = 1; c2 < 12; c2++) if (c2 != c1 && (A1 >> c2 & 1))
    for (int d1 = 1; d1 < 12; d1++) if (B1 >> d1 & 1) for (int d2 = 1; d2 < 12; d2++) if (d2 != d1 && (B1 >> d2 & 1)) {
      int j = fbit((ll)c1 * d1, (ll)c2 * d2); if (j >= 0) f |= 1ULL << j; }
  return f;
}
static u64 withinbits(int A1) {
  u64 f = 0; int e[12], k = 0; for (int c = 1; c < 12; c++) if (A1 >> c & 1) e[k++] = c;
  for (int a = 0; a < k; a++) for (int b = 0; b < k; b++) for (int c = 0; c < k; c++) for (int d = 0; d < k; d++) {
    if (a >= b || c >= d) continue; if (a == c || a == d || b == c || b == d) continue;
    int j = fbit((ll)e[a] * e[b], (ll)e[c] * e[d]); if (j >= 0) f |= 1ULL << j; }
  return f;
}
static int pathmask[64];
// children of node are stored contiguously: we build breadth-first per node
static int pend[64][2048]; // temp
static void build(int node, int i, int prevkey) {
  // node: pattern for primes < i assigned (active); try active pattern for prime i
  int first = ntr;
  if (i < nmed) {
    int m = mm[i];
    int cnt = 0;
    for (int mask = 2; mask < (2 << m); mask += 2) {
      if (__builtin_popcount(mask) < 2) continue;
      if (keyof(mask) > prevkey) continue;
      int g = 0; for (int c = 1; c <= m; c++) if (mask >> c & 1) g = gcd(g, c);
      if (g != 1) continue;
      if (i == ip && !(mask >> fcof & 1)) continue;
      if (qmaskOf[mask] & tr[node].q) continue; // ratio clash with earlier pattern = 2-relation
      // freeness among pattern elements
      int added = 0, good = 1;
      for (int c = 1; c <= m; c++) if (mask >> c & 1) {
        int x = med[i] * c; if (!okx(x)) { good = 0; break; } addx(x); added++;
      }
      if (good) { pend[i][cnt++] = mask; }
      while (added--) delx();
    }
    // create children
    for (int t = 0; t < cnt; t++) {
      int mask = pend[i][t];
      int valid = (ip < 0) || (i >= ip);
      int id = newnode(node, i, mask, tr[node].val + __builtin_popcount(mask) - 1, tr[node].q | qmaskOf[mask], valid);
      if (r >= 3) { u64 f = tr[node].f | withinbits(mask); for (int j = 0; j < i; j++) f |= crossbits(mask, pathmask[j]); tr[id].f = f; }
    }
    int last = ntr;
    tr[node].c0 = first; tr[node].c1 = last;
    for (int c = first; c < last; c++) {
      int mask = tr[c].mask; int m2 = mm[i];
      for (int cc = 1; cc <= m2; cc++) if (mask >> cc & 1) addx(med[i] * cc);
      pathmask[i] = mask;
      build(c, i + 1, keyof(mask));
      for (int cc = 1; cc <= m2; cc++) if (mask >> cc & 1) delx();
    }
  } else { tr[node].c0 = tr[node].c1 = ntr; }
  int sm = tr[node].valid ? tr[node].val : -1;
  for (int c = tr[node].c0; c < tr[node].c1; c++) if (tr[c].submax > sm) sm = tr[c].submax;
  tr[node].submax = sm;
}

static uint8_t *h, *h2; // SOS tables: h keyed by blocked bits (k<=r-1) vs q; h2 keyed by blocked bits (k<=r-2) vs q|f
static u64 SOSMASK;

// ---------------- core search ----------------
static int RD[260];
static u64 nodes = 0, cands = 0, exnodes = 0;
static int found = 0; static int foundA[MAXA], nfound;
static u64 bb2out;
static int bhit(int x, int j, int k) {
  ll a = Rnum[j], d = Rden[j];
  const ll *t = T[k - 1]; int m = Tn[k - 1]; const u64 *P = Pb[k];
  ll lim = 1; for (int z = 0; z < k; z++) lim *= n;
  for (int i = 0; i < m; i++) {
    ll v = x * t[i];
    ll v1 = v * a; if (v1 % d == 0) { ll w = v1 / d; if (w <= lim && tb(P, w)) return 1; }
    ll v2 = v * d; if (v2 % a == 0) { ll w = v2 / a; if (w <= lim && tb(P, w)) return 1; }
  }
  return 0;
}
// returns new bits for level k<=r-1 (not in b); new bits for level k<=r-2 (not in b2) go to bb2out
static u64 blockbits2(int x, u64 b, u64 b2) {
  u64 nb = 0, nb2 = 0;
  for (int j = 0; j < nR; j++) {
    if ((b2 >> j) & 1) continue;
    int hit = 0;
    for (int k = 1; k <= r - 2 && !hit; k++) if (bhit(x, j, k)) hit = 1;
    if (hit) { nb2 |= 1ULL << j; if (!((b >> j) & 1)) nb |= 1ULL << j; continue; }
    if ((b >> j) & 1) continue;
    if (r - 1 >= 1 && bhit(x, j, r - 1)) nb |= 1ULL << j;
  }
  bb2out = nb2;
  return nb;
}
static u64 blockbits(int x, u64 b) { return blockbits2(x, b, b); }
static int exact(int node, int need) {
  exnodes++;
  if (tr[node].valid && tr[node].val >= need) return 1;
  for (int c = tr[node].c0; c < tr[node].c1; c++) {
    if (tr[c].submax < need) continue;
    if (tr[c].q & tr[0].mask /*unused*/) {}
    int i = tr[c].prime, mask = tr[c].mask;
    int added = 0, good = 1;
    for (int cc = 1; cc <= mm[i]; cc++) if (mask >> cc & 1) {
      int x = med[i] * cc; if (!okx(x)) { good = 0; break; } addx(x); added++;
    }
    int res = 0;
    if (good) res = exact(c, need);
    if (res) return 1;
    while (added--) delx();
  }
  return 0;
}
static u64 curb;
static u64 curb2;
static int exact_filtered(int node, int need, u64 b) {
  exnodes++;
  if (tr[node].valid && tr[node].val >= need) return 1;
  for (int c = tr[node].c0; c < tr[node].c1; c++) {
    if (tr[c].submax < need) continue;
    if (qmaskOf[tr[c].mask] & b) continue;
    if (tr[c].f & curb2) continue;
    int i = tr[c].prime, mask = tr[c].mask;
    int added = 0, good = 1;
    for (int cc = 1; cc <= mm[i]; cc++) if (mask >> cc & 1) {
      int x = med[i] * cc; if (!okx(x)) { good = 0; break; } addx(x); added++;
    }
    int res = 0;
    if (good) res = exact_filtered(c, need, b);
    if (res) return 1; // keep elements in A for witness
    while (added--) delx();
  }
  return 0;
}
static int kc; // core size
static int stopflag = 0;
static void report_found(void) {
  // full set: A (core+patterns) + inactive medium primes + large primes
  int B[512], m = 0;
  for (int i = 0; i < na; i++) B[m++] = A[i];
  for (int i = 0; i < nmed; i++) { // inactive medium primes: those with no element p*c in A
    int has = 0; for (int t = 0; t < na; t++) if (A[t] % med[i] == 0) has = 1;
    if (!has) B[m++] = med[i];
  }
  for (int p = n / 2 + 1; p <= n; p++) { int pr = p > 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) pr = 0; if (pr) B[m++] = p; }
  // sort
  for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) if (B[j] < B[i]) { int t = B[i]; B[i] = B[j]; B[j] = t; }
  int okd = defcheck(B, m);
  printf("FOUND n=%d r=%d size=%d defcheck=%s set:", n, r, m, okd ? "OK" : "FAIL");
  for (int i = 0; i < m; i++) printf(" %d", B[i]);
  printf("\n"); fflush(stdout);
  found = 1;
}
static int dbuf[96][256];
static inline int HB(u64 b, u64 b2) { int x = h[(~b) & SOSMASK]; if (r >= 3) { int y = h2[(~b2) & SOSMASK]; if (y < x) x = y; } return x; }
static void dfs(int *cand, int nc, u64 b, u64 b2, int depth) {
  if (stopflag) return;
  nodes++;
  int hb = HB(b, b2);
  if (kc + hb >= VT) {
    cands++;
    int na0 = na;
    curb2 = (r >= 3) ? b2 : 0;
    if (exact_filtered(0, VT - kc, b)) { report_found(); stopflag = 1; return; }
    while (na > na0) delx();
  }
  int *nc2 = dbuf[depth];
  for (int j = 0; j < nc; j++) {
    if (stopflag) break;
    if (depth == 0 && nsplit > 1 && (j % nsplit) != split) continue;
    int x = cand[j];
    int px = posS[x];
    if (kc + RD[px] + hb < VT) break;
    if (kc + 1 + RD[px + 1] + hb < VT) continue;
    u64 nb = b | blockbits2(x, b, b2); u64 nb2 = b2 | bb2out;
    int h1 = HB(nb, nb2);
    if (kc + 1 + RD[px + 1] + h1 < VT) continue;
    addx(x); kc++;
    int m = 0;
    for (int t = j + 1; t < nc; t++) if (okx(cand[t])) nc2[m++] = cand[t];
    int rd = m ? RD[posS[nc2[0]]] : 0; if (m < rd) rd = m;
    if (kc + rd + h1 >= VT) dfs(nc2, m, nb, nb2, depth + 1);
    kc--; delx();
  }
}
// Russian doll on core order S[0..ns-1] with base K0 already in A
static int rdbest, rdtarget;
static int rbuf[96][256];
static int rdfs(int *cand, int nc, int size) {
  if (size > rdbest) { rdbest = size; if (rdbest >= rdtarget) return 1; }
  int *nc2 = rbuf[size];
  for (int j = 0; j < nc; j++) {
    int x = cand[j];
    if (size + 1 + RD[posS[x] + 1] <= rdbest) break;
    if (size + (nc - j) <= rdbest) break;
    addx(x);
    int m = 0; for (int t = j + 1; t < nc; t++) if (okx(cand[t])) nc2[m++] = cand[t];
    int res = rdfs(nc2, m, size + 1);
    delx();
    if (res) { return 1; }
  }
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 5) { fprintf(stderr, "usage: cfirst n r FT forced [nsplit split]\n"); return 1; }
  n = atoi(argv[1]); r = atoi(argv[2]); FT = atoi(argv[3]); forced = atoi(argv[4]);
  if (argc > 6) { nsplit = atoi(argv[5]); split = atoi(argv[6]); }
  clock_t t0 = clock();
  s = 0; while ((s + 1) * (s + 1) <= n) s++;
  // primes
  int isp[1024] = {0}; for (int p = 2; p <= n; p++) { isp[p] = 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) isp[p] = 0; }
  npi = 0; for (int p = 2; p <= n; p++) npi += isp[p];
  L = 0; nmed = 0;
  for (int p = s + 1; p <= n; p++) if (isp[p]) { if (2 * p <= n) { med[nmed] = p; mm[nmed] = n / p; nmed++; } else L++; }
  // core
  ns = 0;
  for (int x = 1; x <= n; x++) { int m = x, sm = 1; for (int d = 2; d <= m; d++) while (m % d == 0) { if (d > s) sm = 0; m /= d; } if (sm) S[ns++] = x; }
  // forced
  int nsmooth = 0; { int m = n; for (int d = 2; d <= m; d++) while (m % d == 0) { if (d > s) nsmooth = -1; m /= d; } if (nsmooth == 0) nsmooth = 1; else nsmooth = 0; }
  if (forced && isp[n]) { printf("n prime: trivial\n"); return 0; }
  if (forced) {
    if (nsmooth) coreForced = 1;
    else { int p = 0; for (int i = 0; i < nmed; i++) if (n % med[i] == 0) { ip = i; p = med[i]; } fcof = n / p; if (ip < 0 || fcof != mm[ip]) { fprintf(stderr, "forced setup error\n"); return 1; } }
  }
  VT = FT - (L + nmed);
  // ratio bits: order by (den, num) so that small ratios come first
  int mmax = nmed ? mm[0] : 1;
  nR = 0;
  // order: by max(a) ascending then den -> SOS keeps the ones usable by most primes
  for (int a = 2; a <= mmax; a++) for (int b = 1; b < a; b++) if (gcd(a, b) == 1) { Rnum[nR] = a; Rden[nR] = b; nR++; }
  if (nR > 63) { fprintf(stderr, "too many ratio bits\n"); return 1; }
  nRs = nR < 27 ? nR : 27;
  SOSMASK = (nRs == 64) ? ~0ULL : ((1ULL << nRs) - 1);
  for (int mask = 0; mask < (1 << 12); mask++) {
    u64 q = 0;
    for (int c = 1; c < 12; c++) if (mask >> c & 1) for (int c2 = 1; c2 < c; c2++) if (mask >> c2 & 1) {
      int g = gcd(c, c2), a = c / g, b = c2 / g;
      for (int j = 0; j < nR; j++) if (Rnum[j] == a && Rden[j] == b) q |= 1ULL << j;
    }
    qmaskOf[mask] = q;
  }
  // tables
  ll lim = 1;
  for (int k = 1; k <= r; k++) { lim *= n; Pb[k] = calloc((size_t)(lim / 64 + 2), 8); }
  for (int k = 0; k < r; k++) { T[k] = malloc(sizeof(ll) * 200000); Tn[k] = 0; }
  T[0][0] = 1; Tn[0] = 1;
  printf("n=%d r=%d FT=%d forced=%d s=%d |S|=%d medium=%d large=%d VT=%d nR=%d", n, r, FT, forced, s, ns, nmed, L, VT, nR);
  if (coreForced) printf(" coreForced"); if (ip >= 0) printf(" patternForced p=%d c=%d", med[ip], fcof);
  printf("\n"); fflush(stdout);
  // build trie (with empty active set)
  ntr = 0; captr = 0; tr = NULL;
  newnode(-1, -1, 0, 0, 0, ip < 0);
  build(0, 0, 1 << 30);
  printf("trie nodes=%d maxval=%d\n", ntr, tr[0].submax); fflush(stdout);
  // SOS tables (store value+1; 0 = no valid pattern multiset)
  size_t HS = (size_t)1 << nRs;
  h = calloc(HS, 1); h2 = (r >= 3) ? calloc(HS, 1) : NULL;
  for (int i = 0; i < ntr; i++) if (tr[i].valid) {
    size_t q = tr[i].q & SOSMASK; if (tr[i].val + 1 > h[q]) h[q] = tr[i].val + 1;
    if (r >= 3) { size_t q2 = (tr[i].q | tr[i].f) & SOSMASK; if (tr[i].val + 1 > h2[q2]) h2[q2] = tr[i].val + 1; }
  }
  for (int t = 0; t < (r >= 3 ? 2 : 1); t++) {
    uint8_t *H = t ? h2 : h;
    for (int bit = 0; bit < nRs; bit++) { size_t B = (size_t)1 << bit; for (size_t M = 0; M < HS; M++) if (M & B) { if (H[M ^ B] > H[M]) H[M] = H[M ^ B]; } }
    // value = entry-1; an entry 0 (no pattern multiset at all) is treated as value 0 (still an upper bound)
    for (size_t M = 0; M < HS; M++) H[M] = H[M] ? (uint8_t)(H[M] - 1) : 0;
  }
  if (tr[0].submax < 0) { printf("NONE (no valid pattern multiset)\n"); return 0; }
  printf("SOS done t=%.1fs\n", (double)(clock() - t0) / CLOCKS_PER_SEC); fflush(stdout);
  // core order
  int order[256], no = 0;
  for (int i = ns - 1; i >= 0; i--) { if (coreForced && S[i] == n) continue; order[no++] = S[i]; }
  ns = no; for (int i = 0; i < ns; i++) { S[i] = order[i]; posS[S[i]] = i; }
  kc = 0;
  if (coreForced) { addx(n); kc = 1; }
  // Russian doll (cached by element value when the core has no forced element: RD of a suffix
  // {y in S : y <= x} does not depend on n as long as s is the same)
  RD[ns] = 0;
  char cfn[256]; sprintf(cfn, "rdcache_r%d_s%d.txt", r, s);
  static int cacheval[1024]; for (int i = 0; i < 1024; i++) cacheval[i] = -1;
  if (!coreForced) { FILE *cf = fopen(cfn, "r"); if (cf) { int x, v; while (fscanf(cf, "%d %d", &x, &v) == 2) if (x < 1024) cacheval[x] = v; fclose(cf); } }
  for (int i = ns - 1; i >= 0; i--) {
    if (!coreForced && cacheval[S[i]] >= 0) { RD[i] = cacheval[S[i]]; continue; }
    int cand[256], m = 0;
    // subsets containing S[i] from S[i..]
    if (!okx(S[i])) { RD[i] = RD[i + 1]; continue; }
    addx(S[i]);
    for (int t = i + 1; t < ns; t++) if (okx(S[t])) cand[m++] = S[t];
    rdbest = RD[i + 1] - 1; rdtarget = RD[i + 1];
    int res = rdfs(cand, m, 0);
    delx();
    RD[i] = res ? RD[i + 1] + 1 : RD[i + 1];
  }
  if (!coreForced) { FILE *cf = fopen(cfn, "w"); if (cf) { for (int i = 0; i < ns; i++) fprintf(cf, "%d %d\n", S[i], RD[i]); fclose(cf); } }
  printf("RD:"); for (int i = 0; i <= ns; i++) printf(" %d", RD[i]); printf("  t=%.1fs\n", (double)(clock() - t0) / CLOCKS_PER_SEC); fflush(stdout);
  // root candidates
  int cand[256], m = 0;
  for (int i = 0; i < ns; i++) if (okx(S[i])) cand[m++] = S[i];
  u64 b0 = 0, b02 = 0;
  if (coreForced) {
    // blocked bits of K0={n}: computed by temporarily removing n and adding with blockbits
    delx(); b0 = blockbits2(n, 0, 0); b02 = bb2out; addx(n);
  }
  if (nsplit > 1 && split != 0) {
    // root node handled by split 0 only: emulate by skipping root candidate check
  }
  // run
  {
    // for split>0 skip root's exact check by temporarily making it fail
    if (nsplit > 1 && split != 0) {
      // perform dfs loop without root check
      nodes++;
      int *nc2 = malloc(sizeof(int) * (m + 1));
      for (int j = 0; j < m && !stopflag; j++) {
        if ((j % nsplit) != split) continue;
        int x = cand[j]; int px = posS[x];
        if (kc + RD[px] + HB(b0, b02) < VT) break;
        u64 nb = b0 | blockbits2(x, b0, b02); u64 nb2 = b02 | bb2out;
        if (kc + 1 + RD[px + 1] + HB(nb, nb2) < VT) continue;
        addx(x); kc++;
        int mm2 = 0; for (int t = j + 1; t < m; t++) if (okx(cand[t])) nc2[mm2++] = cand[t];
        int rd = mm2 ? RD[posS[nc2[0]]] : 0; if (mm2 < rd) rd = mm2;
        if (kc + rd + HB(nb, nb2) >= VT) dfs(nc2, mm2, nb, nb2, 1);
        kc--; delx();
      }
    } else dfs(cand, m, b0, b02, 0);
  }
  double tt = (double)(clock() - t0) / CLOCKS_PER_SEC;
  if (!found) printf("NONE n=%d r=%d FT=%d forced=%d split=%d/%d: no r-good set of size %d\n", n, r, FT, forced, split, nsplit, FT);
  printf("stats nodes=%llu cands=%llu exnodes=%llu okcalls=%llu t=%.1fs\n", nodes, cands, exnodes, cntok, tt);
  return 0;
}
