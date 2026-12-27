// Independent verifier for the Erdos #628 (Erdos-Lovasz Tihany) circulant certificates.
// Written by the coordinator, without reading elt1.c or eltv.c.
// Input on stdin: lines "n S k w [a:HEX ...]" for one fixed n (argv[1]).
// For each line: recompute omega exactly; check chi = k exactly (explicit k-colouring
// found and checked, plus an exhaustive proof that k-1 colours do not suffice);
// if w < k and k >= 3, check that every a = 2..floor((k+1)/2) has a set A with
// G[A] not (a-1)-colourable and G-A not (k-a)-colourable. Finally check that
// every nonempty S is covered up to multiplication by units.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

typedef uint64_t u64;
static int n, h;
static u64 adj[64], FULL;

static int cd(int x) { x %= n; if (x < 0) x += n; return x < n - x ? x : n - x; }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static void build(unsigned long S) {
  memset(adj, 0, sizeof adj);
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
    int d = cd(i - j); if ((S >> (d - 1)) & 1) adj[i] |= 1ULL << j; }
}
static unsigned long mulS(unsigned long S, int u) {
  unsigned long T = 0;
  for (int d = 1; d <= h; d++) if ((S >> (d - 1)) & 1) T |= 1UL << (cd((long)u * d % n) - 1);
  return T;
}
static inline int pc(u64 x) { return __builtin_popcountll(x); }
static inline int lo(u64 x) { return __builtin_ctzll(x); }

// ---------- maximum clique in the graph with adjacency g[] restricted to P ----------
static u64 *G_; static int best_;
static void mc(u64 R, int rs, u64 P) {
  if (!P) { if (rs > best_) best_ = rs; return; }
  // greedy colouring bound, vertices in order
  int order[64], col[64], m = 0, c = 0; u64 U = P;
  while (U) { c++; u64 Q = U;
    while (Q) { int v = lo(Q); Q &= ~(1ULL << v); Q &= ~G_[v]; U &= ~(1ULL << v); order[m] = v; col[m] = c; m++; } }
  for (int i = m - 1; i >= 0; i--) {
    if (rs + col[i] <= best_) return;
    int v = order[i];
    mc(R | (1ULL << v), rs + 1, P & G_[v]);
    P &= ~(1ULL << v);
  }
}
static int maxclique(u64 *g, u64 P) { G_ = g; best_ = 0; mc(0, 0, P); return best_; }
static u64 cadj[64]; // complement adjacency
static int alpha(u64 M) { return maxclique(cadj, M); }
static int omega(u64 M) { return maxclique(adj, M); }

// ---------- DSATUR exact search with node budget ----------
static long nodes, budget;
static int dcol[64];
static int ds_rec(u64 U, int used, int c, u64 *forb) {
  if (!U) return 1;
  if (++nodes > budget) return -1;
  int bv = -1, bs = -1, bd = -1; u64 T = U;
  while (T) { int v = lo(T); T &= T - 1;
    int s = pc(forb[v]), d = pc(adj[v] & U);
    if (s > bs || (s == bs && d > bd)) { bv = v; bs = s; bd = d; } }
  int v = bv; int lim = used < c ? used + 1 : c;
  for (int col = 0; col < lim; col++) {
    if ((forb[v] >> col) & 1) continue;
    u64 nb = adj[v] & U, save[64]; int cnt = 0, vs[64];
    u64 q = nb; while (q) { int w = lo(q); q &= q - 1; vs[cnt] = w; save[cnt] = forb[w]; cnt++; forb[w] |= 1ULL << col; }
    dcol[v] = col;
    int r = ds_rec(U & ~(1ULL << v), col == used ? used + 1 : used, c, forb);
    for (int i = 0; i < cnt; i++) forb[vs[i]] = save[i];
    if (r != 0) return r;
  }
  return 0;
}
static int dsatur(u64 M, int c, long bud) {
  u64 forb[64]; memset(forb, 0, sizeof forb); nodes = 0; budget = bud;
  return ds_rec(M, 0, c, forb);
}

// ---------- Lawler-type exact recursion with memo ----------
#define HB 22
static u64 *hk; static unsigned char *hv; static unsigned *hg; static unsigned gen = 1;
static int memo_get(u64 key) { u64 i = (key * 0x9E3779B97F4A7C15ULL) >> (64 - HB);
  while (hg[i] == gen) { if (hk[i] == key) return hv[i]; i = (i + 1) & ((1 << HB) - 1); } return -1; }
static long memo_n;
static void memo_put(u64 key, int val) { if (memo_n > (1 << HB) / 2) return; u64 i = (key * 0x9E3779B97F4A7C15ULL) >> (64 - HB);
  while (hg[i] == gen) { if (hk[i] == key) { hv[i] = val; return; } i = (i + 1) & ((1 << HB) - 1); }
  hg[i] = gen; hk[i] = key; hv[i] = val; memo_n++; }
static int indep(u64 M) { u64 T = M; while (T) { int v = lo(T); T &= T - 1; if (adj[v] & M) return 0; } return 1; }
static u64 bpA, bpB;
static int bipart(u64 M) {
  u64 seen = 0; bpA = 0; bpB = 0;
  while (M & ~seen) { int s = lo(M & ~seen); u64 A = 1ULL << s, B = 0, fr = A; seen |= A;
    int side = 0;
    while (fr) { u64 nx = 0; u64 q = fr; while (q) { int v = lo(q); q &= q - 1; nx |= adj[v] & M; }
      nx &= ~seen; if (side == 0) { B |= nx; } else { A |= nx; } seen |= nx; fr = nx; side ^= 1; }
    if (!indep(A) || !indep(B)) return 0; bpA |= A; bpB |= B; }
  return 1;
}
static int law(u64 M, int c);
static u64 cls[64]; static int ncls;
static void push(u64 X) { if (ncls < 64) cls[ncls++] = X; }
// enumerate maximal independent sets J of G[X] (Bron-Kerbosch on complement), then recurse
static int bk(u64 R, u64 P, u64 X, u64 M, int c) {
  if (!P && !X) { if (law(M & ~R, c - 1)) { push(R); return 1; } return 0; }
  if (!P) return 0;
  // pivot: vertex of P|X with most complement-neighbours in P
  u64 PX = P | X; int piv = lo(PX), pb = -1; u64 T = PX;
  while (T) { int u = lo(T); T &= T - 1; int s = pc(cadj[u] & P); if (s > pb) { pb = s; piv = u; } }
  u64 cand = P & ~cadj[piv];
  while (cand) { int v = lo(cand); cand &= cand - 1;
    if (bk(R | (1ULL << v), P & cadj[v], X & cadj[v], M, c)) return 1;
    P &= ~(1ULL << v); X |= 1ULL << v; }
  return 0;
}
static int law(u64 M, int c) {
  int m = pc(M);
  if (m == 0) return 1;
  if (c <= 0) return 0;
  if (m <= c) { u64 T = M; while (T) { int v = lo(T); T &= T - 1; push(1ULL << v); } return 1; }
  if (c == 1) { if (indep(M)) { push(M); return 1; } return 0; }
  if (c == 2) { if (bipart(M)) { if (bpA) push(bpA); if (bpB) push(bpB); return 1; } return 0; }
  u64 key = M | ((u64)c << 58);
  int g = memo_get(key); if (g >= 0) return g;
  if ((long)c * alpha(M) < m) { memo_put(key, 0); return 0; }
  int v = lo(M);
  u64 X = M & ~adj[v] & ~(1ULL << v); // candidates to join v's class
  int r = bk(1ULL << v, X, 0, M, c);
  if (!r) memo_put(key, 0);
  return r;
}

// ---------- exact colourability (decision only, no witness) ----------
// c-core: a vertex with fewer than c neighbours in M can always be coloured last,
// so G[M] is c-colourable iff G[core] is.
static u64 core(u64 M, int c) {
  for (;;) { u64 T = M, rm = 0;
    while (T) { int v = lo(T); T &= T - 1; if (pc(adj[v] & M) < c) rm |= 1ULL << v; }
    if (!rm) return M; M &= ~rm; }
}
static int law2(u64 M, int c);
static int bk2(u64 R, u64 P, u64 X, u64 M, int c) {
  if (!P && !X) return law2(M & ~R, c - 1);
  if (!P) return 0;
  u64 PX = P | X; int piv = lo(PX), pb = -1; u64 T = PX;
  while (T) { int u = lo(T); T &= T - 1; int s = pc(cadj[u] & P); if (s > pb) { pb = s; piv = u; } }
  u64 cand = P & ~cadj[piv];
  while (cand) { int v = lo(cand); cand &= cand - 1;
    if (bk2(R | (1ULL << v), P & cadj[v], X & cadj[v], M, c)) return 1;
    P &= ~(1ULL << v); X |= 1ULL << v; }
  return 0;
}
// Lawler-type recursion: some colour class may be taken maximal independent in G[M]
// and to contain any fixed vertex v; v is chosen with the fewest non-neighbours in M.
static int law2(u64 M, int c) {
  M = core(M, c);
  int m = pc(M);
  if (m == 0) return 1;
  if (c <= 0) return 0;
  if (m <= c) return 1;
  if (c == 1) return indep(M);
  if (c == 2) return bipart(M);
  u64 key = M | ((u64)c << 58);
  int g = memo_get(key); if (g >= 0) return g;
  if ((long)c * alpha(M) < m) { memo_put(key, 0); return 0; }
  int v = -1, bd = -1; u64 T = M;
  while (T) { int u = lo(T); T &= T - 1; int d = pc(adj[u] & M); if (d > bd) { bd = d; v = u; } }
  u64 X = M & ~adj[v] & ~(1ULL << v);
  int r = bk2(1ULL << v, X, 0, M, c);
  memo_put(key, r);
  return r;
}
static long n_ds, n_ds2, n_law, n_pos_law, n_pos_int, n_pos_tabu;
// Tabu search for a proper k-colouring (TabuCol). Only a fast way to find a witness;
// the caller checks the colouring edge by edge. Deterministic xorshift seed.
static unsigned long long rs_ = 88172645463325252ULL;
static unsigned long long xr(void) { rs_ ^= rs_ << 13; rs_ ^= rs_ >> 7; rs_ ^= rs_ << 17; return rs_; }
static int tabucol(int k, long maxit) {
  static int col[64], gam[64][64]; static long tab[64][64];
  for (int v = 0; v < n; v++) col[v] = (int)(xr() % k);
  memset(gam, 0, sizeof gam); memset(tab, 0, sizeof tab);
  for (int v = 0; v < n; v++) { u64 q = adj[v]; while (q) { int u = lo(q); q &= q - 1; gam[v][col[u]]++; } }
  int conf = 0; for (int v = 0; v < n; v++) conf += gam[v][col[v]]; conf /= 2;
  for (long it = 0; it < maxit && conf > 0; it++) {
    int bv = -1, bc = -1, bd = 1 << 30, nc = 0, ties = 0;
    for (int v = 0; v < n; v++) { if (!gam[v][col[v]]) continue; nc++;
      for (int c = 0; c < k; c++) { if (c == col[v]) continue;
        int d = gam[v][c] - gam[v][col[v]];
        if (tab[v][c] > it && conf + d > 0) continue;
        if (d < bd) { bd = d; bv = v; bc = c; ties = 1; }
        else if (d == bd && (xr() % ++ties) == 0) { bv = v; bc = c; } } }
    if (bv < 0) continue;
    int old = col[bv]; col[bv] = bc;
    u64 q = adj[bv]; while (q) { int u = lo(q); q &= q - 1; gam[u][old]--; gam[u][bc]++; }
    conf += bd; tab[bv][old] = it + 10 + (long)(xr() % 10) + (6 * nc) / 10;
  }
  if (conf) return 0;
  for (int v = 0; v < n; v++) dcol[v] = col[v];
  return 1;
}
// Interval colourings of a circulant: c(i) = floor(k*((u*i+o) mod n)/n) for a unit u and an offset o.
// Only a fast way to find a witness; the caller checks the colouring edge by edge.
static int interval_col(int k) {
  for (int u = 1; u < n; u++) { if (gcd(u, n) != 1) continue;
    for (int o = 0; o < n; o++) {
      for (int i = 0; i < n; i++) dcol[i] = (int)((long)k * (((long)u * i + o) % n) / n);
      int good = 1;
      for (int i = 0; i < n && good; i++) { u64 q = adj[i]; while (q) { int v = lo(q); q &= q - 1; if (dcol[i] == dcol[v]) { good = 0; break; } } }
      if (good) return 1; } }
  return 0;
}
static int colorable(u64 M, int c) {
  int m = pc(M);
  if (m <= c) return 1;
  if (c <= 0) return m == 0;
  if (c == 1) return indep(M);
  if (c == 2) return bipart(M);
  if (omega(M) > c) return 0;
  if ((long)c * alpha(M) < m) return 0;
  int r = dsatur(M, c, 200000);
  if (r >= 0) { n_ds++; return r; }
  r = dsatur(M, c, 1000000000L);   // same exact search, larger budget (about 30 s)
  if (r >= 0) { n_ds2++; return r; }
  n_law++; gen++; memo_n = 0; if (gen == 0) { memset(hg, 0, sizeof(unsigned) << HB); gen = 1; }
  return law2(M, c);
}

int main(int argc, char **argv) {
  n = atoi(argv[1]); h = n / 2; FULL = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
  hk = malloc(sizeof(u64) << HB); hv = malloc(1 << HB); hg = calloc(1 << HB, sizeof(unsigned));
  unsigned long NS = 1UL << h;
  unsigned char *seen = calloc(NS, 1), *cov = calloc(NS, 1);
  int units[64], nu = 0; for (int u = 1; u < n; u++) if (gcd(u, n) == 1) units[nu++] = u;
  static char buf[1 << 16];
  long line = 0, bad = 0, nontriv = 0, triv = 0, pairs = 0, maxk = 0;
  clock_t t0 = clock();
  while (fgets(buf, sizeof buf, stdin)) {
    line++;
    char *tok[80]; int nt = 0;
    for (char *p = strtok(buf, " \t\r\n"); p && nt < 80; p = strtok(NULL, " \t\r\n")) tok[nt++] = p;
    if (nt == 0) continue;
    if (nt < 4 || atoi(tok[0]) != n) { printf("REJECT line %ld malformed\n", line); bad++; continue; }
    unsigned long S = strtoul(tok[1], NULL, 10); int k = atoi(tok[2]), w = atoi(tok[3]);
    if (S == 0 || S >= NS || seen[S]) { printf("REJECT S=%lu range/duplicate\n", S); bad++; continue; }
    seen[S] = 1; build(S);
    for (int i = 0; i < n; i++) cadj[i] = ~adj[i] & FULL & ~(1ULL << i);
    int ok = 1;
    int wm = omega(FULL);
    if (wm != w) { printf("REJECT n=%d S=%lu omega %d != %d\n", n, S, wm, w); ok = 0; }
    // chi = k: explicit k-colouring (DSATUR, unlimited budget), and not (k-1)-colourable
    if (ok) { int r = dsatur(FULL, k, 20000000L);
      if (r == -1 && interval_col(k)) { r = 1; n_pos_int++; }
      for (int rr = 0; r == -1 && rr < 20; rr++) if (tabucol(k, 400000)) { r = 1; n_pos_tabu++; }
      if (r == -1) { gen++; memo_n = 0; ncls = 0; int lr = law(FULL, k); n_pos_law++;
        u64 un = 0; int good = lr && ncls <= k;
        for (int i = 0; i < ncls && good; i++) { if (cls[i] & un) good = 0; if (!indep(cls[i])) good = 0; un |= cls[i]; }
        if (good && un == FULL) { for (int i = 0; i < ncls; i++) { u64 T = cls[i]; while (T) { int v = lo(T); T &= T - 1; dcol[v] = i; } } r = 1; }
        else r = lr ? -2 : 0; }
      if (r != 1) { printf("REJECT n=%d S=%lu not %d-colourable (r=%d)\n", n, S, k, r); ok = 0; }
      else { for (int u = 0; u < n && ok; u++) { if (dcol[u] < 0 || dcol[u] >= k) ok = 0;
               u64 q = adj[u]; while (q) { int v = lo(q); q &= q - 1; if (dcol[u] == dcol[v]) ok = 0; } }
             if (!ok) printf("REJECT n=%d S=%lu bad colouring\n", n, S); } }
    if (ok && k >= 2 && colorable(FULL, k - 1)) { printf("REJECT n=%d S=%lu is %d-colourable\n", n, S, k - 1); ok = 0; }
    if (ok) {
      if (w >= k || k < 3) { if (nt != 4) { printf("REJECT n=%d S=%lu trivial line with pairs\n", n, S); ok = 0; } else triv++; }
      else {
        int amax = (k + 1) / 2; int have[64] = {0};
        for (int t = 4; t < nt && ok; t++) {
          int a; char hex[40];
          if (sscanf(tok[t], "%d:%39s", &a, hex) != 2 || a < 2 || a > amax || have[a]) { ok = 0; break; }
          char *end; u64 A = strtoull(hex, &end, 16);
          if (*end || (A & ~FULL) || A == 0 || A == FULL) { ok = 0; break; }
          int b = k + 1 - a;
          if (colorable(A, a - 1)) { ok = 0; break; }
          if (colorable(FULL & ~A, b - 1)) { ok = 0; break; }
          have[a] = 1; pairs++;
        }
        for (int a = 2; a <= amax && ok; a++) if (!have[a]) ok = 0;
        if (!ok) printf("REJECT n=%d S=%lu pair certificate invalid or missing\n", n, S);
        else { nontriv++; if (k > maxk) maxk = k; }
      }
    }
    if (!ok) { bad++; continue; }
    for (int i = 0; i < nu; i++) cov[mulS(S, units[i])] = 1;
  }
  long missing = 0, classes = 0;
  for (unsigned long S = 1; S < NS; S++) { if (!cov[S]) missing++;
    unsigned long mn = S; for (int i = 0; i < nu; i++) { unsigned long T = mulS(S, units[i]); if (T < mn) mn = T; }
    if (mn == S) classes++; }
  printf("%s n=%d lines=%ld classes=%ld trivial=%ld nontrivial=%ld pairs=%ld maxk=%ld missing=%ld rejects=%ld dsatur=%ld dsatur2=%ld lawler=%ld posinterval=%ld postabu=%ld poslawler=%ld cpu=%.1fs\n",
         (bad == 0 && missing == 0 && line == classes) ? "MINE_OK" : "MINE_FAIL", n, line, classes, triv, nontriv, pairs, maxk, missing, bad, n_ds, n_ds2, n_law, n_pos_int, n_pos_tabu, n_pos_law,
         (double)(clock() - t0) / CLOCKS_PER_SEC);
  return 0;
}
