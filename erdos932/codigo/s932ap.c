// Erdos #932 witness search (lane W11-01, Claude Opus 5.5).
// Idea: if c-a, c, c+a are all B-smooth then n1 = c^2 - a^2 = (c-a)(c+a) and n2 = c^2 are
// two B-smooth integers at distance a^2.  If the prime gap (p,q) containing both has length
// g = q - p > max(P+(c-a), P+(c), P+(c+a)), then p is a "good" prime (OEIS A387863).
// Usage: s932ap C0 W B AMAX [ALLOWBIG]
//   ALLOWBIG=1: above psi_13 the 13-base test is used only as a probable-prime screen (prime
//   decisions there are NOT proofs; endpoints must be certified separately, e.g. pock932.py).
//   A failed strong test always proves compositeness.
//   scans centers c in [C0, C0+W), smoothness bound B (<= 2000), offsets 1..AMAX.
// Arithmetic: c^2 < 2^127 is handled with unsigned __int128; primality of p and q is decided
// by strong Miller-Rabin to the 13 prime bases 2..41, which is a proof below
// psi_13 = 3317044064679887385961981 (Sorenson-Webster 2017); larger values are refused.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;

static int primes[400], np = 0;           // primes <= 2000 (actually up to B)
static int smallp[400], nsp = 0;          // primes <= 2000 for trial division
static const char *PSI13 = "3317044064679887385961981";

static u128 parse_u128(const char *s) { u128 r = 0; while (*s) r = r * 10 + (u128)(*s++ - '0'); return r; }
static void print_u128(FILE *f, u128 x) {
  char buf[64]; int i = 63; buf[i] = 0;
  if (x == 0) { fputs("0", f); return; }
  while (x) { buf[--i] = '0' + (int)(x % 10); x /= 10; }
  fputs(buf + i, f);
}
// (a*b) mod n for n < 2^96 and a,b < n: Horner on 32-bit chunks of b.
static u128 mulmod(u128 a, u128 b, u128 n) {
  u128 r = 0;
  for (int sh = 96; sh >= 0; sh -= 32) {
    u64 chunk = (u64)((b >> sh) & 0xffffffffULL);
    r = ((r << 32) + a * chunk) % n;   // r<2^96 -> r<<32 < 2^128; a*chunk < 2^128 ; need sum < 2^128
  }
  return r;
}
static u128 powmod(u128 a, u128 e, u128 n) {
  u128 r = 1 % n; a %= n;
  while (e) { if (e & 1) r = mulmod(r, a, n); a = mulmod(a, a, n); e >>= 1; }
  return r;
}
static int sprp(u128 n, u64 a) {   // strong probable prime to base a, n odd > a
  u128 d = n - 1; int s = 0;
  while ((d & 1) == 0) { d >>= 1; s++; }
  u128 x = powmod(a, d, n);
  if (x == 1 || x == n - 1) return 1;
  for (int i = 1; i < s; i++) { x = mulmod(x, x, n); if (x == n - 1) return 1; if (x == 1) return 0; }
  return 0;
}
static const u64 MRB[13] = {2,3,5,7,11,13,17,19,23,29,31,37,41};
static u128 psi13; static int allowbig = 0; static u128 lim95;
// returns 1 prime, 0 composite (rigorous for n < psi13)
static int is_prime_u128(u128 n) {
  if (n < 2) return 0;
  for (int i = 0; i < nsp && smallp[i] < 200; i++) { u64 p = smallp[i]; if (n % p == 0) return n == p; }
  if (n >= lim95) { fprintf(stderr, "n >= 2^95, refusing\n"); exit(3); }
  if (n >= psi13 && !allowbig) { fprintf(stderr, "n >= psi13, refusing\n"); exit(3); }
  if (!sprp(n, 2)) return 0;
  for (int i = 1; i < 13; i++) if (!sprp(n, MRB[i])) return 0;
  return 1;
}
static int lpf_u64(u64 x, int B) {   // largest prime factor if x is B-smooth, else 0
  int lp = 1;
  for (int i = 0; i < nsp && smallp[i] <= B; i++) {
    u64 p = smallp[i];
    if (x % p == 0) { lp = (int)p; do x /= p; while (x % p == 0); }
    if (x == 1) break;
  }
  return x == 1 ? lp : 0;
}
// number of m in (p,q) whose prime factors are all < g ; also returns list
static int count_smooth_in_gap(u128 p, u128 q, int g) {
  int cnt = 0;
  for (u128 m = p + 1; m < q; m++) {
    u128 x = m;
    for (int i = 0; i < nsp && smallp[i] < g; i++) { u64 r = smallp[i]; while (x % r == 0) x /= r; if (x == 1) break; }
    if (x == 1) cnt++;
  }
  return cnt;
}

int main(int argc, char **argv) {
  if (argc < 5) { fprintf(stderr, "usage: %s C0 W B AMAX\n", argv[0]); return 1; }
  u64 C0 = strtoull(argv[1], 0, 10), W = strtoull(argv[2], 0, 10);
  int B = atoi(argv[3]), AMAX = atoi(argv[4]);
  psi13 = parse_u128(PSI13); lim95 = ((u128)1) << 95;
  if (argc > 5) allowbig = atoi(argv[5]);
  { static char sv[2001]; memset(sv, 1, sizeof sv);
    for (int i = 2; i <= 2000; i++) if (sv[i]) { smallp[nsp++] = i; if (i <= B) primes[np++] = i; for (int j = i * i; j <= 2000; j += i) sv[j] = 0; } }
  if (B > 2000 || AMAX < 1 || C0 <= (u64)AMAX + 1) { fprintf(stderr, "bad args\n"); return 1; }
  const u64 S = 1u << 20;
  uint16_t *acc = malloc(sizeof(uint16_t) * (S + 2 * AMAX + 8));
  uint16_t *pf = malloc(sizeof(uint16_t) * (S + 2 * AMAX + 8));
  uint16_t wlog[400]; for (int i = 0; i < np; i++) wlog[i] = (uint16_t)floor(log2((double)primes[i]) * 256.0);
  u64 ncand = 0, nsmooth = 0, nwit = 0, ncent = 0;
  for (u64 b = C0; b < C0 + W; b += S) {
    u64 len = (b + S <= C0 + W) ? S : (C0 + W - b);
    u64 lo = b - AMAX, tot = len + 2 * (u64)AMAX;           // sieve [lo, lo+tot)
    memset(acc, 0, sizeof(uint16_t) * tot);
    u64 hi = lo + tot;
    for (int i = 0; i < np; i++) {
      u64 p = primes[i]; uint16_t w = wlog[i];
      for (u64 q = p; q < hi; q *= p) {
        u64 st = ((lo + q - 1) / q) * q - lo;
        for (u64 x = st; x < tot; x += q) acc[x] += w;
        if (q > hi / p) break;
      }
    }
    int thr = (int)floor(256.0 * log2((double)lo)) - 41 - 128;
    for (u64 x = 0; x < tot; x++) {
      if (acc[x] >= thr) { int l = lpf_u64(lo + x, B); pf[x] = (uint16_t)l; } else pf[x] = 0;
    }
    for (u64 x = AMAX; x < AMAX + len; x++) {
      if (!pf[x]) continue;
      nsmooth++;
      for (int a = 1; a <= AMAX; a++) {
        if (!pf[x - a] || !pf[x + a]) continue;
        ncand++;
        u64 c = lo + x;
        int Pm = pf[x]; if (pf[x - a] > Pm) Pm = pf[x - a]; if (pf[x + a] > Pm) Pm = pf[x + a];
        u128 N2 = (u128)c * c, N1 = N2 - (u128)a * a;
        int need = Pm; if (a * a + 1 > need) need = a * a + 1;   // need g > need
        // no prime strictly between N1 and N2
        int ok = 1;
        for (u128 m = N1 + 1; m < N2; m++) if (is_prime_u128(m)) { ok = 0; break; }
        if (!ok) continue;
        u128 q = N2 + 1; while (!is_prime_u128(q)) q++;
        u128 lim = q - (u128)need;        // need p < q - need, i.e. g > need
        u128 p = N1 - 1; int good = 1;
        while (!is_prime_u128(p)) { if (p <= lim) { /* keep going: p must be < lim; fine */ } p--; }
        if (!(p < lim)) good = 0;
        if (!good) continue;
        int g = (int)(q - p);
        int cnt = count_smooth_in_gap(p, q, g);
        nwit++;
        printf("W c=%llu a=%d Pmax=%d p=", (unsigned long long)c, a, Pm); print_u128(stdout, p);
        printf(" q="); print_u128(stdout, q); printf(" g=%d n1=", g); print_u128(stdout, N1);
        printf(" n2="); print_u128(stdout, N2);
        printf(" P(c-a)=%d P(c)=%d P(c+a)=%d count=%d%s\n", pf[x - a], pf[x], pf[x + a], cnt, (q >= psi13) ? " PRP-endpoints" : "");
        fflush(stdout);
      }
    }
    ncent += len;
  }
  fprintf(stderr, "done centers=%llu smooth=%llu cand=%llu witnesses=%llu\n",
          (unsigned long long)ncent, (unsigned long long)nsmooth, (unsigned long long)ncand, (unsigned long long)nwit);
  printf("END centers=%llu smooth=%llu cand=%llu witnesses=%llu\n",
         (unsigned long long)ncent, (unsigned long long)nsmooth, (unsigned long long)ncand, (unsigned long long)nwit);
  return 0;
}
