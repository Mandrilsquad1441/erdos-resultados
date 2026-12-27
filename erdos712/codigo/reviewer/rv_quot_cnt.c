/* rv_quot.c -- Reviewer (Claude Opus 5.5), TEAM-712. Independent quotient enumerator.
 *
 * Question: can an N-vertex graph G (N odd, D=(N-1)/2) with
 *   - all degrees D                      (D even), or
 *   - N-1 degrees D and one degree D-1   (D odd; the D+1 case is the complement)
 * and no induced C5 be written as G = Q[G_1..G_k] (Q on k labelled vertices, G_i on n_i>=1 vertices)?
 * Then vertex v in part i has degree deg_{G_i}(v) + s_i,  s_i = sum_{j~i} n_j, so
 *   G_i is (D - s_i)-regular, or (special part) has n_i-1 vertices of degree D-s_i and one of D-s_i-1.
 * G is C5-free iff Q and all G_i are C5-free (C5 is prime; a module meets a C5 in 0,1 or 5 vertices).
 *
 * Part-existence table (parts have n <= 26), verified constructively by controls.py except the five
 * non-existent types, which come from the literature: (5,2), (13,6) regular; ((7,3)),((11,5)),((15,7)).
 *
 * Enumeration (different order from the solver: sizes first as a NON-INCREASING partition, then
 * labelled Q by DFS over the pairs in row-major order with interval pruning on s_i).
 * Each feasible (Q, sorted sizes) stands for multinomial(k; multiplicities) labelled (Q, composition)
 * pairs, so the printed labelled counts are counts of pairs (Q on [k], composition n of N), with the
 * special part determined (it is unique when it exists: parity of s_i separates the two kinds).
 *
 * Usage: rv_quot N kmin kmax [print_solutions] [c5prune] [twinfree] [presym]
 * twinfree (k>=3): discard Q with two parts having equal neighbourhoods outside the pair (merge argument).
 * presym: inside each block of equal sizes starting at A, adjacency vectors to parts 0..A-1 are
 *   lexicographically non-increasing (block-by-block sorting shows every solution has such a relabelling).
 * When twinfree/presym are on, the labelled multinomial counts are meaningless; use sortedreps.
 * With c5prune=1 the DFS discards Q as soon as a decided 5-set induces C5; then only the columns
 * c5freeQ / SOLUTIONS are meaningful (degfeas and partsexist then count C5-free Q only).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int N, D, NEEDSPECIAL, K, PRINT;
static int p[32];             /* sizes, non-increasing */
static int adj[32];           /* bitmask adjacency of Q */
static int s[32], remw[32];   /* decided neighbour weight, undecided weight */
static int lo[32], hi[32];
static int kind[32];          /* 1 regular-ok, 2 special-ok */
static int nspecial;
static unsigned long long cnt_sorder, cnt_so_all, cnt_so_tf, cnt_sg_all, cnt_sg_tf;
static int twins(int a, int b);
static unsigned long long leaves, nodes;
static long double mult;      /* multinomial for current partition */
static long double cnt_deg, cnt_c5free, cnt_exist, cnt_sol;
static unsigned long long raw_deg, raw_c5free, raw_exist, raw_sol;

static int reg_ok(int n, int d) {          /* parity/range */
    if (d < 0 || d > n - 1) return 0;
    if ((n * d) % 2) return 0;
    return 1;
}
static int reg_exists(int n, int d) {
    if (!reg_ok(n, d)) return 0;
    if (n == 5 && d == 2) return 0;
    if (n == 13 && d == 6) return 0;
    if (n > 26) { fprintf(stderr, "part too large %d\n", n); exit(2); }
    return 1;
}
static int PLUS = 0;
static int minus_ok(int n, int d) {
    if (PLUS) {   /* n-1 vertices of degree d, one of degree d+1 */
        if (n == 1) return d == -1;
        if (n % 2 == 0 || d % 2 == 0) return 0;
        if (d < 0 || d + 1 > n - 1) return 0;
        return 1;
    }        /* n-1 vertices of degree d, one of degree d-1 */
    if (n == 1) return d == 1;
    if (n % 2 == 0 || d % 2 == 0) return 0;
    if (d < 1 || d > n - 2) return 0;
    return 1;
}
static int minus_exists(int n, int d) {
    if (!minus_ok(n, d)) return 0;
    if ((n == 7 && d == 3) || (n == 11 && d == 5) || (n == 15 && d == 7)) return 0;
    if (n > 26) { fprintf(stderr, "part too large %d\n", n); exit(2); }
    return 1;
}

static int q_has_c5(void) {
    int a, b, c, d, e;
    for (a = 0; a < K; a++) for (b = a + 1; b < K; b++) for (c = b + 1; c < K; c++)
    for (d = c + 1; d < K; d++) for (e = d + 1; e < K; e++) {
        int m = (1 << a) | (1 << b) | (1 << c) | (1 << d) | (1 << e);
        if (__builtin_popcount(adj[a] & m) == 2 && __builtin_popcount(adj[b] & m) == 2 &&
            __builtin_popcount(adj[c] & m) == 2 && __builtin_popcount(adj[d] & m) == 2 &&
            __builtin_popcount(adj[e] & m) == 2) return 1;
    }
    return 0;
}

static void leaf(void) {
    int i, ex = 1, c5;
    leaves++;
    if (NEEDSPECIAL && nspecial != 1) return;
    if (!NEEDSPECIAL && nspecial != 0) return;
    raw_deg++; cnt_deg += mult;
    { int x, o = 1, tw = 0, a2, b2;
      for (x = 1; x < K; x++) if (p[x] == p[x - 1] && s[x] > s[x - 1]) o = 0;
      for (a2 = 0; a2 < K && !tw; a2++) for (b2 = a2 + 1; b2 < K && !tw; b2++) if (twins(a2, b2)) tw = 1;
      if (o) { int sg = 0, z; for (z = 0; z < K; z++) if (kind[z] == 2 && p[z] == 1) sg = 1; cnt_so_all++; if (!tw || K < 3) cnt_so_tf++; if (sg) { cnt_sg_all++; if (!tw || K < 3) cnt_sg_tf++; } } }
    if (PRINT == 2) {
        printf("LEAF");
        for (i = 0; i < K; i++) printf(" %d%s", p[i], kind[i] == 2 ? "*" : "");
        printf(" |");
        for (i = 0; i < K; i++) { int j; printf(" "); for (j = 0; j < K; j++) printf("%d", (adj[i] >> j) & 1); }
        printf("\n");
    }
    for (i = 0; i < K; i++) {
        int d = D - s[i];
        if (kind[i] == 1) { if (!reg_exists(p[i], d)) ex = 0; }
        else { if (!minus_exists(p[i], d)) ex = 0; }
    }
    c5 = q_has_c5();
    if (!c5) { int x, o = 1; for (x = 1; x < K; x++) if (p[x] == p[x - 1] && s[x] > s[x - 1]) o = 0; if (o) cnt_sorder++; }
    if (!c5) { raw_c5free++; cnt_c5free += mult; }
    if (ex) { raw_exist++; cnt_exist += mult; }
    if (ex && !c5) {
        raw_sol++; cnt_sol += mult;
        if (PRINT) {
            printf("SOL k=%d:", K);
            for (i = 0; i < K; i++) printf(" %s(%d,%d)%s", kind[i] == 2 ? "((" : "", p[i], D - s[i], kind[i] == 2 ? "))" : "");
            printf("  Q:");
            for (i = 0; i < K; i++) { int j; printf(" "); for (j = 0; j < K; j++) printf("%d", (adj[i] >> j) & 1); }
            printf("\n");
        }
    }
}

/* classify a finished vertex; return 0 if impossible */
static int finish(int i) {
    int d = D - s[i];
    if (reg_ok(p[i], d)) { kind[i] = 1; return 1; }
    if (NEEDSPECIAL && minus_ok(p[i], d) && nspecial == 0) { kind[i] = 2; nspecial++; return 1; }
    return 0;
}

static int C5PRUNE = 0, TWINFREE = 0, PRESYM = 0, SORDERLEAF = 0;
static int bstart[32];        /* first index of the block of equal sizes containing x */
/* twin test: vertices a<b both complete */
int twins(int a, int b) {
    int m = ~((1 << a) | (1 << b));
    return (adj[a] & m) == (adj[b] & m);
}
/* PRESYM: inside a block [A,..], adjacency vectors to [0,A) (vertex 0 most significant) non-increasing.
   Called right after pair (r,x) is decided, r < A = bstart[x], x-1 in the same block: 1 = prune. */
static int pre_violation(int r, int x) {
    int diff;
    if (x - 1 < bstart[x] || r >= bstart[x]) return 0;
    diff = (adj[x - 1] ^ adj[x]) & ((2 << r) - 1);
    if (!diff) return 0;
    return (adj[x] >> __builtin_ctz(diff)) & 1;
}
/* 1 if some 5-set {a<b<c<i, j} induces C5 (all its pairs are decided once pair (i,j) is) */
static int new_c5(int i, int j) {
    int a, b, c;
    for (a = 0; a < i; a++) for (b = a + 1; b < i; b++) for (c = b + 1; c < i; c++) {
        int m = (1 << a) | (1 << b) | (1 << c) | (1 << i) | (1 << j);
        if (__builtin_popcount(adj[a] & m) == 2 && __builtin_popcount(adj[b] & m) == 2 &&
            __builtin_popcount(adj[c] & m) == 2 && __builtin_popcount(adj[i] & m) == 2 &&
            __builtin_popcount(adj[j] & m) == 2) return 1;
    }
    return 0;
}
static void dfs(int i, int j) {
    nodes++;
    if (j >= K) {               /* row i complete */
        int ok = finish(i);
        if (!ok) return;
        if (TWINFREE && K >= 3) {
            int a, bad = 0;
            for (a = 0; a < i && !bad; a++) if (twins(a, i)) bad = 1;
            if (i + 1 >= K - 1) for (a = 0; a < K - 1 && !bad; a++) if (twins(a, K - 1)) bad = 1;
            if (bad) { if (kind[i] == 2) nspecial--; return; }
        }
        if (i + 1 >= K - 1) {   /* last vertex K-1 is also complete now */
            if (K - 1 > i) {
                int ok2 = finish(K - 1);
                if (ok2) leaf();
                if (ok2 && kind[K - 1] == 2) nspecial--;
            } else leaf();
        } else dfs(i + 1, i + 2);
        if (kind[i] == 2) nspecial--;
        return;
    }
    /* decide pair (i,j) */
    remw[i] -= p[j]; remw[j] -= p[i];
    /* option 1: edge */
    s[i] += p[j]; s[j] += p[i];
    if (s[i] <= hi[i] && s[j] <= hi[j] && s[i] + remw[i] >= lo[i] && s[j] + remw[j] >= lo[j]) {
        adj[i] |= 1 << j; adj[j] |= 1 << i;
        if ((!C5PRUNE || !new_c5(i, j)) && !(PRESYM && pre_violation(i, j))) dfs(i, j + 1);
        adj[i] &= ~(1 << j); adj[j] &= ~(1 << i);
    }
    s[i] -= p[j]; s[j] -= p[i];
    /* option 2: non-edge */
    if (s[i] + remw[i] >= lo[i] && s[j] + remw[j] >= lo[j]) { if ((!C5PRUNE || !new_c5(i, j)) && !(PRESYM && pre_violation(i, j))) dfs(i, j + 1); }
    remw[i] += p[j]; remw[j] += p[i];
}

static long double fact(int n) { long double f = 1; while (n > 1) f *= n--; return f; }

static int nparts;
static void run_partition(void) {
    int i, r;
    mult = fact(K);
    for (i = 0; i < K; ) { r = i; while (r < K && p[r] == p[i]) r++; mult /= fact(r - i); i = r; }
    for (i = 0; i < K; i++) {
        s[i] = 0; remw[i] = N - p[i]; adj[i] = 0;
        hi[i] = D;
        lo[i] = D - p[i] + 1;                       /* regular: d = D - s <= n-1 */
        if (NEEDSPECIAL && p[i] == 1) lo[i] = D - 1;  /* special singleton: s = D-1 */
        if (PLUS) { lo[i] = D - p[i] + 1; hi[i] = (p[i] == 1) ? D + 1 : D; }
        if (lo[i] < 0) lo[i] = 0;
    }
    for (i = 0; i < K; i++) bstart[i] = (i > 0 && p[i] == p[i - 1]) ? bstart[i - 1] : i;
    nspecial = 0;
    nparts++;
    if (K == 1) { s[0] = 0; if (finish(0)) { leaf(); if (kind[0] == 2) nspecial--; } return; }
    dfs(0, 1);
}

static void gen(int idx, int left, int maxv) {
    int v;
    if (idx == K) { if (left == 0) run_partition(); return; }
    for (v = (left - (K - idx - 1) < maxv ? left - (K - idx - 1) : maxv); v >= 1; v--) {
        if (v * (K - idx) < left) break;
        p[idx] = v; gen(idx + 1, left - v, v);
    }
}

int main(int argc, char **argv) {
    int kmin, kmax;
    long double cum_deg = 0, cum_sol = 0;
    if (argc < 4) { fprintf(stderr, "usage: rv_quot N kmin kmax [print]\n"); return 1; }
    N = atoi(argv[1]); kmin = atoi(argv[2]); kmax = atoi(argv[3]); PRINT = argc > 4 ? atoi(argv[4]) : 0; C5PRUNE = argc > 5 ? atoi(argv[5]) : 0; TWINFREE = argc > 6 ? atoi(argv[6]) : 0; PRESYM = argc > 7 ? atoi(argv[7]) : 0; PLUS = argc > 8 ? atoi(argv[8]) : 0;
    D = (N - 1) / 2; NEEDSPECIAL = D % 2;
    for (K = kmin; K <= kmax; K++) {
        cnt_deg = cnt_c5free = cnt_exist = cnt_sol = 0;
        raw_deg = raw_c5free = raw_exist = raw_sol = 0; cnt_sorder = 0; cnt_so_all = cnt_so_tf = cnt_sg_all = cnt_sg_tf = 0; leaves = nodes = 0; nparts = 0;
        gen(0, N, N);
        cum_deg += cnt_deg; cum_sol += cnt_sol;
        printf("N=%d k=%d partitions=%d nodes=%llu | labelled: degfeas=%.0Lf c5freeQ=%.0Lf partsexist=%.0Lf SOLUTIONS=%.0Lf"
               " | sortedreps: degfeas=%llu c5freeQ=%llu partsexist=%llu sol=%llu sorder_c5free=%llu sorder_degfeas_noC5cond=%llu sorder_degfeas_twinfree=%llu singleton_dev_all=%llu singleton_dev_tf=%llu | cum degfeas=%.0Lf cum sol=%.0Lf\n",
               N, K, nparts, nodes, cnt_deg, cnt_c5free, cnt_exist, cnt_sol,
               raw_deg, raw_c5free, raw_exist, raw_sol, cnt_sorder, cnt_so_all, cnt_so_tf, cnt_sg_all, cnt_sg_tf, cum_deg, cum_sol);
        fflush(stdout);
    }
    return 0;
}
