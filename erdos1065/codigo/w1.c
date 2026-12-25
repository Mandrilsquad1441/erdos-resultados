/* W1 (Erdos #1065), p-side.  For every prime p in (N, N+H] (segmented sieve of Eratosthenes with all
   primes <= sqrt(N+H)), write p-1 = 2^u * m (m odd) and p-1 = 2^u 3^v r (gcd(r,6)=1).
   A1: p = 2^k q + 1 (q prime, k >= 0)       <=>  p odd and (m == 1 or m prime)
   A2: p = 2^k 3^l q + 1 (q prime, k,l >= 0)  <=>  p odd and (r == 1 or r prime)
   Primality of m, r: deterministic Miller-Rabin for 64-bit (bases 2,325,9375,28178,450775,9780504,1795265022).
   Output: N H pi A1 A2   (counts of primes, A1, A2 in (N, N+H]).  Usage: w1 N H */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
static uint64_t mulm(uint64_t a, uint64_t b, uint64_t m) { return (uint64_t)((u128)a * b % m); }
static uint64_t powm(uint64_t a, uint64_t e, uint64_t m) { uint64_t r = 1; a %= m; while (e) { if (e & 1) r = mulm(r, a, m); a = mulm(a, a, m); e >>= 1; } return r; }
static const uint32_t SMALLP[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
static int isprime64(uint64_t n) {
  if (n < 2) return 0;
  if (n % 2 == 0) return n == 2;
  for (int i = 0; i < 24; i++) { if (n == SMALLP[i]) return 1; if (n % SMALLP[i] == 0) return 0; }
  if (n < 10000) return 1; /* no prime factor <= 97 and n < 101^2 */
  static const uint64_t B[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
  uint64_t d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
  for (int i = 0; i < 7; i++) {
    uint64_t a = B[i] % n; if (a == 0) continue;
    uint64_t x = powm(a, d, n);
    if (x == 1 || x == n - 1) continue;
    int c = 1; for (int j = 1; j < s; j++) { x = mulm(x, x, n); if (x == n - 1) { c = 0; break; } }
    if (c) return 0;
  }
  return 1;
}
int main(int argc, char **argv) {
  uint64_t N = strtoull(argv[1], 0, 10), H = strtoull(argv[2], 0, 10), T = N + H;
  uint64_t R = (uint64_t)sqrtl((long double)T); while ((R + 1) * (R + 1) <= T) R++; while (R * R > T) R--;
  /* base primes <= R by simple sieve (odd only) */
  uint8_t *bs = calloc(R / 2 + 2, 1); /* bs[i] -> 2i+1 */
  for (uint64_t i = 3; i * i <= R; i += 2) if (!bs[i / 2]) for (uint64_t j = i * i; j <= R; j += 2 * i) bs[j / 2] = 1;
  size_t nb = 0; uint32_t *bp = malloc(sizeof(uint32_t) * (size_t)(1.3 * R / (R > 100 ? log((double)R) - 1.1 : 1.0) + 100));
  for (uint64_t i = 3; i <= R; i += 2) if (!bs[i / 2]) bp[nb++] = (uint32_t)i;
  free(bs);
  /* segments over odd numbers in (N, T] */
  const uint64_t SEG = 1ull << 24; /* odd numbers per segment */
  uint8_t *seg = malloc(SEG);
  uint64_t first = (N + 1) | 1; /* first odd > N */
  if (first < 3) first = 3;
  uint64_t cntp = 0, a1 = 0, a2 = 0;
  if (N < 2 && T >= 2) cntp++; /* p = 2 is prime, in neither set */
  for (uint64_t lo = first; lo <= T; lo += 2 * SEG) {
    uint64_t hi = lo + 2 * (SEG - 1); if (hi > T) hi = T | 1; if (hi > T) hi -= 2;
    uint64_t len = (hi - lo) / 2 + 1;
    memset(seg, 0, len);
    for (size_t i = 0; i < nb; i++) {
      uint64_t q = bp[i]; if (q * q > hi) break;
      uint64_t s = q * q; if (s < lo) { s = ((lo + q - 1) / q) * q; if (!(s & 1)) s += q; }
      for (uint64_t j = (s - lo) / 2; j < len; j += q) seg[j] = 1;
    }
    for (uint64_t j = 0; j < len; j++) if (!seg[j]) {
      uint64_t p = lo + 2 * j; if (p < 3) continue;
      cntp++;
      uint64_t n = p - 1; int u = __builtin_ctzll(n); uint64_t m = n >> u;
      if (m == 1 || isprime64(m)) a1++;
      uint64_t r = m; while (r % 3 == 0) r /= 3;
      if (r == 1 || isprime64(r)) a2++;
    }
  }
  printf("%llu %llu %llu %llu %llu\n", (unsigned long long)N, (unsigned long long)H, (unsigned long long)cntp, (unsigned long long)a1, (unsigned long long)a2);
  return 0;
}
