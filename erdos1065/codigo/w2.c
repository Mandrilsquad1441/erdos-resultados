/* W2 (Erdos #1065), q-side, written independently of W1.
   Counts, for the window (N, N+H] (N >= 2^20), the primes
     A1: p = 2^u q + 1, u >= 1, q odd prime, or p = 2^u + 1;
     A2: p = 2^u 3^v q + 1, u >= 1, v >= 0, q prime >= 5, or p = 2^u 3^v + 1,
   by enumerating a = 2^u 3^v and q directly (unique factorization makes each p appear once).
   For each a: pre-sieve the q-interval by all primes l < 2^17 on both forms q and a*q+1, then test
   survivors with Miller-Rabin in 64-bit Montgomery arithmetic, bases = the first 12 primes
   (deterministic below 3.3e24).  Short q-intervals are tested directly.
   Output: N H A1 A2.  Usage: w2 N H */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128;
/* --- Montgomery 64-bit Miller-Rabin --- */
typedef struct { uint64_t n, ninv, r2, one; } mctx;
static uint64_t mredc(u128 t, const mctx *c) {
  uint64_t m = (uint64_t)t * c->ninv; /* ninv = -n^{-1} mod 2^64 */
  u128 s = t + (u128)m * c->n;
  uint64_t r = (uint64_t)(s >> 64);
  /* t < n*2^64 so s < 2n*2^64; but s may overflow 128 bits only if n >= 2^63: excluded */
  return r >= c->n ? r - c->n : r;
}
static uint64_t mmul(uint64_t a, uint64_t b, const mctx *c) { return mredc((u128)a * b, c); }
static void minit(mctx *c, uint64_t n) {
  c->n = n; uint64_t inv = n; for (int i = 0; i < 6; i++) inv *= 2 - n * inv; c->ninv = 0 - inv;
  uint64_t r1 = (uint64_t)(((u128)1 << 64) % n); c->one = r1;
  c->r2 = (uint64_t)((u128)r1 * r1 % n);
}
static uint64_t tomont(uint64_t a, const mctx *c) { return mmul(a % c->n, c->r2, c); }
static int mr_prime(uint64_t n) {
  static const uint64_t P[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
  if (n < 2) return 0;
  for (int i = 0; i < 12; i++) { if (n == P[i]) return 1; if (n % P[i] == 0) return 0; }
  if (n < 41 * 41) return 1;
  if (n >> 63) { fprintf(stderr, "too large\n"); exit(2); }
  mctx c; minit(&c, n);
  uint64_t d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
  uint64_t mone = c.n - c.one; /* Montgomery form of n-1 */
  for (int i = 0; i < 12; i++) {
    uint64_t a = tomont(P[i], &c), x = c.one, e = d;
    while (e) { if (e & 1) x = mmul(x, a, &c); a = mmul(a, a, &c); e >>= 1; }
    if (x == c.one || x == mone) continue;
    int comp = 1;
    for (int j = 1; j < s; j++) { x = mmul(x, x, &c); if (x == mone) { comp = 0; break; } }
    if (comp) return 0;
  }
  return 1;
}
/* --- small primes for the pre-sieve --- */
#define LIM (1u << 17)
static uint32_t sp[20000]; static int nsp = 0;
static uint64_t inv_mod(uint64_t a, uint64_t m) { /* m prime, a not 0 mod m */
  int64_t t = 0, nt = 1, r = (int64_t)m, nr = (int64_t)(a % m);
  while (nr) { int64_t q = r / nr, tmp = t - q * nt; t = nt; nt = tmp; tmp = r - q * nr; r = nr; nr = tmp; }
  return (uint64_t)(t < 0 ? t + (int64_t)m : t);
}
#define SEGQ (1u << 22)
static uint8_t mark[SEGQ];
/* number of primes q >= 5, qlo <= q <= qhi, with a*q+1 prime (a even) */
static uint64_t S(uint64_t a, uint64_t qlo, uint64_t qhi) {
  if (qlo < 5) qlo = 5;
  if (qlo > qhi) return 0;
  uint64_t cnt = 0;
  if ((qhi - qlo) < (1u << 16) || qlo <= LIM) {
    for (uint64_t q = qlo | 1; q <= qhi; q += 2) if (q % 3 && mr_prime(q) && mr_prime(a * q + 1)) cnt++;
    return cnt;
  }
  /* odd q only: q = q0 + 2j */
  uint64_t q0 = qlo | 1;
  uint64_t nq = (qhi >= q0) ? (qhi - q0) / 2 + 1 : 0;
  for (uint64_t base = 0; base < nq; base += SEGQ) {
    uint64_t len = nq - base < SEGQ ? nq - base : SEGQ;
    uint64_t qs = q0 + 2 * base; /* odd */
    memset(mark, 0, len);
    for (int i = 0; i < nsp; i++) {
      uint64_t l = sp[i];  /* odd prime, l < qs since qlo > LIM */
      /* q = 0 mod l : q = qs + 2j  => j = (-qs) * inv2 mod l */
      uint64_t inv2 = (l + 1) / 2;
      uint64_t r0 = (l - qs % l) % l;
      uint64_t j = (r0 * inv2) % l;
      for (; j < len; j += l) mark[j] = 1;
      if (a % l) {
        /* a q + 1 = 0 mod l : q = -a^{-1} mod l */
        uint64_t t = (l - inv_mod(a % l, l)) % l; /* target residue of q */
        uint64_t r1 = (t + l - qs % l) % l;
        uint64_t j1 = (r1 * inv2) % l;
        for (; j1 < len; j1 += l) mark[j1] = 1;
      }
    }
    for (uint64_t jj = 0; jj < len; jj++) if (!mark[jj]) {
      uint64_t q = qs + 2 * jj;
      if (mr_prime(q) && mr_prime(a * q + 1)) cnt++;
    }
  }
  return cnt;
}
int main(int argc, char **argv) {
  uint64_t N = strtoull(argv[1], 0, 10), H = strtoull(argv[2], 0, 10), T = N + H;
  if (N < (1u << 20)) { fprintf(stderr, "N too small\n"); return 1; }
  { uint8_t *c = calloc(LIM, 1); for (uint32_t i = 2; i < LIM; i++) if (!c[i]) { if (i > 2) sp[nsp++] = i; for (uint64_t j = (uint64_t)i * i; j < LIM; j += i) c[j] = 1; } free(c); }
  uint64_t A1 = 0, A2 = 0;
  for (uint64_t a2 = 2; a2 < T; a2 *= 2) {
    for (uint64_t a = a2; a < T; a *= 3) {
      /* q range: N < a q + 1 <= T */
      uint64_t qlo = (N - 1) / a + 1, qhi = (T - 1) / a;
      uint64_t s = S(a, qlo, qhi);
      A2 += s;
      if (a == a2) A1 += s;
      /* 3-smooth p - 1 */
      uint64_t p = a + 1;
      if (p > N && p <= T && mr_prime(p)) { A2++; if (a == a2) A1++; }
      if (a == a2) { /* q = 3 for A1 */
        uint64_t p3 = 3 * a + 1;
        if (p3 > N && p3 <= T && mr_prime(p3)) A1++;
      }
      if (a > T / 3) break;
    }
    if (a2 > T / 2) break;
  }
  printf("%llu %llu %llu %llu\n", (unsigned long long)N, (unsigned long long)H, (unsigned long long)A1, (unsigned long long)A2);
  return 0;
}
