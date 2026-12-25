/* q33b.c -- second, independently written exact solver for the finite square-complement problem.
 *
 *   Question decided: is there D subset of {0,...,N}, |D| <= k, with {0,...,N} subset of D + {m^2 : m >= 0}?
 *
 * Method (deliberately different from q33a):
 *   - plain recursion F(U, r) = "the target set U can be covered by r translates of the squares";
 *     NO forbidden-offset bookkeeping: every offset 0..N is always available, so F depends only on (U, r)
 *     and failures can be cached in a (lossy) transposition table keyed by (U, r).
 *   - branching target: uncovered t with the fewest useful offsets, ties -> SMALLEST t;
 *     its offsets are tried in INCREASING order of value.
 *   - lower bounds used for pruning (each one is a valid lower bound for the minimum number of
 *     translates needed to cover U):
 *       L1 counting: the r best translates cover at most the r largest values |S_d ∩ U|;
 *       L2 packing : targets whose offset sets are pairwise disjoint need different translates
 *                    (greedy, targets scanned in decreasing order of value);
 *       L3 dual    : start from z_t = 1/max_d |S_d ∩ U| (d over offsets of t), then raise the z_t greedily
 *                    (targets in decreasing order) while sum_{t in S_d ∩ U} z_t <= 1 for every d;
 *                    by LP weak duality every cover has >= sum z_t translates. Exact integer arithmetic.
 * Usage: q33b N k        or     q33b -t K   (threshold table)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#ifndef NW
#define NW 8
#endif
#define NMAX (64 * NW - 1)
#define UNIT 5354228880LL   /* lcm(1,...,23): 1/c is exact for c <= 23 = floor(sqrt(511)) + 1 */

typedef uint64_t word;
static int n;                       /* targets and offsets are 0..n */
static word S[NMAX + 1][NW];        /* S[d] : targets d + m^2 <= n */
static int nofs[NMAX + 1];          /* number of offsets of target t: floor(sqrt t) + 1 */
static int ofs[NMAX + 1][24];       /* the offsets t - j^2 of target t */
static long long visited;

/* ---------- lossy transposition table of failures ---------- */
#ifndef TBITS
#define TBITS 22
#endif
typedef struct { word key[NW]; int r; } entry;
static entry *table;
static uint64_t hashU(const word *U, int r) {
    (void)r;   /* the slot depends on U only; the entry keeps the largest r proved insufficient for U */
    uint64_t h = 0x9E3779B97F4A7C15ULL;
    for (int i = 0; i < NW; i++) { h ^= U[i]; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33; }
    return h;
}
static int known_fail(const word *U, int r) {
    entry *e = &table[hashU(U, r) & ((1u << TBITS) - 1)];
    /* a failure with r' >= r implies failure with r */
    if (e->r < r) return 0;
    for (int i = 0; i < NW; i++) if (e->key[i] != U[i]) return 0;
    return 1;
}
static void store_fail(const word *U, int r) {
    entry *e = &table[hashU(U, r) & ((1u << TBITS) - 1)];
    int same = 1; for (int i = 0; i < NW; i++) if (e->key[i] != U[i]) { same = 0; break; }
    if (same && e->r >= r) return;          /* already know a stronger failure for this U */
    memcpy(e->key, U, sizeof e->key); e->r = r;   /* otherwise overwrite (lossy cache) */
}
/* soundness: a hit requires an identical U and a stored r >= the queried r; F(U, r') false implies
   F(U, r) false for r <= r'. Overwriting entries only loses hits. */

static int isqrt_(int x) { int s = 0; while ((s + 1) * (s + 1) <= x) s++; return s; }

static void build(int N) {
    n = N;
    memset(S, 0, sizeof S);
    for (int d = 0; d <= n; d++) for (int m = 0; d + m * m <= n; m++) { int t = d + m * m; S[d][t >> 6] |= (word)1 << (t & 63); }
    for (int t = 0; t <= n; t++) { nofs[t] = isqrt_(t) + 1; for (int j = 0; j < nofs[t]; j++) ofs[t][j] = t - j * j; }
}

static int path[64], best[64], bestlen;

static int F(const word *U, int r, int depth) {
    int empty = 1; for (int i = 0; i < NW; i++) if (U[i]) { empty = 0; break; }
    if (empty) { bestlen = depth; memcpy(best, path, sizeof(int) * depth); return 1; }
    if (r <= 0) return 0;
    if (known_fail(U, r)) return 0;
    visited++;
    int c[NMAX + 1];
    int total = 0, nt = 0, tg[NMAX + 1];
    for (int i = 0; i < NW; i++) total += __builtin_popcountll(U[i]);
    int freq[25] = {0};
    for (int d = 0; d <= n; d++) {
        int v = 0; for (int i = 0; i < NW; i++) v += __builtin_popcountll(S[d][i] & U[i]);
        c[d] = v; freq[v]++;
    }
    /* L1 */
    { int cap = 0, left = r; for (int v = 24; v >= 1 && left > 0; v--) { int take = freq[v] < left ? freq[v] : left; cap += take * v; left -= take; }
      if (cap < total) { store_fail(U, r); return 0; } }
    /* list the uncovered targets in decreasing order, compute useful-offset counts */
    int pick = -1, pickcnt = 1 << 30;
    for (int t = n; t >= 0; t--) if ((U[t >> 6] >> (t & 63)) & 1) {
        tg[nt++] = t;
        int k = nofs[t];              /* every offset of an uncovered target t covers t, so all are useful */
        if (k < pickcnt || (k == pickcnt)) { pickcnt = k; pick = t; }   /* scanning downward: ties -> smallest t */
    }
    /* L2: greedy packing, targets in decreasing order */
    {
        word used[NW]; memset(used, 0, sizeof used); int p = 0;
        for (int a = 0; a < nt; a++) {
            int t = tg[a], clash = 0;
            for (int j = 0; j < nofs[t]; j++) { int d = ofs[t][j]; if ((used[d >> 6] >> (d & 63)) & 1) { clash = 1; break; } }
            if (!clash) { p++; for (int j = 0; j < nofs[t]; j++) { int d = ofs[t][j]; used[d >> 6] |= (word)1 << (d & 63); } }
        }
        if (p > r) { store_fail(U, r); return 0; }
    }
    /* L3: dual feasible z, exact integers in units of 1/UNIT */
    {
        static long long room[NMAX + 1];
        long long z[NMAX + 1], sum = 0;
        for (int d = 0; d <= n; d++) room[d] = UNIT;
        for (int a = 0; a < nt; a++) {
            int t = tg[a], mx = 0;
            for (int j = 0; j < nofs[t]; j++) if (c[ofs[t][j]] > mx) mx = c[ofs[t][j]];
            z[a] = UNIT / mx;
        }
        for (int a = 0; a < nt; a++) { int t = tg[a]; for (int j = 0; j < nofs[t]; j++) room[ofs[t][j]] -= z[a]; sum += z[a]; }
        for (int a = 0; a < nt; a++) {
            int t = tg[a]; long long add = UNIT;
            for (int j = 0; j < nofs[t]; j++) if (room[ofs[t][j]] < add) add = room[ofs[t][j]];
            if (add > 0) { for (int j = 0; j < nofs[t]; j++) room[ofs[t][j]] -= add; sum += add; }
        }
        if (sum > (long long)r * UNIT) { store_fail(U, r); return 0; }
    }
    /* branch: offsets of the chosen target in increasing order (j from largest to 0) */
    for (int j = nofs[pick] - 1; j >= 0; j--) {
        int d = ofs[pick][j];
        word V[NW]; for (int i = 0; i < NW; i++) V[i] = U[i] & ~S[d][i];
        path[depth] = d;
        if (F(V, r - 1, depth + 1)) return 1;
    }
    store_fail(U, r);
    return 0;
}

static int check(int N, const int *D, int k) {      /* direct check by integer square roots */
    for (int t = 0; t <= N; t++) {
        int ok = 0;
        for (int i = 0; i < k && !ok; i++) if (D[i] >= 0 && D[i] <= N && D[i] <= t) { int s = isqrt_(t - D[i]); if (s * s == t - D[i]) ok = 1; }
        if (!ok) return 0;
    }
    return 1;
}

static int run(int N, int k, long long *nodes) {
    if (N > NMAX) { fprintf(stderr, "N too large\n"); exit(2); }
    build(N);
    memset(table, 0, sizeof(entry) * (1u << TBITS));
    for (size_t i = 0; i < (1u << TBITS); i++) table[i].r = -1;
    word U[NW]; memset(U, 0, sizeof U);
    for (int t = 0; t <= N; t++) U[t >> 6] |= (word)1 << (t & 63);
    visited = 0; bestlen = 0;
    int ok = F(U, k, 0);
    *nodes = visited;
    return ok;
}

static void sortints(int *a, int m) { for (int i = 1; i < m; i++) { int v = a[i], j = i - 1; while (j >= 0 && a[j] > v) { a[j + 1] = a[j]; j--; } a[j + 1] = v; } }

int main(int argc, char **argv) {
    table = calloc((size_t)1 << TBITS, sizeof(entry));
    if (!table) return 3;
    if (argc == 3 && !strcmp(argv[1], "-t")) {
        int K = atoi(argv[2]), N = 0;
        for (int k = 1; k <= K; k++) {
            long long nd, fe = 0; int wit[64], wl = 0; time_t t0 = time(NULL);
            for (;;) {
                if (!run(N, k, &nd)) break;
                fe += nd; memcpy(wit, best, sizeof(int) * bestlen); wl = bestlen;
                if (!check(N, wit, wl)) { printf("CHECK FAILED\n"); return 1; }
                N++;
            }
            sortints(wit, wl);
            printf("k=%d last_coverable_N=%d first_uncoverable_N=%d nodes_infeasible=%lld nodes_feasible=%lld wall=%lds D={",
                   k, N - 1, N, nd, fe, (long)(time(NULL) - t0));
            for (int i = 0; i < wl; i++) printf("%d%s", wit[i], i + 1 < wl ? "," : "");
            printf("}\n"); fflush(stdout);
        }
        return 0;
    }
    if (argc != 3) { fprintf(stderr, "usage: q33b N k | q33b -t K\n"); return 1; }
    int N = atoi(argv[1]), k = atoi(argv[2]); long long nd;
    clock_t c0 = clock();
    int ok = run(N, k, &nd);
    double sec = (double)(clock() - c0) / CLOCKS_PER_SEC;
    if (ok) {
        memcpy(path, best, sizeof(int) * bestlen); sortints(path, bestlen);
        printf("N=%d k=%d COVERABLE nodes=%lld cpu=%.2fs check=%d D={", N, k, nd, sec, check(N, path, bestlen));
        for (int i = 0; i < bestlen; i++) printf("%d%s", path[i], i + 1 < bestlen ? "," : "");
        printf("}\n");
    } else printf("N=%d k=%d NOT_COVERABLE nodes=%lld cpu=%.2fs\n", N, k, nd, sec);
    return 0;
}
