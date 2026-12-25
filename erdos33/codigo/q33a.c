// q33a.c -- exact decision: can {0..N} be covered by k translates d + {0,1,4,9,...}, d in [0,N]?
// Solver A: branch on the most constrained uncovered target u (fewest allowed offsets in H_u),
// branch over the non-dominated offsets of H_u; after a branch fails its offset is forbidden
// for the later siblings (so every offset set is explored at most once).
// Pruning (all sound, see comments): counting bound (top-r coverage), fractional dual bound
// sum_u 1/max_{d in H_u} cnt(d), greedy packing bound (disjoint candidate sets).
// Usage: q33a N k      -> prints FEASIBLE + witness or INFEASIBLE, with node count.
//        q33a -t K     -> threshold table a(1..K): a(k) = largest N coverable with k offsets.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#ifndef W
#define W 4
#endif
#define MAXN (64*W-1)
typedef struct { uint64_t w[W]; } bs;

#define LCMV 5354228880LL
static int N;
static bs C[MAXN + 1];   // C[d] = targets covered by offset d
static bs H[MAXN + 1];   // H[u] = offsets that cover target u
static long long nodes;
static int sol[64], solk;

static inline int pc(const bs *a) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a->w[i]); return s; }
static inline int pcand(const bs *a, const bs *b) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a->w[i] & b->w[i]); return s; }
static inline int isempty(const bs *a) { for (int i = 0; i < W; i++) if (a->w[i]) return 0; return 1; }
static inline void setb(bs *a, int i) { a->w[i >> 6] |= 1ULL << (i & 63); }
static inline void clrb(bs *a, int i) { a->w[i >> 6] &= ~(1ULL << (i & 63)); }
static inline int getb(const bs *a, int i) { return (a->w[i >> 6] >> (i & 63)) & 1; }
static inline int disjoint(const bs *a, const bs *b) { for (int i = 0; i < W; i++) if (a->w[i] & b->w[i]) return 0; return 1; }
static inline int subset(const bs *a, const bs *b) { for (int i = 0; i < W; i++) if (a->w[i] & ~b->w[i]) return 0; return 1; }

static void setup(int n) {
    N = n;
    memset(C, 0, sizeof C); memset(H, 0, sizeof H);
    for (int d = 0; d <= N; d++)
        for (int m = 0; d + m * m <= N; m++) { setb(&C[d], d + m * m); setb(&H[d + m * m], d); }
}

static int chosen[64];

// returns 1 if uncov can be covered with <= r offsets taken from allowed
static int solve(bs uncov, bs allowed, int r, int depth) {
    if (isempty(&uncov)) { solk = depth; memcpy(sol, chosen, sizeof(int) * depth); return 1; }
    if (r == 0) return 0;
    nodes++;
    static int cnt[MAXN + 1];
    int U = pc(&uncov);
    int hist[32]; memset(hist, 0, sizeof hist);
    // offsets: compute coverage counts, drop useless ones
    for (int i = 0; i < W; i++) {
        uint64_t x = allowed.w[i];
        while (x) {
            int b = __builtin_ctzll(x); x &= x - 1;
            int d = i * 64 + b;
            int c = pcand(&C[d], &uncov);
            cnt[d] = c;
            if (c == 0) allowed.w[i] &= ~(1ULL << b); else hist[c]++;
        }
    }
    // counting bound: the r largest counts must sum to >= U
    { int need = U, left = r;
      for (int c = 31; c >= 1 && left > 0 && need > 0; c--) { int t = hist[c] < left ? hist[c] : left; need -= t * c; left -= t; }
      if (need > 0) return 0; }
    // per-target data
    int bestu = -1, besth = 1 << 30, bestmx = -1; (void)bestmx;
    long long frac = 0; // scaled by LCMV = lcm(1..23); exact (cnt <= floor(sqrt(N))+1 <= 23)
    static int hu[MAXN + 1];
    int byh[MAXN + 1], nb = 0; (void)nb;
    for (int i = 0; i < W; i++) {
        uint64_t x = uncov.w[i];
        while (x) {
            int b = __builtin_ctzll(x); x &= x - 1;
            int u = i * 64 + b;
            int h = 0, mx = 0;
            for (int j = 0; j * j <= u; j++) { int d = u - j * j; if (getb(&allowed, d)) { h++; if (cnt[d] > mx) mx = cnt[d]; } }
            if (h == 0) return 0;
            hu[u] = h;
            frac += LCMV / mx;
            #ifdef TIEMX
            if (h < besth || (h == besth && mx > bestmx)) { besth = h; bestu = u; bestmx = mx; }   // ties: largest max-coverage
#else
            if (h < besth || (h == besth && u > bestu)) { besth = h; bestu = u; }                // ties: largest target
#endif
        }
    }
    // fractional dual bound: y_u = 1/max cnt is dual feasible, so need >= sum y_u
    if (frac > LCMV * (long long)r) return 0;
#ifdef FAIR
    // fair-share dual ascent (exact integers, unit M = 2^40): process targets by increasing h;
    // y_u = min_{d in H_u ∩ A} floor(slack_d / rem_d); then slack_d -= y_u, rem_d--. y stays dual feasible:
    // for every allowed d, sum_{u in C_d ∩ uncov} y_u <= M. Hence any cover needs >= sum y_u / M offsets.
    {
        const long long M = 1LL << 40;
        static long long slack[MAXN + 1]; static int rem[MAXN + 1];
        for (int i = 0; i < W; i++) { uint64_t x = allowed.w[i]; while (x) { int b = __builtin_ctzll(x); x &= x - 1; int d = i * 64 + b; slack[d] = M; rem[d] = cnt[d]; } }
        int ord[MAXN + 1], no = 0; int hc[32]; memset(hc, 0, sizeof hc);
        for (int i = 0; i < W; i++) { uint64_t x = uncov.w[i]; while (x) { int b = __builtin_ctzll(x); x &= x - 1; int u = i * 64 + b; hc[hu[u]]++; } }
        int start[33]; start[0] = 0; for (int h = 0; h < 32; h++) start[h + 1] = start[h] + hc[h];
        for (int i = 0; i < W; i++) { uint64_t x = uncov.w[i]; while (x) { int b = __builtin_ctzll(x); x &= x - 1; int u = i * 64 + b; ord[start[hu[u]]++] = u; no++; } }
        long long tot = 0;
        for (int t = 0; t < no; t++) {
            int u = ord[t]; long long y = M;
            for (int j = 0; j * j <= u; j++) { int d = u - j * j; if (getb(&allowed, d)) { long long q = slack[d] / rem[d]; if (q < y) y = q; } }
            for (int j = 0; j * j <= u; j++) { int d = u - j * j; if (getb(&allowed, d)) { slack[d] -= y; rem[d]--; } }
            tot += y;
        }
#ifdef SAT
        if (tot <= M * (long long)r) for (int t = 0; t < no; t++) {   // saturation pass keeps feasibility
            int u = ord[t]; long long y = M;
            for (int j = 0; j * j <= u; j++) { int d = u - j * j; if (getb(&allowed, d) && slack[d] < y) y = slack[d]; }
            if (y > 0) { for (int j = 0; j * j <= u; j++) { int d = u - j * j; if (getb(&allowed, d)) slack[d] -= y; } tot += y; }
        }
#endif
        if (tot > M * (long long)r) return 0;
    }
#endif
    // greedy packing bound: targets with pairwise disjoint candidate sets need distinct offsets
    {
        int lists[20][MAXN + 1]; int ln[20]; memset(ln, 0, sizeof ln);
        for (int i = 0; i < W; i++) { uint64_t x = uncov.w[i]; while (x) { int b = __builtin_ctzll(x); x &= x - 1; int u = i * 64 + b; int h = hu[u]; if (h > 19) h = 19; lists[h][ln[h]++] = u; } }
        bs used; memset(&used, 0, sizeof used); int pk = 0;
        for (int h = 1; h < 20; h++) for (int t = ln[h] - 1; t >= 0; t--) {
            int u = lists[h][t];
            bs hu_a; for (int i = 0; i < W; i++) hu_a.w[i] = H[u].w[i] & allowed.w[i];
            if (disjoint(&hu_a, &used)) { pk++; for (int i = 0; i < W; i++) used.w[i] |= hu_a.w[i]; if (pk > r) return 0; }
        }
    }
    // candidates for bestu, remove dominated (cover of d within uncov contained in that of d')
    int cand[32], nc = 0;
    for (int j = 0; j * j <= bestu; j++) { int d = bestu - j * j; if (getb(&allowed, d)) cand[nc++] = d; }
    bs cv[32]; for (int a = 0; a < nc; a++) for (int i = 0; i < W; i++) cv[a].w[i] = C[cand[a]].w[i] & uncov.w[i];
    int keep[32], nk = 0;
    for (int a = 0; a < nc; a++) {
        int dom = 0;
        for (int b = 0; b < nc && !dom; b++) if (b != a && subset(&cv[a], &cv[b])) {
            // strict subset, or equal and b has smaller index -> a dominated
            if (!subset(&cv[b], &cv[a]) || b < a) dom = 1;
        }
        if (!dom) keep[nk++] = a;
    }
    // order by coverage count descending
    for (int a = 1; a < nk; a++) { int t = keep[a], b = a - 1; while (b >= 0 && cnt[cand[keep[b]]] < cnt[cand[t]]) { keep[b + 1] = keep[b]; b--; } keep[b + 1] = t; }
    for (int a = 0; a < nk; a++) {
        int d = cand[keep[a]];
        bs nu; for (int i = 0; i < W; i++) nu.w[i] = uncov.w[i] & ~C[d].w[i];
        bs na = allowed; clrb(&na, d);
        chosen[depth] = d;
        if (solve(nu, na, r - 1, depth + 1)) return 1;
        clrb(&allowed, d);   // forbid d in later siblings
    }
    return 0;
}

static int decide(int n, int k, long long *nd) {
    setup(n);
    bs uncov, allowed; memset(&uncov, 0, sizeof uncov); memset(&allowed, 0, sizeof allowed);
    for (int u = 0; u <= n; u++) { setb(&uncov, u); setb(&allowed, u); }
    nodes = 0; solk = 0;
    int ok = solve(uncov, allowed, k, 0);
    *nd = nodes;
    return ok;
}

static int verify(int n, int *d, int k) {
    for (int u = 0; u <= n; u++) {
        int ok = 0;
        for (int i = 0; i < k && !ok; i++) { int t = u - d[i]; if (t >= 0 && d[i] <= n) { int s = 0; while ((s + 1) * (s + 1) <= t) s++; if (s * s == t) ok = 1; } }
        if (!ok) return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc >= 3 && strcmp(argv[1], "-t") == 0) {
        int K = atoi(argv[2]);
        int n = 0, k0 = 1;
        if (argc >= 5) { k0 = atoi(argv[3]); n = atoi(argv[4]); }   // resume: n = first N not coverable by k0-1
        for (int k = k0; k <= K; k++) {
            long long nd; int best[64], bk = 0; long long totfeas = 0;
            // n is infeasible for k-1 (or n=0); find largest feasible for k
            clock_t t0 = clock();
            while (1) {
                if (decide(n, k, &nd)) { totfeas += nd; memcpy(best, sol, sizeof(int) * solk); bk = solk; if (!verify(n, best, bk)) { printf("VERIFY FAIL\n"); return 1; }
                    // jump: the witness may cover a longer initial segment; q is nondecreasing, so skip ahead
                    while (n + 1 <= MAXN && verify(n + 1, best, bk)) n++;
                    n++; }
                else break;
            }
            double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
            // sort witness
            for (int a = 1; a < bk; a++) { int t = best[a], b = a - 1; while (b >= 0 && best[b] > t) { best[b + 1] = best[b]; b--; } best[b + 1] = t; }
            printf("k=%d a(k)=%d infeasible_at=%d infeas_nodes=%lld feas_nodes=%lld time=%.2fs witness={", k, n - 1, n, nd, totfeas, sec);
            for (int a = 0; a < bk; a++) printf("%d%s", best[a], a + 1 < bk ? "," : "");
            printf("}\n"); fflush(stdout);
        }
        return 0;
    }
    if (argc < 3) { fprintf(stderr, "usage: q33a N k | q33a -t K\n"); return 1; }
    int n = atoi(argv[1]), k = atoi(argv[2]);
    long long nd; clock_t t0 = clock();
    int ok = decide(n, k, &nd);
    double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
    if (ok) {
        int best[64]; memcpy(best, sol, sizeof(int) * solk);
        for (int a = 1; a < solk; a++) { int t = best[a], b = a - 1; while (b >= 0 && best[b] > t) { best[b + 1] = best[b]; b--; } best[b + 1] = t; }
        printf("N=%d k=%d FEASIBLE nodes=%lld time=%.2fs verify=%d witness={", n, k, nd, sec, verify(n, best, solk));
        for (int a = 0; a < solk; a++) printf("%d%s", best[a], a + 1 < solk ? "," : "");
        printf("}\n");
    } else printf("N=%d k=%d INFEASIBLE nodes=%lld time=%.2fs\n", n, k, nd, sec);
    return 0;
}
