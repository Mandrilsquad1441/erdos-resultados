// Erdos #386, program 1: exhaustive scan of all pairs 2 <= k <= n/2, 4 <= n <= X,
// looking for binom(n,k) equal to a product of distinct consecutive primes.
// Enumeration: only k with v_2(binom(n,k)) <= 1 (Kummer: at most one carry when adding
// k and n-k in base 2).  These k are generated exactly:
//   no carry:  k is a submask of n;
//   one carry at bit i (n_i = 0, n_{i+1} = 1): k = (submask of n without bit i+1) | (1<<i).
// Filter: v_3, v_5, v_7 <= 1 via digit sums (Legendre/Kummer).  Survivors get the full test:
// exact factorisation of the numerator (n-k+1)...n with a smallest-prime-factor sieve, minus
// v_p(k!) (Legendre), all exponents must be 0/1 and the support must be gap-free in the primes.
// Usage: scan2 X     Output: every accepted pair and counters.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint32_t *spf;     // smallest prime factor
static uint32_t *pidx;    // pidx[p] = index of prime p (1-based) if p prime
static uint8_t *s3, *s5, *s7;
static int X;
static long long cand = 0, surv = 0, full = 0;
static int8_t *ex;        // exponent accumulator, indexed by prime
static uint32_t touched[1 << 20]; static int nt;

static int digsum(int x, int b) { int s = 0; while (x) { s += x % b; x /= b; } return s; }

static int vfact(int k, int p) { int v = 0; long long q = p; while (q <= k) { v += k / q; q *= p; } return v; }

static int full_test(int n, int k) {
    full++;
    nt = 0;
    int ok = 1;
    for (int t = n - k + 1; t <= n && ok; t++) {
        int m = t;
        while (m > 1) {
            int p = spf[m]; m /= p;
            if (ex[p] == 0) touched[nt++] = p;
            ex[p]++;
            if (ex[p] > 1 + vfact(k, p)) { ok = 0; break; }   // cannot be cancelled below 2
        }
    }
    uint32_t mn = 0xffffffffu, mx = 0; int cnt = 0;
    if (ok) {
        for (int a = 0; a < nt; a++) {
            int p = touched[a];
            int e = ex[p] - (p <= k ? vfact(k, p) : 0);
            if (e < 0 || e > 1) { ok = 0; break; }
            if (e == 1) { cnt++; if ((uint32_t)p < mn) mn = p; if ((uint32_t)p > mx) mx = p; }
        }
    }
    for (int a = 0; a < nt; a++) ex[touched[a]] = 0;
    if (!ok || cnt == 0) return 0;
    return (int)(pidx[mx] - pidx[mn] + 1) == cnt;
}

static int smallp[500], nsp = 0;
static inline void consider(int n, int k) {
    // k in [0,n]; restrict to 2 <= k <= n/2
    if (k < 2 || 2 * k > n) return;
    cand++;
    int j = n - k;
    if ((s3[k] + s3[j] - s3[n]) > 2) return;   // v_3 = (s3(k)+s3(j)-s3(n))/2 <= 1
    if ((s5[k] + s5[j] - s5[n]) > 4) return;
    if ((s7[k] + s7[j] - s7[n]) > 6) return;
    // extra Kummer filters for primes 11 <= p <= min(k, 3000): v_p(binom(n,k)) must be <= 1
    int lim = k < 3000 ? k : 3000;
    for (int a = 0; a < nsp && smallp[a] <= lim; a++) {
        int p = smallp[a];
        if (digsum(k, p) + digsum(j, p) - digsum(n, p) > p - 1) return;
    }
    surv++;
    if (full_test(n, k)) printf("FOUND n=%d k=%d\n", n, k);
}

int main(int argc, char **argv) {
    X = atoi(argv[1]);
    spf = calloc(X + 2, 4); pidx = calloc(X + 2, 4);
    s3 = malloc(X + 2); s5 = malloc(X + 2); s7 = malloc(X + 2); ex = calloc(X + 2, 1);
    for (int i = 2; i <= X; i++) if (!spf[i]) { for (long long j = i; j <= X; j += i) if (!spf[j]) spf[j] = i; }
    uint32_t c = 0; for (int i = 2; i <= X; i++) if (spf[i] == (uint32_t)i) pidx[i] = ++c;
    for (int p = 11; p <= 3000; p++) { int ok = 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) { ok = 0; break; } if (ok) smallp[nsp++] = p; }
    for (int i = 0; i <= X; i++) { s3[i] = digsum(i, 3); s5[i] = digsum(i, 5); s7[i] = digsum(i, 7); }
    for (int n = 4; n <= X; n++) {
        // no carry: submasks of n
        for (int s = n;; s = (s - 1) & n) { consider(n, s); if (s == 0) break; }
        // exactly one carry at bit i
        for (int i = 0; i < 31; i++) {
            if (((n >> i) & 1) == 0 && ((n >> (i + 1)) & 1) == 1) {
                int base = n & ~(1 << (i + 1));
                for (int s = base;; s = (s - 1) & base) { consider(n, s | (1 << i)); if (s == 0) break; }
            }
        }
    }
    fprintf(stderr, "X=%d candidates(v2<=1)=%lld survivors(v_p<=1 for p<=7 and 11<=p<=min(k,3000))=%lld full_tests=%lld\n", X, cand, surv, full);
    printf("DONE X=%d candidates=%lld survivors=%lld\n", X, cand, surv);
    return 0;
}
