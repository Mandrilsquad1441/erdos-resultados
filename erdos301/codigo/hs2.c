/* hs2.c -- second, separately written check for exact.c's UNSAT answers.
 * Reads a family of subsets of {1..N} (one per line) and a budget h, and
 * decides whether some set H with |H| <= h meets every member of the family.
 * (If not, no subset of {1..N} of size >= N-h avoids containing a member.)
 *
 * Method: binary branching on one element at a time (element e goes into H, or
 * e is kept out of H), the element being the one that lies in the most sets
 * not yet hit.  Propagation: a set not yet hit with exactly one allowed element
 * forces that element into H.  Bound: a set of pairwise disjoint not-yet-hit
 * sets (restricted to allowed elements) needs that many more elements; the
 * packing is built greedily in input order after sorting by size once.
 *
 * usage: hs2 N h < family.txt
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXS 300000
static int nset, N, h;
static uint64_t S0[MAXS], S1[MAXS];       /* bitset over elements 0..127 */
static long long nodes;

static int cmpsz(const void *x, const void *y) {
    int i = *(const int *)x, j = *(const int *)y;
    int a = __builtin_popcountll(S0[i]) + __builtin_popcountll(S1[i]);
    int b = __builtin_popcountll(S0[j]) + __builtin_popcountll(S1[j]);
    return a - b;
}

/* state: chosen (in H) and banned (not in H) as two-word bitsets */
static int solve(uint64_t c0, uint64_t c1, uint64_t b0, uint64_t b1, int used) {
    nodes++;
    for (;;) {
        /* propagation + check */
        int changed = 0, allhit = 1;
        for (int i = 0; i < nset; i++) {
            if ((S0[i] & c0) | (S1[i] & c1)) continue;
            uint64_t f0 = S0[i] & ~b0, f1 = S1[i] & ~b1;
            int c = __builtin_popcountll(f0) + __builtin_popcountll(f1);
            if (c == 0) return 0;
            allhit = 0;
            if (c == 1) {
                if (used >= h) return 0;
                c0 |= f0; c1 |= f1; used++; changed = 1;
            }
        }
        if (allhit) return 1;
        if (!changed) break;
    }
    if (used >= h) return 0;
    /* packing bound (sets are stored sorted by size) */
    uint64_t u0 = 0, u1 = 0; int pk = 0;
    static int cnt[128];
    memset(cnt, 0, sizeof cnt);
    for (int i = 0; i < nset; i++) {
        if ((S0[i] & c0) | (S1[i] & c1)) continue;
        uint64_t f0 = S0[i] & ~b0, f1 = S1[i] & ~b1;
        if (!((f0 & u0) | (f1 & u1))) { u0 |= f0; u1 |= f1; pk++; }
        for (uint64_t x = f0; x; x &= x - 1) cnt[__builtin_ctzll(x)]++;
        for (uint64_t x = f1; x; x &= x - 1) cnt[64 + __builtin_ctzll(x)]++;
    }
    if (used + pk > h) return 0;
    int e = -1, best = 0;
    for (int v = 0; v < 128; v++) if (cnt[v] > best) { best = cnt[v]; e = v; }
    if (e < 0) return 0;
    uint64_t m0 = e < 64 ? (1ULL << e) : 0, m1 = e >= 64 ? (1ULL << (e - 64)) : 0;
    if (solve(c0 | m0, c1 | m1, b0, b1, used + 1)) return 1;
    return solve(c0, c1, b0 | m0, b1 | m1, used);
}

int main(int argc, char **argv) {
    N = atoi(argv[1]); h = atoi(argv[2]);
    char line[4096];
    static uint64_t T0[MAXS], T1[MAXS];
    while (fgets(line, sizeof line, stdin)) {
        char *p = line; int v, off; uint64_t a0 = 0, a1 = 0; int any = 0;
        while (sscanf(p, "%d%n", &v, &off) == 1) {
            if (v < 1 || v > N || v > 127) { fprintf(stderr, "bad element %d\n", v); return 1; }
            if (v < 64) a0 |= 1ULL << v; else a1 |= 1ULL << (v - 64);
            any = 1; p += off;
        }
        if (any) { T0[nset] = a0; T1[nset] = a1; nset++; }
    }
    int *idx = malloc(sizeof(int) * nset);
    for (int i = 0; i < nset; i++) idx[i] = i;
    memcpy(S0, T0, sizeof(uint64_t) * nset); memcpy(S1, T1, sizeof(uint64_t) * nset);
    qsort(idx, nset, sizeof(int), cmpsz);
    for (int i = 0; i < nset; i++) { S0[i] = T0[idx[i]]; S1[i] = T1[idx[i]]; }
    int r = solve(0, 0, 0, 0, 0);
    printf("hs2 N=%d sets=%d budget=%d: %s (nodes=%lld)\n", N, nset, h,
           r ? "A HITTING SET EXISTS" : "NO HITTING SET OF THIS SIZE", nodes);
    return 0;
}
