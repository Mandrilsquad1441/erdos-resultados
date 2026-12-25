// Erdos #1143, method B (independent of the cyclic scan): fixed window, search over residues.
// CRT: as s runs over Z/M (M = p_1...p_u), the vector (-s mod p_i) runs over ALL residue vectors, so
//   F_L = min over (r_1..r_u) of #{ 0 <= n < L : n = r_i (mod p_i) for some i }.
// Depth-first search over r_1, r_2, ... (primes ascending) with bitmasks.  The covered set only grows
// along a branch, so a branch is abandoned for window j as soon as its covered count is >= best_j.
// best_j starts at (greedy upper bound)+1, hence the final best_j is the exact minimum and the stored
// residue vector attains it.  Output also gives s = CRT(-r_i) so that the witness can be recounted.
// usage: dfsB2 u      (u <= 30)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static const int PR[30] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113};
#define WMAX 18
#define NL 8
typedef struct { uint64_t w[WMAX]; } mask;
static mask cls[30][113];
static int W, u, L[NL], best[NL], res[30], bestres[NL][30];
static int lw[NL]; static uint64_t lm[NL];   // window j = words 0..lw[j]-1 full, plus word lw[j] & lm[j]
static unsigned long long nodes = 0;
static inline void counts(const mask *c, int *out) {
    int cum[WMAX + 1]; cum[0] = 0;
    for (int k = 0; k < W; k++) cum[k+1] = cum[k] + __builtin_popcountll(c->w[k]);
    for (int j = 0; j < NL; j++) out[j] = cum[lw[j]] + (lm[j] ? __builtin_popcountll(c->w[lw[j]] & lm[j]) : 0);
}
static void dfs(int d, const mask *C, unsigned alive) {
    int p = PR[d];
    for (int r = 0; r < p; r++) {
        mask D; for (int k = 0; k < W; k++) D.w[k] = C->w[k] | cls[d][r].w[k];
        res[d] = r; nodes++;
        int c[NL]; counts(&D, c);
        unsigned a2 = 0;
        for (int j = 0; j < NL; j++) if ((alive >> j & 1) && c[j] < best[j]) a2 |= 1u << j;
        if (!a2) continue;
        if (d == u - 1) {
            for (int j = 0; j < NL; j++) if (a2 >> j & 1) { best[j] = c[j]; memcpy(bestres[j], res, sizeof res); }
        } else dfs(d + 1, &D, a2);
    }
}
static uint64_t rng = 88172645463325252ULL;
static uint64_t xr(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
int main(int argc, char **argv) {
    u = atoi(argv[1]);
    int P = PR[u-1];
    int LL[NL] = {2*P+1, (5*P)/2, 3*P, 4*P, 5*P, 6*P, 8*P, 10*P};
    memcpy(L, LL, sizeof L);
    W = (L[NL-1] + 63) / 64; if (W > WMAX) return 1;
    memset(cls, 0, sizeof cls);
    for (int i = 0; i < u; i++) for (int n = 0; n < L[NL-1]; n++) cls[i][n % PR[i]].w[n >> 6] |= 1ULL << (n & 63);
    for (int j = 0; j < NL; j++) { lw[j] = L[j] >> 6; lm[j] = (L[j] & 63) ? ((1ULL << (L[j] & 63)) - 1) : 0; }
    for (int j = 0; j < NL; j++) {           // greedy upper bounds with random tie-breaking
        best[j] = L[j] + 1;
        for (int t = 0; t < 3000; t++) {
            mask C; memset(&C, 0, sizeof C);
            for (int i = 0; i < u; i++) {
                int bc = 1 << 30, br = 0, ties = 0, c[NL];
                for (int r = 0; r < PR[i]; r++) {
                    mask D; for (int k = 0; k < W; k++) D.w[k] = C.w[k] | cls[i][r].w[k];
                    counts(&D, c);
                    if (c[j] < bc) { bc = c[j]; br = r; ties = 1; }
                    else if (c[j] == bc) { ties++; if (xr() % ties == 0) br = r; }
                }
                for (int k = 0; k < W; k++) C.w[k] |= cls[i][br].w[k];
            }
            int c[NL]; counts(&C, c);
            if (c[j] + 1 < best[j]) best[j] = c[j] + 1;
        }
    }
    printf("u=%d P=%d greedy:", u, P);
    for (int j = 0; j < NL; j++) printf(" %d", best[j] - 1);
    printf("\n"); fflush(stdout);
    mask Z; memset(&Z, 0, sizeof Z);
    dfs(0, &Z, (1u << NL) - 1);
    printf("u=%d nodes=%llu\n", u, nodes);
    for (int j = 0; j < NL; j++) {
        // CRT: s = -r_i (mod p_i), built incrementally with 128-bit arithmetic
        unsigned __int128 s = 0, M = 1;
        for (int i = 0; i < u; i++) {
            int p = PR[i], t = (p - bestres[j][i]) % p;
            while ((int)(s % p) != t) s += M;
            M *= p;
        }
        char buf[64]; int n = 0; unsigned __int128 v = s; if (!v) buf[n++] = '0';
        while (v) { buf[n++] = '0' + (int)(v % 10); v /= 10; }
        printf("u=%d L=%d F=%d s=", u, L[j], best[j]);
        while (n) putchar(buf[--n]);
        printf(" residues:");
        for (int i = 0; i < u; i++) printf(" %d", bestres[j][i]);
        printf("\n");
    }
    return 0;
}
