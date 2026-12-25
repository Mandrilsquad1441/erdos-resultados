/* sweep_b.c  --  Erdos #711, program B (written separately from sweep_a.c).
 *
 * Every window W(s) = {s, ..., s+t-1} is tested FROM SCRATCH:
 *   1. a greedy assignment (moduli n, n-1, ..., 1, each to its leftmost free
 *      multiple); if it succeeds, W(s) has an SDR;
 *   2. otherwise an exact maximum bipartite matching by BFS augmenting paths
 *      (Edmonds-Karp style, explicit adjacency lists) decides.
 * Windows whose maximum matching is < n are printed (deficient windows).
 *
 * Symmetry: k | x iff k | -x, so W(s) is deficient iff W(1-t-s) is.  With
 * L = lcm(1..n) (even), every residue class mod L has s or 1-t-s congruent to
 * an integer in [s0, s0 + L/2 + 2], s0 = floor((1-t)/2) - 1.  We sweep
 * s = L + s0, ..., L + s0 + L/2 + 2 (shifted by L to stay nonnegative), or a
 * sub-range given on the command line.
 *
 * usage: sweep_b n t L [lo hi]    (lo, hi = offsets in [0, L/2+3) of the sweep)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAXN 64
#ifdef MASK64
typedef uint64_t mask_t;     /* enough when t <= 64 */
#else
typedef unsigned __int128 mask_t;
#endif
#define MAXT 128

static int n, t;
static int res[MAXN + 1];               /* res[k] = s mod k */

/* exact matching: positions 0..t-1, moduli 1..n */
static int matchL[MAXN + 1];            /* modulus -> position or -1 */
static int matchR[MAXT];                /* position -> modulus or 0 */

static int adj(int k, int *out) {       /* positions j with k | s+j */
    int c = 0;
    int j = (k - res[k]) % k;
    for (; j < t; j += k) out[c++] = j;
    return c;
}

static int exact_matching(void) {
    int lists[MAXN + 1][MAXT];
    int deg[MAXN + 1];
    for (int k = 1; k <= n; k++) { deg[k] = adj(k, lists[k]); matchL[k] = -1; }
    for (int j = 0; j < t; j++) matchR[j] = 0;
    int size = 0;
    for (int root = 1; root <= n; root++) {
        /* BFS over moduli from root; parent pointers through positions */
        int queue[MAXN + 1], qh = 0, qt = 0;
        int prevpos[MAXN + 1];          /* position through which modulus was reached */
        int seenK[MAXN + 1];
        int fromK[MAXT];                /* modulus from which position was reached */
        memset(seenK, 0, sizeof seenK);
        for (int j = 0; j < t; j++) fromK[j] = 0;
        queue[qt++] = root; seenK[root] = 1; prevpos[root] = -1;
        int endpos = -1;
        while (qh < qt && endpos < 0) {
            int k = queue[qh++];
            for (int i = 0; i < deg[k]; i++) {
                int j = lists[k][i];
                if (fromK[j]) continue;
                fromK[j] = k;
                if (matchR[j] == 0) { endpos = j; break; }
                int k2 = matchR[j];
                if (!seenK[k2]) { seenK[k2] = 1; prevpos[k2] = j; queue[qt++] = k2; }
            }
        }
        if (endpos < 0) continue;
        /* flip the path */
        int j = endpos;
        while (j >= 0) {
            int k = fromK[j];
            int pj = matchL[k];
            matchL[k] = j; matchR[j] = k;
            j = (k == root) ? -1 : pj;
        }
        size++;
    }
    return size;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s n t L [lo hi]\n", argv[0]); return 1; }
    n = atoi(argv[1]); t = atoi(argv[2]);
    uint64_t L = strtoull(argv[3], 0, 10);
    if (n < 1 || n > MAXN || t < 1 || t > 127 || (L & 1)) { fprintf(stderr, "bad args\n"); return 1; }
    /* check L is a multiple of every k <= n */
    for (int k = 1; k <= n; k++) if (L % k) { fprintf(stderr, "L not divisible by %d\n", k); return 1; }
    int64_t s0 = (int64_t)((1 - t) >= 0 ? (1 - t) / 2 : -((t - 1 + 1) / 2)) - 1; /* floor((1-t)/2) - 1 */
    uint64_t span = L / 2 + 3;
    uint64_t lo = 0, hi = span;
    if (argc >= 6) { lo = strtoull(argv[4], 0, 10); hi = strtoull(argv[5], 0, 10); if (hi > span) hi = span; }
    uint64_t sstart = (uint64_t)((int64_t)L + s0) + lo, send = (uint64_t)((int64_t)L + s0) + hi;

    /* masks for the greedy step */
    static mask_t MM[MAXN + 1][MAXN];
    for (int k = 1; k <= n; k++)
        for (int r = 0; r < k; r++) {
            mask_t m = 0;
            for (int j = 0; j < t; j++) if ((r + j) % k == 0) m |= (mask_t)1 << j;
            MM[k][r] = m;
        }
    mask_t FULL = (t >= (int)(8 * sizeof(mask_t))) ? ~(mask_t)0 : (((mask_t)1 << t) - 1);
    if (t > (int)(8 * sizeof(mask_t))) { fprintf(stderr, "t too large for mask type\n"); return 1; }
    for (int k = 1; k <= n; k++) res[k] = (int)(sstart % (uint64_t)k);

    uint64_t ndef = 0, nexact = 0;
    for (uint64_t s = sstart; s < send; s++) {
        mask_t fr = FULL;
        int ok = 1;
        for (int k = n; k >= 1; k--) {
            mask_t m = MM[k][res[k]] & fr;
            if (!m) { ok = 0; break; }
            fr &= ~(m & (~m + 1));
        }
        if (!ok) {
            nexact++;
            if (exact_matching() < n) {
                ndef++;
                if (ndef <= 2000000) printf("DEFICIENT s=%llu\n", (unsigned long long)s);
            }
        }
        for (int k = 1; k <= n; k++) { int v = res[k] + 1; res[k] = (v == k) ? 0 : v; }
    }
    printf("DONE n=%d t=%d L=%llu range=[%llu,%llu) deficient=%llu exact_calls=%llu\n", n, t,
           (unsigned long long)L, (unsigned long long)sstart, (unsigned long long)send,
           (unsigned long long)ndef, (unsigned long long)nexact);
    return 0;
}
