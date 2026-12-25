/* cellsA.c -- Program A (bitset DP + adaptive dyadic subdivision).
   Exact greatest non-representable integer G(alpha,beta) for the multiset
   { floor(2^n alpha) } u { floor(2^n beta) }, n >= 0, uniformly on dyadic cells
   [K/2^d,(K+1)/2^d) x [M/2^d,(M+1)/2^d).
   Usage: cellsA d0 K0 K1 M0 M1 Dmax  > out
   Output lines:  L d K M g S W   (certified leaf: G = g on the whole cell)
                  U d K M g S W   (not certified at depth Dmax)
   All arithmetic is on integers; no floating point.                       */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static int Dmax;
static long nleaf = 0, nunc = 0, nnodes = 0;

/* dst = src | (src << s), for bit positions 0..nbits-1 (dst may not alias src) */
static void shift_or(uint64_t *dst, const uint64_t *src, long nw, long s) {
    long q = s >> 6; int r = s & 63;
    for (long i = 0; i < nw; i++) {
        uint64_t v = src[i];
        long j = i - q;
        if (j >= 0) {
            if (r == 0) v |= src[j];
            else {
                v |= src[j] << r;
                if (j - 1 >= 0) v |= src[j - 1] >> (64 - r);
            }
        }
        dst[i] = v;
    }
}
static inline int getbit(const uint64_t *P, long m) { return (P[m >> 6] >> (m & 63)) & 1; }

/* largest m in [1, S/2] with m not in P; 0 if none */
static long find_g(const uint64_t *P, long S) {
    long h = S / 2;
    for (long m = h; m >= 1; m--) {
        /* fast skip of full words */
        if ((m & 63) == 63 && P[m >> 6] == ~0ULL) { m -= 63; continue; }
        if (!getbit(P, m)) return m;
    }
    return 0;
}

static void dfs(int d, long K, long M, uint64_t *P, long S) {
    nnodes++;
    long g = find_g(P, S);
    long W = S - 2 * g - 2;               /* [g+1, S-g-1] is inside P */
    int geom = (K + 1 <= M) && (M + 1 <= 2 * K);   /* alpha<=beta<=2alpha on the cell */
    int c1 = (2 * K + 1 <= W + 1);         /* a_{d+1} <= 2K+1 <= W+1 */
    int c2 = (2 * M + 1 <= W + 2 * K + 1); /* b_{d+1} <= 2M+1 <= W + a_{d+1} + 1 */
    int c3 = (g < 2 * K);                  /* every unused term >= 2K > g */
    if (geom && c1 && c2 && c3) {
        printf("L %d %ld %ld %ld %ld %ld\n", d, K, M, g, S, W); nleaf++; return;
    }
    if (d >= Dmax) {
        /* lower bound: largest m in [1, min(2K-1,S)] not in P is a true exception */
        long lb = 0, top = (2 * K - 1 < S) ? 2 * K - 1 : S;
        for (long m = top; m >= 1; m--) if (!getbit(P, m)) { lb = m; break; }
        printf("U %d %ld %ld %ld %ld %ld %ld\n", d, K, M, g, S, W, lb); nunc++; return; }
    for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) {
        long K2 = 2 * K + i, M2 = 2 * M + j, S2 = S + K2 + M2;
        long nw = (S2 >> 6) + 1;
        uint64_t *T = calloc(nw, 8), *Q = calloc(nw, 8);
        memcpy(T, P, ((S >> 6) + 1) * 8);
        shift_or(Q, T, nw, K2);
        shift_or(T, Q, nw, M2);
        /* clear bits above S2 */
        int rr = (S2 & 63);
        if (rr != 63) T[nw - 1] &= (~0ULL) >> (63 - rr);
        free(Q);
        dfs(d + 1, K2, M2, T, S2);
        free(T);
    }
}

int main(int argc, char **argv) {
    if (argc < 7) { fprintf(stderr, "usage: d0 K0 K1 M0 M1 Dmax\n"); return 1; }
    int d0 = atoi(argv[1]); long K0 = atol(argv[2]), K1 = atol(argv[3]);
    long M0 = atol(argv[4]), M1 = atol(argv[5]); Dmax = atoi(argv[6]);
    for (long K = K0; K < K1; K++) for (long M = M0; M < M1; M++) {
        long terms[128]; int nt = 0; long S = 0;
        for (int n = 0; n <= d0; n++) {
            long a = K >> (d0 - n), b = M >> (d0 - n);
            terms[nt++] = a; terms[nt++] = b; S += a + b;
        }
        long nw = (S >> 6) + 1;
        uint64_t *P = calloc(nw, 8), *Q = calloc(nw, 8);
        P[0] = 1;
        for (int t = 0; t < nt; t++) { shift_or(Q, P, nw, terms[t]); memcpy(P, Q, nw * 8); }
        int rr = (S & 63);
        if (rr != 63) P[nw - 1] &= (~0ULL) >> (63 - rr);
        free(Q);
        dfs(d0, K, M, P, S);
        free(P);
    }
    fprintf(stderr, "nodes=%ld leaves=%ld uncertified=%ld\n", nnodes, nleaf, nunc);
    return 0;
}
