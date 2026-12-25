/* Program B (Erdos #1072), written independently of program A.
   f(p) = min{n >= 1 : n! = -1 mod p} by a plain FORWARD scan n = 1, 2, ... (no Wilson reflection),
   stopping at the first n with n! = p-1 (mod p).  Arithmetic: IEEE double with fused multiply-add
   (exact for p < 2^26: products < 2^52).  Primes: deterministic Miller-Rabin (bases 2,7,61; exact
   for n < 4,759,123,141), no sieve.  Output: "p f" per prime p in (lo, hi].  Usage: progB lo hi */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define NL 16
#define BLK 1024

static uint64_t mulmod64(uint64_t a, uint64_t b, uint64_t m) { return (uint64_t)((__uint128_t)a * b % m); }
static uint64_t powmod64(uint64_t a, uint64_t e, uint64_t m) {
  uint64_t r = 1 % m; a %= m;
  while (e) { if (e & 1) r = mulmod64(r, a, m); a = mulmod64(a, a, m); e >>= 1; }
  return r;
}
static int is_prime_mr(uint64_t n) {
  if (n < 2) return 0;
  static const uint64_t sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  for (int i = 0; i < 12; i++) { if (n == sp[i]) return 1; if (n % sp[i] == 0) return 0; }
  uint64_t d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
  static const uint64_t bases[] = {2, 7, 61};
  for (int i = 0; i < 3; i++) {
    uint64_t a = bases[i] % n; if (a == 0) continue;
    uint64_t x = powmod64(a, d, n);
    if (x == 1 || x == n - 1) continue;
    int comp = 1;
    for (int r = 1; r < s; r++) { x = mulmod64(x, x, n); if (x == n - 1) { comp = 0; break; } }
    if (comp) return 0;
  }
  return 1;
}

int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: progB lo hi\n"); return 1; }
  uint64_t lo = strtoull(argv[1], 0, 10), hi = strtoull(argv[2], 0, 10);
  if (hi >= (1ull << 26)) { fprintf(stderr, "hi too large for exact double arithmetic\n"); return 1; }
  size_t cap = 1024, np = 0; uint64_t *P = malloc(cap * sizeof(uint64_t));
  for (uint64_t n = lo + 1; n <= hi; n++) if (is_prime_mr(n)) { if (np == cap) { cap *= 2; P = realloc(P, cap * sizeof(uint64_t)); } P[np++] = n; }
  uint64_t *F = calloc(np + 1, sizeof(uint64_t));
  double x[NL], n[NL], p[NL], ip[NL], pm1[NL], fh[NL]; long idx[NL];
  size_t next = 0, done = 0;
  for (int i = 0; i < NL; i++) { idx[i] = -1; x[i] = 1; n[i] = 0; p[i] = 3; ip[i] = 1.0 / 3; pm1[i] = 2; fh[i] = 1; }
  while (done < np) {
    for (int i = 0; i < NL; i++) if (idx[i] < 0 && next < np) {
      uint64_t q = P[next];
      if (q == 2) { F[next] = 1; next++; done++; i--; continue; } /* 1!+1 = 2 */
      idx[i] = (long)next++; p[i] = (double)q; ip[i] = 1.0 / (double)q; pm1[i] = (double)(q - 1);
      x[i] = 1.0; n[i] = 0.0; fh[i] = 0.0;
    }
    for (int s = 0; s < BLK; s++) {
      for (int i = 0; i < NL; i++) {
        double nn = n[i] + 1.0;
        double prod = x[i] * nn;                      /* exact: < 2^52 */
        double q = __builtin_rint(prod * ip[i]);      /* nearest integer to prod/p (up to 1 ulp) */
        double r = __builtin_fma(-q, p[i], prod);    /* exact integer, |r| < p */
        r = (r < 0.0) ? r + p[i] : r;
        x[i] = r; n[i] = nn;
        fh[i] = (fh[i] == 0.0 && r == pm1[i]) ? nn : fh[i];
      }
    }
    for (int i = 0; i < NL; i++) if (idx[i] >= 0 && fh[i] != 0.0) { F[idx[i]] = (uint64_t)fh[i]; idx[i] = -1; done++; fh[i] = 1; }
  }
  for (size_t i = 0; i < np; i++) printf("%llu %llu\n", (unsigned long long)P[i], (unsigned long long)F[i]);
  return 0;
}
