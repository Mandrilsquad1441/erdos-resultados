// Erdos #386, every k in [KMIN, KMAX]: program D4 (written separately from bloq3.c).
// Blocks are enumerated by their LARGEST prime p_b (increasing) and extended DOWNWARDS while
// P = p_a...p_b <= C(Y,KMAX).  For each block and each k:
//   (i)  (n-k+1)^k <= k! P = n(n-1)...(n-k+1) <= n^k, so n lies in [g, g+k-1], g = (k! P)^(1/k)
//        (computed with base-2 logarithms; floating slack 1e-10*g + 1e-6);
//   (ii) the prime p_b divides n(n-1)...(n-k+1), so n mod p_b < k (if p_b <= k the whole window is tested).
// The few integers satisfying (i), (ii), n >= max(p_b, 2k), n <= Y are tested exactly modulo
// M3 = 2^64-59 and M4 = 998244353; pairs passing both are printed as CAND (checked exactly later).
// Primes: plain segmented sieve of Eratosthenes over all integers.
// Usage: bloq4 Y KMIN KMAX
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
static const u64 M3 = 18446744073709551557ULL, M4 = 998244353ULL;
static inline u64 mul3(u64 a, u64 b) { return (u64)((u128)a * b % M3); }
static inline u64 mul4(u64 a, u64 b) { return (u64)((u128)a * b % M4); }
static u64 pw(u64 a, u64 e, u64 M) { u64 r = 1; a %= M; while (e) { if (e & 1) r = (u64)((u128)r * a % M); a = (u64)((u128)a * a % M); e >>= 1; } return r; }

static u64 Y; static int KMIN, KMAX;
static const double SLACK2 = 1.4426950408889634e-6;   // 1e-6 in natural-log units, as in bloq3
static double LF2[256], LC2[256]; static u64 I3[256], I4[256];
static long long blocks = 0, tested = 0, cands = 0;

static void exact(u64 n, int k, u64 R3, u64 R4, u64 pa, u64 pb, int len) {
    tested++;
    u64 c = I3[k]; for (int i = 0; i < k; i++) c = mul3(c, (n - i) % M3);
    if (c != R3) return;
    c = I4[k]; for (int i = 0; i < k; i++) c = mul4(c, (n - i) % M4);
    if (c != R4) return;
    cands++;
    printf("CAND n=%llu k=%d primes %llu..%llu len=%d\n", (unsigned long long)n, k, (unsigned long long)pa, (unsigned long long)pb, len);
}
static int k0;      // first k with L2 <= log2 C(Y,k) (L2 grows as the block is extended downwards)
static void handle(double L2, u64 R3, u64 R4, u64 pa, u64 pb, int len) {
    blocks++;
    while (k0 <= KMAX && L2 > LC2[k0] + SLACK2) k0++;
    for (int k = k0; k <= KMAX; k++) {
        double g = exp2((L2 + LF2[k]) / k), sl = 1e-10 * g + 1e-6;
        double lo = g - sl, hi = g + (k - 1) + sl;
        u64 low = (u64)(2 * k); if (pb > low) low = pb;
        if (hi < (double)low) break;
        u64 A = (u64)ceil(lo), B = (u64)floor(hi);
        if (A < low) A = low;
        if (B > Y) B = Y;
        if (A > B) continue;
        if (pb <= (u64)k) {                                  // residue test is empty: test the whole window
            for (u64 n = A; n <= B; n++) exact(n, k, R3, R4, pa, pb, len);
            continue;
        }
        for (u64 t = A / pb; t <= B / pb; t++) {            // residues n mod pb in [0, k-1]
            u64 s = t * pb, e = s + (u64)k - 1;
            if (s < A) s = A;
            if (e > B) e = B;
            for (u64 n = s; n <= e; n++) exact(n, k, R3, R4, pa, pb, len);
        }
    }
}
int main(int argc, char **argv) {
    Y = strtoull(argv[1], 0, 10); KMIN = atoi(argv[2]); KMAX = atoi(argv[3]);
    for (int k = 0; k <= KMAX; k++) {
        double f = 0; for (int i = 2; i <= k; i++) f += log2((double)i); LF2[k] = f;
        double s = 0; for (int i = 0; i < k; i++) s += log2((double)(Y - i)); LC2[k] = s - f;
        u64 a3 = 1, a4 = 1; for (int i = 2; i <= k; i++) { a3 = mul3(a3, i); a4 = mul4(a4, i); }
        I3[k] = pw(a3, M3 - 2, M3); I4[k] = pw(a4, M4 - 2, M4);
    }
    double LMAX2 = LC2[KMAX] + SLACK2;
    u64 R = 2; while (R * R <= Y) R++;
    uint8_t *sm = malloc(R + 1); memset(sm, 1, R + 1); sm[0] = sm[1] = 0;
    for (u64 i = 2; i * i <= R; i++) if (sm[i]) for (u64 j = i * i; j <= R; j += i) sm[j] = 0;
    u64 *sp = malloc(8 * (R + 1)); int ns = 0; for (u64 i = 2; i <= R; i++) if (sm[i]) sp[ns++] = i;
    enum { H = 4096 };
    static u64 hp[H]; static double hl[H]; long long cnt = 0;   // history of all primes so far (ring)
    const u64 W = 1 << 22; uint8_t *f = malloc(W); int maxlen = 0;
    for (u64 lo = 0; lo <= Y; lo += W) {
        u64 hi = lo + W - 1; if (hi > Y) hi = Y;
        memset(f, 1, hi - lo + 1);
        for (int i = 0; i < ns; i++) {
            u64 p = sp[i]; if (p * p > hi) break;
            u64 s = p * p; if (s < lo) s = (lo + p - 1) / p * p;
            for (u64 m = s; m <= hi; m += p) f[m - lo] = 0;
        }
        for (u64 x = lo; x <= hi; x++) {
            if (x < 2 || !f[x - lo]) continue;
            hp[cnt % H] = x; hl[cnt % H] = log2((double)x); cnt++;
            double L2 = 0; u64 R3 = 1, R4 = 1; k0 = KMIN;
            for (long long t = cnt - 1; t >= 0; t--) {          // extend the block downwards
                if (cnt - 1 - t >= H - 1) { fprintf(stderr, "history overflow\n"); return 1; }
                u64 q = hp[t % H];
                if (L2 + hl[t % H] > LMAX2) break;
                L2 += hl[t % H]; R3 = mul3(R3, q % M3); R4 = mul4(R4, q % M4);
                int len = (int)(cnt - t); if (len > maxlen) maxlen = len;
                handle(L2, R3, R4, q, x, len);
            }
        }
    }
    printf("DONE Y=%llu k=%d..%d primes=%lld blocks=%lld exact_tests=%lld cands=%lld maxlen=%d\n",
           (unsigned long long)Y, KMIN, KMAX, cnt, blocks, tested, cands, maxlen);
    return 0;
}
