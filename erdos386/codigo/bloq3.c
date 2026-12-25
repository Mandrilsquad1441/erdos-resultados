// Erdos #386, every k in [KMIN, KMAX]: program D3 (blocks ordered by their SMALLEST prime).
// If C(n,k) = p_a ... p_b with 2k <= n <= Y, then p_b <= n <= Y and P = p_a...p_b <= C(Y,k) <= C(Y,KMAX).
// For each block with log P <= log C(Y,KMAX) (+ slack) and each k, the unique real n with C(n,k) = P
// lies in a rigorous window:
//   g = (k! P)^(1/k),  m = n - (k-1)/2 satisfies  g <= m <= g + (k^2-1)/(12 g)   (AM-GM / Weierstrass,
//   valid when (k^3-k)/(24 m^2) <= 1/2), and always  g <= n <= g + k - 1.
// Floating error is absorbed by EPS = 1e-10*g + 1e-6 (the actual error is below 1e-11*g).
// Integers in the window with 2k <= n <= Y and n >= p_b are tested exactly modulo M1 = 2^61-1 and
// M2 = 10^9+7; pairs passing both are printed as CAND and checked with exact integers afterwards.
// Usage: bloq3 Y KMIN KMAX
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
static const u64 M1 = (1ULL << 61) - 1, M2 = 1000000007ULL;
static u64 mulm1(u64 a, u64 b) { u128 z = (u128)a * b; u64 lo = (u64)(z & M1), hi = (u64)(z >> 61); u64 r = lo + hi; if (r >= M1) r -= M1; return r; }
static u64 mulm2(u64 a, u64 b) { return (u64)((u128)a * b % M2); }
static u64 powm1(u64 a, u64 e) { u64 r = 1; while (e) { if (e & 1) r = mulm1(r, a); a = mulm1(a, a); e >>= 1; } return r; }
static u64 powm2(u64 a, u64 e) { u64 r = 1; while (e) { if (e & 1) r = mulm2(r, a); a = mulm2(a, a); e >>= 1; } return r; }

static u64 Y; static int KMIN, KMAX;
static double LF[200], LCY[200]; static u64 IF1[200], IF2[200];
// ---- primes in order: odd-only segmented sieve ----
static u64 *base; static int nbase; static uint8_t *seg; static const u64 SEG = 1 << 22; static u64 seglo = 1, segpos = 0; static int first = 1;
static void sieve_segment(void) {
    memset(seg, 1, SEG);
    for (int i = 1; i < nbase; i++) {
        u64 p = base[i]; if (p * p >= seglo + 2 * SEG) break;
        u64 s = p * p; if (s < seglo) { s = (seglo + p - 1) / p * p; if (s % 2 == 0) s += p; }
        for (u64 m = s; m < seglo + 2 * SEG; m += 2 * p) seg[(m - seglo) / 2] = 0;
    }
    segpos = 0;
}
static u64 next_prime(void) {
    if (first) { first = 0; return 2; }
    for (;;) {
        while (segpos < SEG) { u64 x = seglo + 2 * segpos; int ok = seg[segpos]; segpos++; if (x > Y) return 0; if (x >= 3 && ok) return x; }
        seglo += 2 * SEG; sieve_segment();
    }
}
#define RING 1024
static u64 ring[RING]; static double rlog[RING]; static int rhead = 0, rcount = 0, exhausted = 0;
static inline int getp(int i, u64 *p, double *lp) {
    while (rcount <= i && !exhausted) { u64 q = next_prime(); if (!q) { exhausted = 1; break; } int t = (rhead + rcount) & (RING - 1); ring[t] = q; rlog[t] = log((double)q); rcount++; }
    if (i >= rcount) return 0;
    int t = (rhead + i) & (RING - 1); *p = ring[t]; *lp = rlog[t]; return 1;
}
static long long nblocks = 0, nwin = 0, nmod = 0, ncand = 0;
static void test_n(u64 n, int k, u64 P1, u64 P2, u64 pa, u64 pb, int len) {
    nmod++;
    u64 c1 = IF1[k];
    for (int i = 0; i < k; i++) c1 = mulm1(c1, (n - i) % M1);
    if (c1 != P1) return;
    u64 c2 = IF2[k];
    for (int i = 0; i < k; i++) c2 = mulm2(c2, (n - i) % M2);
    if (c2 != P2) return;
    ncand++;
    printf("CAND n=%llu k=%d primes %llu..%llu len=%d\n", (unsigned long long)n, k, (unsigned long long)pa, (unsigned long long)pb, len);
}
static int kstart;   // smallest k with L <= log C(Y,k); L only grows while a block is extended
static void block(double L, u64 P1, u64 P2, u64 pa, u64 pb, int len) {
    nblocks++;
    while (kstart <= KMAX && L > LCY[kstart] + 1e-6) kstart++;   // for smaller k, n would exceed Y
    for (int k = kstart; k <= KMAX; k++) {
        double g = exp((L + LF[k]) / k);
        double eps = 1e-10 * g + 1e-6;
        double lo, hi;
        if (g >= 5000.0) { lo = g + (k - 1) / 2.0 - eps; hi = g + (k - 1) / 2.0 + ((double)k * k - 1) / (12.0 * g) + eps; }
        else { lo = g - eps; hi = g + k - 1 + eps; }
        u64 nmin = pb > (u64)(2 * k) ? pb : (u64)(2 * k);
        if (hi < (double)nmin) break;                      // larger k only lowers n (and raises 2k)
        u64 a = (u64)ceil(lo), b = (u64)floor(hi);
        if (a < nmin) a = nmin;
        if (b > Y) b = Y;
        if (a > b) continue;
        nwin++;
        for (u64 n = a; n <= b; n++) test_n(n, k, P1, P2, pa, pb, len);
    }
}
int main(int argc, char **argv) {
    Y = strtoull(argv[1], 0, 10); KMIN = atoi(argv[2]); KMAX = atoi(argv[3]);
    for (int k = 0; k <= KMAX; k++) {
        LF[k] = lgamma(k + 1.0);
        double s = 0; for (int i = 0; i < k; i++) s += log((double)(Y - i)); LCY[k] = s - LF[k];
        u64 f1 = 1, f2 = 1; for (int i = 2; i <= k; i++) { f1 = mulm1(f1, i); f2 = mulm2(f2, i); }
        IF1[k] = powm1(f1, M1 - 2); IF2[k] = powm2(f2, M2 - 2);
    }
    double LMAX = LCY[KMAX] + 1e-6;
    u64 L = (u64)sqrt((double)Y) + 2;
    uint8_t *c = calloc(L + 1, 1); base = malloc(8 * (L + 1)); nbase = 0;
    for (u64 i = 2; i <= L; i++) if (!c[i]) { base[nbase++] = i; for (u64 j = i * i; j <= L; j += i) c[j] = 1; }
    seg = malloc(SEG); sieve_segment();
    long long nstart = 0; int maxlen = 0;
    for (;;) {
        u64 pa; double la;
        if (!getp(0, &pa, &la)) break;
        nstart++;
        double Lp = 0; u64 P1 = 1, P2 = 1; kstart = KMIN;
        for (int i = 0;; i++) {
            u64 pb; double lb;
            if (!getp(i, &pb, &lb)) break;
            if (Lp + lb > LMAX) break;
            if (i >= RING - 2) { fprintf(stderr, "ring overflow\n"); return 1; }
            Lp += lb; P1 = mulm1(P1, pb % M1); P2 = mulm2(P2, pb % M2);
            if (i + 1 > maxlen) maxlen = i + 1;
            block(Lp, P1, P2, pa, pb, i + 1);
        }
        rhead = (rhead + 1) & (RING - 1); rcount--;
    }
    printf("DONE Y=%llu k=%d..%d start_primes=%lld blocks=%lld windows=%lld modtests=%lld cands=%lld maxlen=%d\n",
           (unsigned long long)Y, KMIN, KMAX, nstart, nblocks, nwin, nmod, ncand, maxlen);
    return 0;
}
