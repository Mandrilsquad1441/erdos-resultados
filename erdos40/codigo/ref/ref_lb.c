// Independent referee implementation of the window-energy certificate.
// For given m and a range of u:
//   c(q) = sum_{k=1}^m g(q-k^2), g(t)=min(u,max(0,t+u-1)), q in [L,R+1], L=-u+1, R=m^2
//   lambda = slopes of least concave majorant of (q,c(q)), rounded DOWN to multiples of 1/Q
//            (floor is monotone, so lambda stays nonincreasing)
//   LB(lambda) = 2[lambda_R*u*m + sum_{y=L+1}^{R} (lambda_{y-1}-lambda_y) c(y)] - sum_y lambda_y^2
//   LBint      = LB + sum_y dist(lambda_y,Z)^2   (valid because w_y are integers: (w-l)^2 >= dist(l,Z)^2)
//   UB = u*m + u(u-1) + 2*sum_{d=1}^{min(m-2,u-1)} (u-d)
// Everything scaled by Q^2 and computed exactly in __int128.
// usage: ref_lb m u_lo u_hi [verbose]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll;
typedef __int128 i128;

static const ll Q = 1LL << 24;

static void print128(i128 x) {
  char buf[64]; int n = 0; int neg = x < 0; if (neg) x = -x;
  if (x == 0) buf[n++] = '0';
  while (x > 0) { buf[n++] = '0' + (int)(x % 10); x /= 10; }
  if (neg) putchar('-');
  while (n) putchar(buf[--n]);
}

// c via second differences; also optionally verified against direct formula
static void compute_c(int m, ll u, ll *c, int n, int check) {
  ll L = -u + 1;
  ll *d2 = calloc(n + 3, sizeof(ll));
  for (ll k = 1; k <= m; k++) {
    ll a = k * k - u + 2 - L;  // index where first difference becomes 1
    ll b = k * k + 2 - L;      // index where it returns to 0
    d2[a] += 1; if (b <= n + 1) d2[b] -= 1;
  }
  ll d = 0; c[0] = 0;
  for (int i = 1; i < n; i++) { d += d2[i]; c[i] = c[i - 1] + d; }
  free(d2);
  if (check) {
    for (int i = 0; i < n; i++) {
      ll q = L + i, s = 0;
      for (ll k = 1; k <= m; k++) { ll v = q - k * k + u - 1; if (v < 0) v = 0; if (v > u) v = u; s += v; }
      if (s != c[i]) { fprintf(stderr, "c mismatch at q=%lld: %lld vs %lld\n", q, s, c[i]); exit(1); }
    }
  }
}

int main(int argc, char **argv) {
  int m = atoi(argv[1]); ll ulo = atoll(argv[2]), uhi = atoll(argv[3]);
  int verbose = argc > 4 ? atoi(argv[4]) : 0;
  ll best_u = -1; long double best = -1e300L, best_int = -1e300L; ll best_u_int = -1;
  for (ll u = ulo; u <= uhi; u++) {
    ll L = -u + 1, R = (ll)m * m;
    int n = (int)(R + 1 - L + 1);  // number of q points, = |Y|+1
    ll *c = malloc(sizeof(ll) * n);
    compute_c(m, u, c, n, verbose >= 2 || u == ulo);
    if (c[0] != 0 || c[n - 1] != u * m) { fprintf(stderr, "endpoint error\n"); return 1; }
    // upper hull, indices into [0,n-1]
    int *h = malloc(sizeof(int) * n); int hs = 0;
    for (int i = 0; i < n; i++) {
      while (hs >= 2) {
        ll x0 = h[hs - 2], y0 = c[h[hs - 2]], x1 = h[hs - 1], y1 = c[h[hs - 1]], x2 = i, y2 = c[i];
        ll cr = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
        if (cr >= 0) hs--; else break;
      }
      h[hs++] = i;
    }
    // lambda (scaled by Q), index j = y - L in [0, n-2]
    ll *lam = malloc(sizeof(ll) * (n - 1));
    long double ideal = 0, ideal_frac = 0;
    for (int s = 0; s + 1 < hs; s++) {
      ll dx = h[s + 1] - h[s], dy = c[h[s + 1]] - c[h[s]];
      ll v = (Q * dy) / dx;  // floor, dy>=0
      for (int j = h[s]; j < h[s + 1]; j++) lam[j] = v;
      ideal += (long double)dy * dy / dx;
      long double sl = (long double)dy / dx; long double fr = sl - (ll)sl; if (fr > 0.5L) fr = 1 - fr;
      ideal_frac += dx * fr * fr;
    }
    // check monotone
    for (int j = 1; j < n - 1; j++) if (lam[j] > lam[j - 1]) { fprintf(stderr, "not monotone\n"); return 1; }
    i128 S1 = (i128)lam[n - 2] * (u * m);
    for (int j = 1; j <= n - 2; j++) S1 += (i128)(lam[j - 1] - lam[j]) * c[j];
    i128 sq = 0, fr = 0;
    for (int j = 0; j < n - 1; j++) {
      sq += (i128)lam[j] * lam[j];
      ll r = lam[j] % Q; ll dd = r < Q - r ? r : Q - r; fr += (i128)dd * dd;
    }
    i128 LBQ = 2 * (i128)Q * S1 - sq;
    i128 LBQint = LBQ + fr;
    ll T = (m - 2) < (u - 1) ? (m - 2) : (u - 1);
    ll UB = u * m + u * (u - 1);
    for (ll d = 1; d <= T; d++) UB += 2 * (u - d);
    i128 UBQ = (i128)UB * Q * Q;
    long double marg = (long double)(LBQ - UBQ) / ((long double)Q * Q);
    long double marg_int = (long double)(LBQint - UBQ) / ((long double)Q * Q);
    if (verbose) {
      printf("m=%d u=%lld hullpts=%d UB=%lld LB=%.6Lf (ideal %.6Lf) margin=%.6Lf exactsign=%d | LBint margin=%.6Lf (ideal frac add %.4Lf) exactsign=%d\n",
             m, u, hs, UB, (long double)LBQ / ((long double)Q * Q), ideal, marg, LBQ > UBQ, marg_int, ideal_frac, LBQint > UBQ);
    }
    if (marg > best) { best = marg; best_u = u; }
    if (marg_int > best_int) { best_int = marg_int; best_u_int = u; }
    free(c); free(h); free(lam);
  }
  printf("m=%d u in [%lld,%lld]: best plain margin %.6Lf at u=%lld; best integer-strengthened margin %.6Lf at u=%lld\n",
         m, ulo, uhi, best, best_u, best_int, best_u_int);
  return 0;
}
