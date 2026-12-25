// Erdos #386, fixed k in {3,4}: program D2 (written separately from deepk.c).
// Enumerates blocks by their LARGEST prime p_b (increasing), extending downwards through the
// previous primes while the product stays <= C(Y,k); for each block product P it finds the
// unique n with C(n,k) = P, if any, by integer binary search on n in [k, Y] (C(n,k) increases).
// Primes: plain segmented sieve of Eratosthenes on all integers (byte flags).
// Usage: deepk2 k Y
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
static int K; static u64 Y; static u128 B;
static u128 binom(u64 n) {   // C(n,K) for K in {3,4}, exact
    if (n < (u64)K) return 0;
    u128 r = (u128)n * (n - 1) / 2;
    r = r * (n - 2) / 3;
    if (K == 4) r = r * (n - 3) / 4;
    return r;
}
static long long blocks = 0, sols = 0;
static void solve(u128 P, u64 lo_p, u64 hi_p, int len) {
    blocks++;
    u64 lo = K, hi = Y;
    while (lo < hi) { u64 mid = lo + (hi - lo) / 2; if (binom(mid) < P) lo = mid + 1; else hi = mid; }
    if (binom(lo) == P && lo >= (u64)K + 2) {
        sols++;
        printf("SOL k=%d n=%llu primes %llu..%llu (%d primes)\n", K, (unsigned long long)lo, (unsigned long long)lo_p, (unsigned long long)hi_p, len);
    }
}
int main(int argc, char **argv) {
    K = atoi(argv[1]); Y = strtoull(argv[2], 0, 10); B = binom(Y);
    u64 R = 1; while (R * R <= Y) R++;
    uint8_t *small = malloc(R + 1); memset(small, 1, R + 1); small[0] = small[1] = 0;
    for (u64 i = 2; i * i <= R; i++) if (small[i]) for (u64 j = i * i; j <= R; j += i) small[j] = 0;
    u64 *sp = malloc(8 * (R + 1)); int ns = 0; for (u64 i = 2; i <= R; i++) if (small[i]) sp[ns++] = i;
    const u64 W = 1 << 23; uint8_t *f = malloc(W);
    u64 last[64]; int nl = 0;      // the most recent primes, last[0] = newest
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
            // x is the next prime: shift it in
            for (int t = (nl < 63 ? nl : 63); t > 0; t--) last[t] = last[t - 1];
            last[0] = x; if (nl < 64) nl++;
            u128 P = 1;
            for (int t = 0; t < nl; t++) {
                if (P > B / last[t]) break;
                P *= last[t];
                solve(P, last[t], x, t + 1);
            }
        }
    }
    fprintf(stderr, "k=%d Y=%llu blocks=%lld solutions=%lld\n", K, (unsigned long long)Y, blocks, sols);
    printf("DONE k=%d Y=%llu blocks=%lld solutions=%lld\n", K, (unsigned long long)Y, blocks, sols);
    return 0;
}
