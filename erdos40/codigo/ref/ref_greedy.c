// Greedy: b_1=0, b_{k+1} = least integer > b_k such that max ordered r(n) <= 4.
// Ordered r(n) = #{(a,b) in B^2 : a+b=n}. Adding x changes r(a+x) by +2 for each a in B, r(2x) by +1.
// Reports b_k vs k^2, first violation, b_435, min_{k<=435} (k^2-b_k); then recounts r from scratch.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll;
#define KMAX 600
int main(void) {
  static ll b[KMAX + 1];
  ll NMAX = 4LL * 1000 * 1000;  // sums up to 2*max element
  unsigned char *r = calloc(NMAX, 1);
  int K = 0; b[++K] = 0; r[0] = 1;
  int firstviol = -1;
  while (K < KMAX) {
    ll x = b[K] + 1;
    for (;; x++) {
      if (2 * x >= NMAX) { fprintf(stderr, "NMAX too small\n"); return 1; }
      if (r[2 * x] + 1 > 4) continue;
      int ok = 1;
      for (int i = 1; i <= K; i++) if (r[b[i] + x] + 2 > 4) { ok = 0; break; }
      if (ok) break;
    }
    for (int i = 1; i <= K; i++) r[b[i] + x] += 2;
    r[2 * x] += 1;
    b[++K] = x;
    if (firstviol < 0 && x > (ll)K * K) firstviol = K;
  }
  printf("first k with b_k > k^2: %d (b_k=%lld, k^2=%lld)\n", firstviol, b[firstviol], (ll)firstviol * firstviol);
  ll mn = 1LL << 60; int arg = -1;
  for (int k = 1; k <= 435; k++) { ll s = (ll)k * k - b[k]; if (s < mn) { mn = s; arg = k; } if (s < 0) printf("violation at k=%d\n", k); }
  printf("b_435=%lld (435^2=%d), b_436=%lld (436^2=%d)\n", b[435], 435 * 435, b[436], 436 * 436);
  printf("min_{k<=435} (k^2-b_k) = %lld at k=%d\n", mn, arg);
  // recount from scratch for the first 435 and 436 elements
  for (int M = 435; M <= 436; M++) {
    ll top = 2 * b[M] + 1;
    int *rr = calloc(top + 1, sizeof(int));
    for (int i = 1; i <= M; i++) for (int j = 1; j <= M; j++) rr[b[i] + b[j]]++;
    int mx = 0; ll arg2 = -1; ll cnt4 = 0;
    for (ll n = 0; n <= top; n++) { if (rr[n] > mx) { mx = rr[n]; arg2 = n; } if (rr[n] == 4) cnt4++; }
    printf("recount M=%d: max ordered r = %d (first at n=%lld), #n with r=4: %lld\n", M, mx, arg2, cnt4);
    free(rr);
  }
  // also confirm greedy minimality for a few k: every y in (b_{k-1}, b_k) would break r<=4 (direct recount)
  int bad = 0; ll tested = 0;
  for (int k = 2; k <= 60; k++) {
    for (ll y = b[k - 1] + 1; y < b[k]; y++) {
      ll top = 2 * y + 1;
      int *rr = calloc(top + 1, sizeof(int));
      for (int i = 1; i < k; i++) for (int j = 1; j < k; j++) rr[b[i] + b[j]]++;
      for (int i = 1; i < k; i++) { rr[b[i] + y] += 2; }
      rr[2 * y]++;
      int mx = 0; for (ll n = 0; n <= top; n++) if (rr[n] > mx) mx = rr[n];
      if (mx <= 4) bad++;
      tested++;
      free(rr);
    }
  }
  printf("minimality check k=2..60: %lld skipped candidates tested, %d wrongly skipped\n", tested, bad);
  printf("first 40: ");
  for (int k = 1; k <= 40; k++) printf("%lld ", b[k]);
  printf("\n");
  FILE *f = fopen("greedy_r4_first600.txt", "w");
  for (int k = 1; k <= KMAX; k++) fprintf(f, "%d %lld %lld\n", k, b[k], (ll)k * k - b[k]);
  fclose(f);
  return 0;
}
