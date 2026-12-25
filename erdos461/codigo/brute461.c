/* brute461.c -- literal computation of f(n,t) from the definition (Erdos #461).
 * s_t(m) = prod of p^{v_p(m)} over primes p < t (full valuations, no caps, no reductions);
 * f(n,t) = number of distinct values among s_t(n+1), ..., s_t(n+t).
 * Smooth parts are obtained by a segmented sieve that divides each m by every prime p < t as long as
 * possible; distinct values are counted by sorting the t values of the window.
 * Usage: ./brute461 t n0 n1 target   -> min of f over n in [n0,n1), number of n attaining it,
 *        least n attaining the min, and least n with f <= target (if any).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SEG (1 << 20)
static int cmpu(const void *a, const void *b) { uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b; return x < y ? -1 : x > y; }

int main(int argc, char **argv) {
  int t = atoi(argv[1]); uint64_t n0 = strtoull(argv[2], 0, 10), n1 = strtoull(argv[3], 0, 10); int target = atoi(argv[4]);
  int pr[64], np = 0; for (int p = 2; p < t; p++) { int ok = 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) ok = 0; if (ok) pr[np++] = p; }
  uint64_t *s = malloc(sizeof(uint64_t) * (SEG + t + 1)), *rest = malloc(sizeof(uint64_t) * (SEG + t + 1));
  uint64_t w[256];
  int mn = 1 << 30; uint64_t cntmn = 0, firstmn = 0, firsttarget = UINT64_MAX;
  for (uint64_t lo = n0; lo < n1; lo += SEG) {
    uint64_t hi = lo + SEG; if (hi > n1) hi = n1;
    /* need m in [lo+1, hi+t] */
    uint64_t mlo = lo + 1, mhi = hi + t + 1; size_t len = mhi - mlo;
    for (size_t j = 0; j < len; j++) { s[j] = 1; rest[j] = mlo + j; }
    for (int q = 0; q < np; q++) {
      uint64_t p = pr[q];
      uint64_t st = (mlo + p - 1) / p * p;
      for (uint64_t m = st; m < mhi; m += p) { size_t j = m - mlo; while (rest[j] % p == 0) { rest[j] /= p; s[j] *= p; } }
    }
    for (uint64_t n = lo; n < hi; n++) {
      size_t j0 = n + 1 - mlo;
      memcpy(w, s + j0, sizeof(uint64_t) * t);
      qsort(w, t, sizeof(uint64_t), cmpu);
      int f = 1; for (int i = 1; i < t; i++) if (w[i] != w[i - 1]) f++;
      if (f < mn) { mn = f; cntmn = 1; firstmn = n; } else if (f == mn) cntmn++;
      if (f <= target && firsttarget == UINT64_MAX) firsttarget = n;
    }
  }
  printf("t=%d range=[%llu,%llu) min_f=%d count=%llu least_n_at_min=%llu least_n_with_f<=%d: ", t, (unsigned long long)n0, (unsigned long long)n1, mn, (unsigned long long)cntmn, (unsigned long long)firstmn, target);
  if (firsttarget == UINT64_MAX) printf("none\n"); else printf("%llu\n", (unsigned long long)firsttarget);
  return 0;
}
