/* sweep_a.c  --  Erdos #711, program A (sequential sweep with an incrementally
 * maintained maximum matching).
 *
 * For n and a window length t (t <= 127) decide, for every start a in
 * [a0, a1), whether the window W(a) = {a, a+1, ..., a+t-1} contains distinct
 * integers x_1..x_n with k | x_k (a system of distinct representatives, SDR).
 * Windows without an SDR ("deficient") are printed.
 *
 * The bipartite graph: moduli k = 1..n on the left, positions of the window on
 * the right, k -- x iff k | x.  A matching is kept from one window to the next:
 * when the window moves from a to a+1, position a leaves; if it was matched to
 * a modulus k, k is re-matched by an augmenting path search (Kuhn).  By Berge's
 * theorem the matching is maximum after each step, so W(a) is deficient iff the
 * matching does not cover all moduli.
 *
 * usage: sweep_a n t a0 a1      (a0, a1 decimal, a0 < a1)
 * The divisibility pattern of W(a) depends only on a mod lcm(1..n), so a full
 * period [a0, a0 + lcm(1..n)) covers every window.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef unsigned __int128 u128;

static int n, t;
static uint64_t a;                 /* current window start                    */
static u128 FREE;                  /* bit j set: position a+j free           */
static u128 FULL;                  /* bits 0..t-1                            */
static int owner[128];             /* owner[(x)&127] = modulus at x, or 0    */
static uint64_t pos[200];          /* pos[k] = absolute position of k        */
static int matched[200];
static u128 vis;                   /* positions visited in the current DFS   */

/* bitmask of offsets j in [0,t) with k | a+j; MM[k][r] for r = a mod k */
static u128 *MM[200];
static void init_masks(void) {
    for (int k = 1; k <= n; k++) {
        MM[k] = (u128 *)malloc(sizeof(u128) * (size_t)k);
        for (int r = 0; r < k; r++) {
            u128 m = 0;
            for (int j = 0; j < t; j++) if ((r + j) % k == 0) m |= ((u128)1) << j;
            MM[k][r] = m;
        }
    }
}
static inline u128 mult_mask(int k) { return MM[k][a % (uint64_t)k]; }

static inline int lowbit(u128 m) {
    uint64_t lo = (uint64_t)m;
    if (lo) return __builtin_ctzll(lo);
    return 64 + __builtin_ctzll((uint64_t)(m >> 64));
}

static inline int highbit(u128 m) {
    uint64_t hi = (uint64_t)(m >> 64);
    if (hi) return 127 - __builtin_clzll(hi);
    return 63 - __builtin_clzll((uint64_t)m);
}

static inline void place(int k, int j) {
    uint64_t x = a + (uint64_t)j;
    pos[k] = x; matched[k] = 1;
    owner[x & 127] = k;
    FREE &= ~(((u128)1) << j);
}

/* Kuhn augmenting path from modulus k (k currently unmatched). */
static int augment(int k) {
    u128 m = mult_mask(k);
    u128 f = m & FREE;
    if (f) { place(k, highbit(f)); return 1; }
    u128 c = m & ~vis;
    while ((c &= ~vis)) {
        int j = lowbit(c);
        vis |= ((u128)1) << j;
        uint64_t x = a + (uint64_t)j;
        int k2 = owner[x & 127];
        if (k2 == 0) { place(k, j); return 1; }   /* not reached: free j is caught above */
        /* Kuhn: try to move k2 to another position not yet visited */
        if (augment(k2)) { place(k, j); return 1; }
    }
    return 0;
}

static int full_match(void) {
    int ok = 1;
    for (int k = n; k >= 1; k--) if (!matched[k]) { vis = 0; if (!augment(k)) ok = 0; }
    return ok;
}

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: %s n t a0 a1\n", argv[0]); return 1; }
    n = atoi(argv[1]); t = atoi(argv[2]);
    uint64_t a0 = strtoull(argv[3], 0, 10), a1 = strtoull(argv[4], 0, 10);
    if (t < 1 || t > 127 || n < 1 || n > 199 || a1 <= a0) { fprintf(stderr, "bad args\n"); return 1; }
    FULL = (t == 128) ? ~(u128)0 : ((((u128)1) << t) - 1);
    a = a0; FREE = FULL;
    init_masks();
    memset(owner, 0, sizeof owner); memset(matched, 0, sizeof matched);
    uint64_t ndef = 0, naug = 0;
    int unm = 0;                                  /* number of unmatched moduli */
    if (!full_match()) {
        printf("DEFICIENT a=%llu\n", (unsigned long long)a); ndef++;
    }
    for (int k = 1; k <= n; k++) if (!matched[k]) unm++;
    for (;;) {
        /* move from a to a+1 */
        uint64_t xo = a;
        int ko = owner[xo & 127];
        owner[xo & 127] = 0;
        a++;
        if (a >= a1) break;
        FREE = (FREE >> 1) | (((u128)1) << (t - 1));
        if (ko) {
            matched[ko] = 0;
            /* fast path: a free multiple of ko */
            u128 f = mult_mask(ko) & FREE;
            if (f) place(ko, highbit(f));
            else { naug++; vis = 0; if (!augment(ko)) unm++; }
        }
        if (unm) {
            /* re-try every unmatched modulus */
            unm = 0;
            for (int k = n; k >= 1; k--) if (!matched[k]) { vis = 0; if (!augment(k)) unm++; }
            if (unm) {
                ndef++;
                if (ndef <= 2000000) printf("DEFICIENT a=%llu unmatched=%d\n", (unsigned long long)a, unm);
            }
        }
    }
    printf("DONE n=%d t=%d a0=%llu a1=%llu deficient=%llu augment_calls=%llu\n", n, t,
           (unsigned long long)a0, (unsigned long long)a1, (unsigned long long)ndef, (unsigned long long)naug);
    return 0;
}
