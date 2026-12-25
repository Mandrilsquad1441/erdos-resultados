/* exact.c -- Erdos #301: decide whether {1..N} has a relation-free subset of
 * size >= K, exactly.  CEGAR: a pool of genuine relations (each found by the
 * exact search of rel.c) and an exact branch-and-bound for a hitting set H of
 * the pool with |H| <= N-K.  If no such H exists, no relation-free set of size
 * K exists (every pool member is a real relation).  If H exists, A = {1..N}\H
 * is checked exactly; either it is relation-free (a witness) or its relations
 * are added to the pool and the search is repeated.
 *
 * usage: exact N K [poolfile_in [poolfile_out]]
 */
#define REL_LIB
#include "rel.c"

typedef unsigned __int128 u128;
#define MAXP 200000
static u128 pool[MAXP];
static int npool;
static int H;                     /* budget N-K */
static long long bbnodes;

static void init_N(int n) {
    N = n;
    for (int i = 2; i <= N; i++) {
        int x = i, q = 2, l = 1;
        while (x > 1) { if (x % q == 0) { l = q; x /= q; } else q++; }
        lpf[i] = l;
        int isp = 1; for (int d = 2; d * d <= i; d++) if (i % d == 0) isp = 0;
        if (isp) primes[np++] = i;
    }
    lpf[1] = 1; L = 1;
    for (int i = 0; i < np; i++) { int p = primes[i]; if (p > 88) continue; /* p > 88 >= N/2: inert */ i128 q = 1; while (q * p <= N) q *= p; pe[p] = (int)q; L *= q; }
}

static inline int popc(u128 x) { return __builtin_popcountll((uint64_t)x) + __builtin_popcountll((uint64_t)(x >> 64)); }
static inline int lowb(u128 x) { uint64_t lo = (uint64_t)x; return lo ? __builtin_ctzll(lo) : 64 + __builtin_ctzll((uint64_t)(x >> 64)); }

static int add_pool(u128 r) {
    for (int i = 0; i < npool; i++) if (pool[i] == r) return 0;
    if (npool >= MAXP) { fprintf(stderr, "pool full\n"); exit(2); }
    pool[npool++] = r; return 1;
}


/* collect up to MAXSOL relations for a given a (same search as rel.c's dfs) */
#define MAXSOL 6
static u128 sols_found[MAXSOL]; static int nsol;
static int curA;
static void dfs_multi(int g, i128 R) {
    if (nsol >= MAXSOL) return;
    if (R == 0) {
        if (nch >= 2) { u128 r = (u128)1 << curA; for (int i = 0; i < nch; i++) r |= (u128)1 << chosen[i]; sols_found[nsol++] = r; }
        return;
    }
    if (g == ng) return;
    if (R < 0 || R > rest_sum[g]) return;
    int p = gp[g], m = gsz[g];
    for (uint32_t mask = 0; mask < (1u << m) && nsol < MAXSOL; mask++) {
        i128 s = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) s += L / gel[g][i];
        i128 R2 = R - s;
        if (R2 < 0) continue;
        if (R2 % pe[p] != 0) continue;
        int save = nch;
        for (int i = 0; i < m; i++) if (mask >> i & 1) chosen[nch++] = gel[g][i];
        dfs_multi(g + 1, R2);
        nch = save;
    }
}
static int relations_multi(int a) {
    int dummy[100], k;
    if (L % a != 0) return 0;          /* inert a (lemma 3) */
    relation_for(a, dummy, &k);          /* builds the groups for a; finds one */
    nsol = 0; nch = 0; curA = a;
    dfs_multi(0, L / a);
    return nsol;
}

/* branch and bound: inH = chosen hitting elements, out = elements forbidden
 * from H (they stay in A). Find H with |inH| <= budget hitting all pool sets. */
static u128 best;
static int bb(u128 inH, u128 out, int used) {
    bbnodes++;
    /* find unhit sets; pick the one with fewest free elements; packing bound */
    int bestr = -1, bestfree = 1000;
    static int unhit_idx[MAXP];
    int nu = 0;
    for (int i = 0; i < npool; i++) {
        if (pool[i] & inH) continue;
        u128 fr = pool[i] & ~out;
        int c = popc(fr);
        if (c == 0) return 0;
        unhit_idx[nu++] = i;
        if (c < bestfree) { bestfree = c; bestr = i; }
    }
    if (nu == 0) { best = inH; return 1; }
    if (used >= H) return 0;
    /* greedy disjoint packing lower bound, smallest free sets first (two passes) */
    {
        u128 cover = 0; int pk = 0;
        for (int sz = 1; sz <= 128 && used + pk < H + 1; sz++) {
            int any = 0;
            for (int j = 0; j < nu; j++) {
                u128 fr = pool[unhit_idx[j]] & ~out;
                int c = popc(fr);
                if (c > sz) { any = 1; continue; }
                if (c == sz && !(fr & cover)) { cover |= fr; pk++; }
            }
            if (!any) break;
        }
        if (used + pk > H) return 0;
    }
    u128 fr = pool[bestr] & ~out;
    u128 ex = 0;
    while (fr) {
        int e = lowb(fr);
        u128 bit = (u128)1 << e;
        fr &= ~bit;
        if (bb(inH | bit, out | ex, used + 1)) return 1;
        ex |= bit;
    }
    return 0;
}

int main(int argc, char **argv) {
    init_N(atoi(argv[1]));
    int K = atoi(argv[2]);
    H = N - K;
    if (H < 0) { printf("UNSAT N=%d K=%d: K > N\n", N, K); return 0; }
    if (argc > 3) {
        FILE *f = fopen(argv[3], "r");
        if (f) {
            char line[2048];
            while (fgets(line, sizeof line, f)) {
                u128 r = 0; char *p = line; int v, off, ok = 1;
                while (sscanf(p, "%d%n", &v, &off) == 1) { if (v > N) ok = 0; else r |= (u128)1 << v; p += off; }
                if (ok && r) add_pool(r);
            }
            fclose(f);
        }
    }
    fprintf(stderr, "N=%d K=%d budget=%d initial pool=%d\n", N, K, H, npool);
    int rel[100], k;
    for (int round = 1;; round++) {
        best = 0; bbnodes = 0;
        int ok = bb(0, 0, 0);
        if (!ok) {
            printf("UNSAT N=%d K=%d: no relation-free subset of size %d; pool=%d rounds=%d last_bb_nodes=%lld\n",
                   N, K, K, npool, round, bbnodes);
            break;
        }
        /* exact check of A = {1..N} \ best, with best padded to exactly H? (any |H|<=budget) */
        memset(inA, 0, sizeof inA);
        for (int v = 1; v <= N; v++) if (!((best >> v) & 1)) inA[v] = 1;
        int added = 0;
        int anyrel = 0;
        for (int a = 1; a <= N; a++) if (inA[a]) {
            int c = relations_multi(a);
            for (int i = 0; i < c; i++) { anyrel = 1; added += add_pool(sols_found[i]); }
        }
        if (anyrel && !added) { fprintf(stderr, "internal error: relation already in pool\n"); return 3; }
        if (!added) {
            printf("WITNESS N=%d K=%d size=%d:", N, K, N - popc(best));
            for (int v = 1; v <= N; v++) if (inA[v]) printf(" %d", v);
            printf("\n");
            break;
        }
        if (round % 10 == 0) fprintf(stderr, "round %d pool=%d bbnodes=%lld\n", round, npool, bbnodes);
    }
    if (argc > 4) {
        FILE *f = fopen(argv[4], "w");
        for (int i = 0; i < npool; i++) { for (int v = 1; v <= N; v++) if ((pool[i] >> v) & 1) fprintf(f, "%d ", v); fprintf(f, "\n"); }
        fclose(f);
    }
    return 0;
}
