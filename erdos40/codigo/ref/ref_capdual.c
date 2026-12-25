// Capped dual certificate, difference-count caps only.
//   U_y = Fub(n_y), n_y = |[y,y+u-1] ∩ [0,m^2]|, Fub(n) = largest k with k<=1 or k(k-1)/2-(k-2) <= n-1
//   D(lam) = sum_y [2 lam_y dc_y + min_{w in Z,0<=w<=U_y} (w^2 - 2 lam_y w)],  dc_y = c(y+1)-c(y)
// lam restricted to half-integers (lam = Lam/2), so D is an exact integer. lam chosen by my own PAV
// (pool-adjacent-violators on the separable concave block objectives, block optimum found from cap histograms).
// usage: ref_capdual m u_lo u_hi [dumpfile]   (dumpfile: writes Lam_y for the single u, for exact re-check)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll;
#define UMAXC 128
typedef struct { ll S; ll cnt[UMAXC]; int len; ll Lam; } Block;
static ll fub(ll n) { ll k = 1; while (1) { ll k1 = k + 1; if (k1 * (k1 - 1) / 2 - (k1 - 2) <= n - 1) k = k1; else break; } return k; }
static ll block_opt(Block *b) {
  ll T = 0; for (int U = 0; U < UMAXC; U++) T += b->cnt[U] * U;
  if (b->S > T) return 2000000;  // block cannot absorb its mass: objective increasing in lam; any big lam valid
  for (ll r = 0;; r++) {
    ll N = 0; for (int U = 0; U < UMAXC; U++) N += b->cnt[U] * (U < r ? U : r);
    if (N == b->S) return 2 * r;      // flat on [r-1/2, r+1/2]: take lam=r
    if (N > b->S) return 2 * r - 1;   // kink: lam = r-1/2
  }
}
int main(int argc, char **argv) {
  int m = atoi(argv[1]); ll ulo = atoll(argv[2]), uhi = atoll(argv[3]);
  const char *dump = argc > 4 ? argv[4] : NULL;
  ll best = -(1LL << 62), bestu = -1;
  for (ll u = ulo; u <= uhi; u++) {
    ll L = -u + 1, R = (ll)m * m; int n = (int)(R + 2 - L), nY = n - 1;
    ll *c = malloc(sizeof(ll) * n);
    for (int i = 0; i < n; i++) { ll q = L + i, s = 0; for (ll k = 1; k <= m; k++) { ll v = q - k * k + u - 1; if (v < 0) v = 0; if (v > u) v = u; s += v; } c[i] = s; }
    if (c[0] != 0 || c[n - 1] != u * m) { fprintf(stderr, "endpoint\n"); return 1; }
    ll *U = malloc(sizeof(ll) * nY), *dc = malloc(sizeof(ll) * nY), *Lam = malloc(sizeof(ll) * nY);
    for (int j = 0; j < nY; j++) {
      ll y = L + j, hi = y + u - 1 < R ? y + u - 1 : R, lo = y > 0 ? y : 0;
      U[j] = fub(hi - lo + 1); if (U[j] >= UMAXC) { fprintf(stderr, "cap too big\n"); return 1; }
      dc[j] = c[j + 1] - c[j];
    }
    Block *st = malloc(sizeof(Block) * nY); int sp = 0;
    for (int j = 0; j < nY; j++) {
      Block b; memset(&b, 0, sizeof b); b.S = dc[j]; b.cnt[U[j]] = 1; b.len = 1; b.Lam = block_opt(&b);
      while (sp > 0 && st[sp - 1].Lam < b.Lam) {
        Block *p = &st[--sp];
        b.S += p->S; b.len += p->len; for (int t = 0; t < UMAXC; t++) b.cnt[t] += p->cnt[t];
        b.Lam = block_opt(&b);
      }
      st[sp++] = b;
    }
    int j = 0; for (int s = 0; s < sp; s++) for (int t = 0; t < st[s].len; t++) Lam[j++] = st[s].Lam;
    for (j = 1; j < nY; j++) if (Lam[j] > Lam[j - 1]) { fprintf(stderr, "not monotone\n"); return 1; }
    // D = sum [Lam*dc + min_w (w^2 - Lam w)]  (exact integer, = value of the dual at lam=Lam/2)
    ll D = 0;
    for (j = 0; j < nY; j++) {
      ll bestv = 0;  // w=0
      ll w1 = Lam[j] / 2; if (Lam[j] < 0) w1 = 0;
      for (ll w = w1 - 1; w <= w1 + 1; w++) { if (w < 0 || w > U[j]) continue; ll v = w * w - Lam[j] * w; if (v < bestv) bestv = v; }
      { ll w = U[j]; ll v = w * w - Lam[j] * w; if (v < bestv) bestv = v; }
      D += Lam[j] * dc[j] + bestv;
    }
    ll T = (m - 2) < (u - 1) ? (m - 2) : (u - 1);
    ll UB = u * m + u * (u - 1); for (ll d = 1; d <= T; d++) UB += 2 * (u - d);
    if (D - UB > best) { best = D - UB; bestu = u; }
    if (ulo == uhi) printf("m=%d u=%lld blocks=%d D=%lld UB=%lld margin=%lld maxLam/2=%.1f\n", m, u, sp, D, UB, D - UB, Lam[0] / 2.0);
    if (dump && ulo == uhi) { FILE *f = fopen(dump, "w"); for (j = 0; j < nY; j++) fprintf(f, "%lld\n", Lam[j]); fclose(f); }
    free(c); free(U); free(dc); free(Lam); free(st);
  }
  printf("m=%d u in [%lld,%lld]: best capped-dual margin %lld at u=%lld\n", m, ulo, uhi, best, bestu);
  return 0;
}
