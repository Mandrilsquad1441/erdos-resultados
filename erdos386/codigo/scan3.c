// Erdos #386, program 2 (written separately from scan2.c, different enumeration and test).
// All pairs 4 <= n <= X, 2 <= k <= n/2.  Enumerates exactly the k with v_3(binom(n,k)) <= 1,
// i.e. at most one carry when adding k and n-k in base 3:
//   no carry: every base-3 digit k_t <= n_t;
//   one carry at digit i: n_i <= 1, k_i in [n_i+1, 2], n_{i+1} >= 1, k_{i+1} in [0, n_{i+1}-1],
//   all other digits k_t <= n_t.
// Then v_2 <= 1 by popcounts, v_p <= 1 by Legendre's formula for primes 5 <= p <= min(k,3000),
// then a full test: every prime factor of the numerator (via a largest-prime-factor sieve),
// sorted, multiplicities minus v_p(k!) must all be 1, and the support must be gap-free
// (pi(max) - pi(min) + 1 = number of primes in the support).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static int X;
static uint32_t *lpf, *pic;
static uint8_t *b2;   // b2[x] = number of 1 bits of x (built by b2[x] = b2[x>>1] + (x&1))
static int plist[1000], npl;
static long long ncand = 0, nsurv = 0;
static uint32_t buf[1 << 22];

static inline int legendre_binom(int n, int k, int p) {
    // v_p(C(n,k)) = sum_i floor(n/p^i) - floor(k/p^i) - floor((n-k)/p^i)   (32-bit arithmetic)
    int v = 0, q = p, j = n - k;
    for (;;) { v += n / q - k / q - j / q; if (v > 1 || q > n / p) break; q *= p; }
    return v;
}
static int legendre_fact(long long k, long long p) { int v = 0; long long q = p; while (q <= k) { v += (int)(k / q); q *= p; } return v; }

static int cmpu(const void *a, const void *b) { uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return x < y ? -1 : x > y; }

static int fulltest(int n, int k) {
    int m = 0;
    for (int t = n - k + 1; t <= n; t++) { int x = t; while (x > 1) { uint32_t p = lpf[x]; if (m >= (1 << 22)) { printf("UNRESOLVED n=%d k=%d\n", n, k); return 0; } buf[m++] = p; x /= p; } }
    qsort(buf, m, 4, cmpu);
    int cnt = 0; uint32_t lo = 0, hi = 0;
    for (int a = 0; a < m;) {
        int b = a; while (b < m && buf[b] == buf[a]) b++;
        int e = (b - a) - legendre_fact(k, buf[a]);
        if (e > 1) return 0;
        if (e == 1) { if (cnt == 0) lo = buf[a]; hi = buf[a]; cnt++; }
        a = b;
    }
    if (cnt == 0) return 0;
    return (int)(pic[hi] - pic[lo] + 1) == cnt;
}

static inline void check(int n, int k) {
    if (k < 2 || 2 * k > n) return;
    ncand++;
    int j = n - k;
    if (b2[k] + b2[j] - b2[n] > 1) return;   // v_2 = number of binary carries
    for (int a = 0; a < npl && plist[a] <= k; a++) if (legendre_binom(n, k, plist[a]) > 1) return;
    nsurv++;
    if (fulltest(n, k)) printf("FOUND n=%d k=%d\n", n, k);
}

static int dg[20], nd, carry_at;
static long long pw[21], lowmin[21];
static int nn, half;
// top-down generation (digit nd-1 first); prune once the value with the smallest possible
// remaining digits already exceeds n/2.
static void gen(int t, long long val) {
    if (t < 0) { check(nn, (int)val); return; }
    int lo = 0, hi = dg[t];
    if (t == carry_at) { lo = dg[t] + 1; hi = 2; }
    else if (t == carry_at + 1) { lo = 0; hi = dg[t] - 1; }
    if (t == 0) {   // last digit: no recursion
        for (int d = lo; d <= hi; d++) { long long v = val + d; if (v > half) break; check(nn, (int)v); }
        return;
    }
    for (int d = lo; d <= hi; d++) {
        long long v = val + d * pw[t];
        if (v + lowmin[t] > half) break;
        gen(t - 1, v);
    }
}

int main(int argc, char **argv) {
    X = atoi(argv[1]);
    lpf = calloc(X + 2, 4); pic = calloc(X + 2, 4);
    for (int p = 2; p <= X; p++) if (!lpf[p]) for (long long m = p; m <= X; m += p) lpf[m] = p;  // last write = largest prime
    uint32_t c = 0; for (int x = 0; x <= X; x++) { if (x >= 2 && lpf[x] == (uint32_t)x) c++; pic[x] = c; }
    b2 = malloc(X + 2); b2[0] = 0; for (int x = 1; x <= X; x++) b2[x] = b2[x >> 1] + (x & 1);
    for (int p = 5; p <= 3000; p++) { int ok = 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) ok = 0; if (ok) plist[npl++] = p; }
    pw[0] = 1; for (int i = 1; i <= 20; i++) pw[i] = pw[i - 1] * 3;
    for (nn = 4; nn <= X; nn++) {
        nd = 0; int x = nn; while (x) { dg[nd++] = x % 3; x /= 3; }
        half = nn / 2;
        carry_at = -5; for (int t = 0; t <= nd; t++) lowmin[t] = 0;
        gen(nd - 1, 0);
        for (int i = 0; i + 1 < nd; i++) if (dg[i] <= 1 && dg[i + 1] >= 1) {
            carry_at = i;
            // lowmin[t] = minimal value of digits below t (only the carry digit has a positive minimum)
            for (int t = 0; t <= nd; t++) lowmin[t] = (i < t) ? (long long)(dg[i] + 1) * pw[i] : 0;
            gen(nd - 1, 0);
        }
    }
    fprintf(stderr, "X=%d candidates(v3<=1)=%lld survivors=%lld\n", X, ncand, nsurv);
    printf("DONE X=%d candidates=%lld survivors=%lld\n", X, ncand, nsurv);
    return 0;
}
