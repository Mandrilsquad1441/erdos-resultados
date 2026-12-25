// Erdos #386, fixed k in {3,4}: program D1 (block enumeration, increasing start prime).
// Every solution C(n,k) = p_a p_{a+1} ... p_b with n <= Y has all p_i <= n <= Y and product
// <= C(Y,k).  We enumerate every block of consecutive primes p_a..p_b with p_b <= Y and product
// P <= C(Y,k), and solve C(n,k) = P exactly:
//   k = 3:  m^3 - m = 6P with m = n-1 (m from a floating cube root, then exact check of m-2..m+2);
//   k = 4:  24P + 1 = u^2 with u = n^2-3n+1, then (2n-3)^2 = 4u+5 (exact integer square roots).
// Primes come from a segmented odd-only sieve into a ring buffer.
// Usage: deepk k Y      (k=3: Y <= 1e10;  k=4: Y <= 1e9)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;

static int K; static u64 Y; static u128 BOUND;
// ---- segmented sieve producing primes in order ----
static u64 *base; static int nbase;
static u64 seglo = 0; static uint8_t *seg; static u64 SEG = 1 << 24; static u64 segpos = 0, seghi = 0; static int first = 1;
static void sieve_segment(void) {
    // segment covers odd numbers in [seglo, seglo + 2*SEG)
    memset(seg, 1, SEG);
    for (int i = 1; i < nbase; i++) {           // skip p = 2
        u64 p = base[i]; if (p * p >= seglo + 2 * SEG) break;
        u64 start = p * p; if (start < seglo) { start = (seglo + p - 1) / p * p; if (start % 2 == 0) start += p; }
        for (u64 m = start; m < seglo + 2 * SEG; m += 2 * p) seg[(m - seglo) / 2] = 0;
    }
    seghi = seglo + 2 * SEG; segpos = 0;
}
static u64 next_prime(void) {          // returns successive primes 2,3,5,...; 0 when > Y
    if (first) { first = 0; return 2; }
    for (;;) {
        while (segpos < SEG) {
            u64 x = seglo + 2 * segpos; int isp = seg[segpos]; segpos++;
            if (x > Y) return 0;
            if (x >= 3 && isp) return x;
        }
        seglo += 2 * SEG; sieve_segment();
    }
}
static u64 ring[256]; static int rhead = 0, rcount = 0; static int exhausted = 0;
static u64 getp(int i) {   // i-th prime after the current start (0 = start)
    while (rcount <= i && !exhausted) { u64 p = next_prime(); if (!p) { exhausted = 1; break; } ring[(rhead + rcount) & 255] = p; rcount++; }
    if (i >= rcount) return 0;
    return ring[(rhead + i) & 255];
}
static u128 isqrt128(u128 v) {
    u128 r = (u128)sqrtl((long double)v);
    while (r * r > v) r--;
    while ((r + 1) * (r + 1) <= v) r++;
    return r;
}
static long long nblocks = 0, nsol = 0;
static void test(u128 P, u64 pa, u64 pb, int len) {
    nblocks++;
    if (K == 3) {
        u128 t = 6 * P;
        long double c = cbrtl((long double)t);
        u128 m0 = (u128)c;
        for (u128 m = (m0 > 3 ? m0 - 2 : 1); m <= m0 + 2; m++) {
            if (m * m * m - m == t) { u64 n = (u64)(m + 1); if (n >= 5 && n <= Y) { nsol++; printf("SOL k=3 n=%llu primes %llu..%llu (%d primes)\n", (unsigned long long)n, (unsigned long long)pa, (unsigned long long)pb, len); } }
        }
    } else {
        u128 v = 24 * P + 1, u = isqrt128(v);
        if (u * u != v) return;
        u128 w = 4 * u + 5, s = isqrt128(w);
        if (s * s != w || (s + 3) % 2) return;
        u64 n = (u64)((s + 3) / 2);
        if (n >= 6 && n <= Y) { nsol++; printf("SOL k=4 n=%llu primes %llu..%llu (%d primes)\n", (unsigned long long)n, (unsigned long long)pa, (unsigned long long)pb, len); }
    }
}
int main(int argc, char **argv) {
    K = atoi(argv[1]); Y = strtoull(argv[2], 0, 10);
    if (K == 3) BOUND = (u128)Y * (Y - 1) * (Y - 2) / 6;
    else BOUND = (u128)Y * (Y - 1) / 2 * (Y - 2) / 3 * (Y - 3) / 4;   // exact: C(Y,4)
    u64 L = (u64)sqrtl((long double)Y) + 2;
    uint8_t *c = calloc(L + 1, 1); base = malloc(8 * (L + 1)); nbase = 0;
    for (u64 i = 2; i <= L; i++) if (!c[i]) { base[nbase++] = i; for (u64 j = i * i; j <= L; j += i) c[j] = 1; }
    seg = malloc(SEG); seglo = 1; sieve_segment();  // odd numbers from 1
    long long nstart = 0;
    for (;;) {
        u64 pa = getp(0); if (!pa) break;
        nstart++;
        u128 P = 1;
        for (int i = 0;; i++) {
            u64 pb = getp(i);
            if (!pb) break;
            if (P > BOUND / pb) break;
            P *= pb;
            test(P, pa, pb, i + 1);
        }
        rhead = (rhead + 1) & 255; rcount--;   // advance start prime
    }
    fprintf(stderr, "k=%d Y=%llu start_primes=%lld blocks=%lld solutions=%lld\n", K, (unsigned long long)Y, nstart, nblocks, nsol);
    printf("DONE k=%d Y=%llu start_primes=%lld blocks=%lld solutions=%lld\n", K, (unsigned long long)Y, nstart, nblocks, nsol);
    return 0;
}
