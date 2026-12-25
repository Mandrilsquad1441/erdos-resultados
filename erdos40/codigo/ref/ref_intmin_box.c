// Exact integer minimum of sum_y w_y^2 over integer w_y>=0 (y in Y) with prefix sums C(q)>=c(q), total u*m.
// Feasible set = bases of a polymatroid (nested suffix capacities sum_{y>=q} w_y <= u*m - c(q)), so the
// greedy "add a unit to the feasible coordinate of least marginal cost 2w+1" is optimal (Federgruen-Groenevelt).
// This is the best value ANY lambda can give in the integer-strengthened bound (LP is TU). Exploratory only.
// usage: ref_intmin m u_lo u_hi tiebreak(0=leftmost,1=rightmost)
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static int N; static ll *mn, *lz;          // slack tree: range add, min, first index with value 0
static ll *wv; static int *wa; static int W; // w tree: point update, prefix argmin
static int TB;
static void sbuild(int x, int l, int r, ll *a) { lz[x] = 0; if (l == r) { mn[x] = a[l]; return; } int md = (l + r) / 2; sbuild(2*x, l, md, a); sbuild(2*x+1, md+1, r, a); mn[x] = mn[2*x] < mn[2*x+1] ? mn[2*x] : mn[2*x+1]; }
static void sadd(int x, int l, int r, int ql, int qr, ll v) { if (qr < l || r < ql) return; if (ql <= l && r <= qr) { mn[x] += v; lz[x] += v; return; } int md = (l + r) / 2; sadd(2*x, l, md, ql, qr, v); sadd(2*x+1, md+1, r, ql, qr, v); mn[x] = (mn[2*x] < mn[2*x+1] ? mn[2*x] : mn[2*x+1]) + lz[x]; }
// first index >= lo with value <= 0
static int sfirst(int x, int l, int r, int lo, ll acc) { if (r < lo || mn[x] + acc > 0) return -1; if (l == r) return l; int md = (l + r) / 2; acc += lz[x]; int t = sfirst(2*x, l, md, lo, acc); if (t >= 0) return t; return sfirst(2*x+1, md+1, r, lo, acc); }
static ll *UBX; static ll key(int i){ return wv[W+i] < UBX[i] ? wv[W+i] : (1LL<<50); }
static int better(int i, int j) { if (j < 0) return 1; if (i < 0) return 0; if (key(i) != key(j)) return key(i) < key(j); return TB ? i > j : i < j; }
static void wupd(int i) { int x = (i + W) / 2; while (x >= 1) { int a = wa[2*x], b = wa[2*x+1]; wa[x] = better(a, b) ? a : b; x /= 2; } }
static int wquery(int l, int r) { // argmin over [l,r]
  int res = -1; l += W; r += W + 1;
  while (l < r) { if (l & 1) { int c = wa[l++]; if (better(c, res)) res = c; } if (r & 1) { int c = wa[--r]; if (better(c, res)) res = c; } l /= 2; r /= 2; }
  return res;
}
static int feas(ll k, ll n) { // can a weak Sidon set of size k lie in n consecutive integers? (necessary conditions)
  if (k <= 1) return n >= k;
  if (k*(k-1)/2 - (k-2) > n - 1) return 0;          // distinct-difference count: nu<=2, at most k-2 doubled
#ifdef DIFFONLY
  return 1;
#endif
  for (ll v = 1; v <= 2*n + 2; v++) {               // window energy + Cauchy-Schwarz on B itself
    ll T = (k-2) < (v-1) ? (k-2) : (v-1);
    ll ubv = k*v + v*(v-1) + 2*(T*v - T*(T+1)/2);
    if ((__int128)(k*v)*(k*v) > (__int128)(n+v-1)*ubv) return 0;
  }
  return 1;
}
int main(int argc, char **argv) {
  int m = atoi(argv[1]); ll ulo = atoll(argv[2]), uhi = atoll(argv[3]); TB = argc > 4 ? atoi(argv[4]) : 0;
  ll bestm = -(1LL << 60), bestu = -1;
  int NOBOX = argc > 5 ? atoi(argv[5]) : 0;
  ll *Fub = calloc(uhi + 2, sizeof(ll)); { ll k = 1; for (ll nn = 1; nn <= uhi + 1; nn++) { while (feas(k + 1, nn)) k++; Fub[nn] = k; } }
  if (argc > 6) { for (ll nn = 1; nn <= uhi; nn++) if (nn < 40 || nn % 100 == 0) printf("Fub(%lld)=%lld ", nn, Fub[nn]); printf("\n"); }
  for (ll u = ulo; u <= uhi; u++) {
    ll L = -u + 1, R = (ll)m * m; int n = (int)(R + 2 - L); int nY = n - 1;
    ll *c = calloc(n, sizeof(ll));
    for (int i = 0; i < n; i++) { ll q = L + i, s = 0; for (ll k = 1; k <= m; k++) { ll v = q - k*k + u - 1; if (v < 0) v = 0; if (v > u) v = u; s += v; } c[i] = s; }
    ll tot = u * m;
    ll *sl = malloc(sizeof(ll) * n); for (int i = 0; i < n; i++) sl[i] = tot - c[i];
    N = n; mn = malloc(sizeof(ll) * 4 * n); lz = malloc(sizeof(ll) * 4 * n); sbuild(1, 0, n - 1, sl);
    W = 1; while (W < nY) W *= 2; wv = calloc(2 * W, sizeof(ll)); wa = malloc(sizeof(int) * 2 * W);
    for (int i = 0; i < W; i++) wa[W + i] = i < nY ? i : -1;
    UBX = malloc(sizeof(ll) * nY);
    for (int j = 0; j < nY; j++) { ll y = L + j; ll hi = y + u - 1 < R ? y + u - 1 : R; ll lo = y > 0 ? y : 0; ll len = hi - lo + 1; UBX[j] = NOBOX ? (1LL<<40) : Fub[len]; }
    for (int x = W - 1; x >= 1; x--) { int a = wa[2*x], b = wa[2*x+1]; wa[x] = better(a, b) ? a : b; }
    ll E = 0; int stuck = 0;
    for (ll step = 0; step < tot; step++) {
      int t = sfirst(1, 0, n - 1, 1, 0);  // first q-index >=1 with slack 0 ; feasible positions [0,t-1]
      if (t <= 0) { fprintf(stderr, "infeasible\n"); return 1; }
      int j = wquery(0, t - 1);
      if (j < 0 || key(j) >= (1LL<<50)) { stuck = 1; break; }
      E += 2 * wv[W + j] + 1; wv[W + j]++; wupd(j);
      sadd(1, 0, n - 1, 0, j, -1);
    }
    if (stuck) { printf("m=%d u=%lld: box+prefix constraints INFEASIBLE\n", m, u); bestm = 1LL<<40; bestu = u; continue; }
    for (int j = 0; j < nY; j++) if (wv[W+j] > UBX[j]) { fprintf(stderr, "box violated\n"); return 1; }
    // verify constraints directly
    ll C = 0; ll E2 = 0;
    for (int i = 0; i < n; i++) { if (C < c[i]) { fprintf(stderr, "constraint violated\n"); return 1; } if (i < nY) { C += wv[W + i]; E2 += wv[W + i] * wv[W + i]; } }
    if (C != tot || E2 != E) { fprintf(stderr, "bookkeeping error\n"); return 1; }
    ll T = (m - 2) < (u - 1) ? (m - 2) : (u - 1);
    ll UB = u * m + u * (u - 1); for (ll d = 1; d <= T; d++) UB += 2 * (u - d);
    if (E - UB > bestm) { bestm = E - UB; bestu = u; }
    if (ulo == uhi) printf("m=%d u=%lld intmin=%lld UB=%lld margin=%lld\n", m, u, E, UB, E - UB);
    free(UBX); free(c); free(sl); free(mn); free(lz); free(wv); free(wa);
  }
  printf("m=%d u in [%lld,%lld] tb=%d: best integer-optimum margin %lld at u=%lld\n", m, ulo, uhi, TB, bestm, bestu);
  return 0;
}
