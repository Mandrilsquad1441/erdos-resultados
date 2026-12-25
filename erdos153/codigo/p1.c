/* p1.c (programa P1) -- Erdos #153: exact minimum of S(A) = sum of squared gaps of A+A
 * over Sidon sets A of size n, by diameter, with branch and bound.
 *
 * Normalisation: A = {0 = a_1 < ... < a_n = D}. A+A (as a set) has
 * t = n(n+1)/2 elements in [0, 2D] (Sidon <=> all pair sums a_i+a_j, i<=j,
 * are distinct). S(A) = sum_{i<t} (s_{i+1}-s_i)^2.
 *
 * Search: marks are placed alternately at the low end (next smallest mark)
 * and at the high end (next largest mark).  With low marks l_1<..<l_a and
 * high marks h_1<..<h_b (h_b = D), every unplaced mark X lies in (l_a,h_1),
 * so every unknown sum X+m lies in the open interval (l_a, h_1+D).  Both
 * l_a = l_a+0 and h_1+D are sums already present.  Hence
 *   - all sums in [0,l_a] and in [h_1+D,2D] are final (locked);
 *   - the Uc = t - |fixed sums| unknown sums are distinct integers placed in
 *     the gaps between consecutive fixed sums inside [l_a, h_1+D].
 * Lower bound = exact locked cost + min over integer allocations (j_k) of
 * sum_k L(j_k+1, len_k) with sum_k j_k = Uc, where L(m,s) is the least sum of
 * squares of m positive integers with sum s (balanced split).  The allocation
 * minimum is bounded below by the Lagrangian dual
 *   Phi(lam) = sum_k min_{0<=j<len_k} [L(j+1,len_k) + lam*j] - lam*Uc,
 * valid for every lam (weak duality); lam is chosen by bisection.
 * Candidates for the next mark are filtered with bit masks: x is rejected when
 * x+m is already a sum for some placed m, or 2x is already a sum.
 * Room: a segment holding k marks of A has length >= OGR(k) (values for k <= 14
 * recomputed from scratch by ogr.c).  Reflection: a_2 - a_1 <= a_n - a_{n-1}.
 *
 * compile: cc -O3 -march=native -o p1 p1.c
 * usage: p1 n Dlo Dhi U mode
 *   mode 0: report every new best with S < U (U decreases); proves no S < final U
 *   mode 1: list all sets with S <= U (U fixed)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define NW 8            /* sums in [0,511] -> D <= 255 */
#define MAXN 24
#define LMAX 512
#define LAM 1024

typedef uint64_t u64;

static int n, D, t, U, mode;
static long long nodes, leaves, found;
/* OGR[k] = least length of a Golomb ruler with k marks (k <= n-1 is used);
 * k <= 14 recomputed by our own search, see ogr.c */
static const int OGR[] = {0, 0, 1, 3, 6, 11, 17, 25, 34, 44, 55, 72, 85, 106, 127, 151, 177};
static int lo[MAXN], hi[MAXN];
static int na, nb;
static int G[LAM][LMAX];
static uint16_t Jmin[LAM][LMAX];
static u64 SS[MAXN + 2][NW];

static inline int Lfun(int m, int s) {
    int q = s / m, r = s % m;
    return (m - r) * q * q + r * (q + 1) * (q + 1);
}
static inline int tb(const u64 *s, int i) { return (int)((s[i >> 6] >> (i & 63)) & 1ULL); }
static inline void sb(u64 *s, int i) { s[i >> 6] |= 1ULL << (i & 63); }
static inline int next_set(const u64 *s, int i) { /* least set bit >= i */
    int w = i >> 6;
    u64 x = s[w] & (~0ULL << (i & 63));
    while (!x) {
        w++;
        if (w >= NW) return 1 << 20;
        x = s[w];
    }
    return (w << 6) + __builtin_ctzll(x);
}
/* a and b are set bits, a <= b: sum of squared gaps of consecutive set bits in [a,b] */
static inline int gapcost(const u64 *s, int a, int b) {
    int c = 0, prev = a;
    while (prev < b) {
        int nx = next_set(s, prev + 1);
        c += (nx - prev) * (nx - prev);
        prev = nx;
    }
    return c;
}

static void init_tables(void) {
    for (int l = 1; l < LMAX; l++) {
        for (int lam = 0; lam < LAM; lam++) {
            int best = 1 << 30, bj = 0;
            for (int j = 0; j <= l - 1; j++) {
                int v = Lfun(j + 1, l) + lam * j;
                if (v < best) { best = v; bj = j; }
            }
            G[lam][l] = best;
            Jmin[lam][l] = (uint16_t)bj;
        }
    }
}

/* lower bound for the middle [a,b] (a,b set) with Uc unknown sums */
static int lens[256], cnts[256], nl;
static int hist[LMAX];
static inline int popc_range(const u64 *s, int a, int b) { /* number of set bits in [a,b] */
    int wa = a >> 6, wb = b >> 6, c = 0;
    if (wa == wb) {
        u64 m = (~0ULL << (a & 63)) & (~0ULL >> (63 - (b & 63)));
        return __builtin_popcountll(s[wa] & m);
    }
    c = __builtin_popcountll(s[wa] & (~0ULL << (a & 63)));
    for (int w = wa + 1; w < wb; w++) c += __builtin_popcountll(s[w]);
    c += __builtin_popcountll(s[wb] & (~0ULL >> (63 - (b & 63))));
    return c;
}
static inline int mid_bound(const u64 *s, int a, int b, int Uc, int need) {
    /* need: prune threshold for the middle part (return value >= need means prune) */
    int K = popc_range(s, a, b) - 1;   /* number of gaps between fixed sums in [a,b] */
    int len = b - a;
    if (K + Uc > len) return 1 << 29;  /* not enough room for the unknown sums */
    int q0 = Lfun(K + Uc, len);        /* cheap bound: all middle sums free */
    if (q0 >= need) return q0;
    int prev = a;
    nl = 0;
    while (prev < b) {
        int nx = next_set(s, prev + 1);
        int l = nx - prev;
        if (hist[l] == 0) lens[nl++] = l;
        hist[l]++;
        prev = nx;
    }
    for (int i = 0; i < nl; i++) { cnts[i] = hist[lens[i]]; hist[lens[i]] = 0; }
    /* bisection: smallest lam with sum Jmin(lam) <= Uc */
    int L0 = 0, H0 = LAM - 1;
    {
        long long sj = 0;
        for (int i = 0; i < nl; i++) sj += (long long)cnts[i] * Jmin[H0][lens[i]];
        if (sj > Uc) L0 = H0; /* use the largest available lam */
    }
    while (L0 < H0) {
        int mdl = (L0 + H0) >> 1;
        long long sj = 0;
        for (int i = 0; i < nl; i++) sj += (long long)cnts[i] * Jmin[mdl][lens[i]];
        if (sj <= Uc) H0 = mdl; else L0 = mdl + 1;
    }
    long long phi = -(long long)L0 * Uc;
    for (int i = 0; i < nl; i++) phi += (long long)cnts[i] * G[L0][lens[i]];
    if (phi < q0) phi = q0;
    return (int)phi;
}


/* out[w] = bits st+64w .. st+64w+63 of s (zero beyond NW words) */
static inline void window3(const u64 *s, int st, u64 *out) {
    int w = st >> 6, o = st & 63;
    for (int k = 0; k < 3; k++) {
        u64 a = (w + k < NW) ? s[w + k] : 0, b = (w + k + 1 < NW) ? s[w + k + 1] : 0;
        out[k] = o ? ((a >> o) | (b << (64 - o))) : a;
    }
}

static void report(int S) {
    int A[MAXN], k = 0;
    for (int i = 0; i < na; i++) A[k++] = lo[i];
    for (int i = nb - 1; i >= 0; i--) A[k++] = hi[i];
    printf("%s S=%d D=%d A=", mode == 0 ? "new best" : "set", S, D);
    for (int i = 0; i < k; i++) printf("%d%c", A[i], i + 1 < k ? ' ' : '\n');
    fflush(stdout);
}

static void dfs(int p, int clo, int chi) {
    nodes++;
    const u64 *S = SS[p];
    u64 *S2 = SS[p + 1];
    int xl = lo[na - 1], xh = hi[nb - 1];
    int rr = n - p - 1; /* marks remaining after this placement */
    int Uc = t - (p + 1) * (p + 2) / 2;
    if ((p & 1) == 0) { /* low placement */
        int xmax = xh - OGR[rr + 2];
        if (xmax < xl + 1) return;
        u64 forb[3] = {0, 0, 0}, tmp[3];
        for (int i = 0; i < na; i++) { window3(S, xl + 1 + lo[i], tmp); forb[0] |= tmp[0]; forb[1] |= tmp[1]; forb[2] |= tmp[2]; }
        for (int i = 0; i < nb; i++) { window3(S, xl + 1 + hi[i], tmp); forb[0] |= tmp[0]; forb[1] |= tmp[1]; forb[2] |= tmp[2]; }
        int W = xmax - xl;   /* candidates x = xl+1+k, 0 <= k < W */
        if (W > 192) { fprintf(stderr, "window too wide\n"); exit(2); }
        for (int k = 0; k < W; k++) {
            if ((forb[k >> 6] >> (k & 63)) & 1) continue;
            int x = xl + 1 + k;
            if (tb(S, 2 * x)) continue;
            memcpy(S2, S, sizeof(u64) * NW);
            for (int i = 0; i < na; i++) sb(S2, x + lo[i]);
            for (int i = 0; i < nb; i++) sb(S2, x + hi[i]);
            sb(S2, 2 * x);
            int nclo = clo + gapcost(S2, xl, x);
            int lim = (mode == 0) ? U : U + 1; /* prune if LB >= lim */
            if (nclo + chi >= lim) continue;
            lo[na++] = x;
            if (rr == 0) {
                leaves++;
                int tot = nclo + chi + gapcost(S2, x, xh + D);
                if (tot < lim) {
                    found++;
                    if (mode == 0) { U = tot; report(tot); }
                    else report(tot);
                }
            } else {
                int mb = mid_bound(S2, x, xh + D, Uc, lim - nclo - chi);
                if (nclo + chi + mb < lim) dfs(p + 1, nclo, chi);
            }
            na--;
        }
    } else { /* high placement */
        int ymin = xl + OGR[rr + 2];
        int ymax = xh - 1;
        if (p == 3) { /* reflection: D - (second largest) >= (second smallest) - 0 */
            if (D - lo[1] < ymax) ymax = D - lo[1];
        }
        if (ymax < ymin) return;
        int W = ymax - ymin + 1;   /* candidates y = ymin+k, 0 <= k < W */
        if (W > 192) { fprintf(stderr, "window too wide\n"); exit(2); }
        u64 forb[3] = {0, 0, 0}, tmp[3];
        for (int i = 0; i < na; i++) { window3(S, ymin + lo[i], tmp); forb[0] |= tmp[0]; forb[1] |= tmp[1]; forb[2] |= tmp[2]; }
        for (int i = 0; i < nb; i++) { window3(S, ymin + hi[i], tmp); forb[0] |= tmp[0]; forb[1] |= tmp[1]; forb[2] |= tmp[2]; }
        for (int k = W - 1; k >= 0; k--) {
            if ((forb[k >> 6] >> (k & 63)) & 1) continue;
            int y = ymin + k;
            if (tb(S, 2 * y)) continue;
            memcpy(S2, S, sizeof(u64) * NW);
            for (int i = 0; i < na; i++) sb(S2, y + lo[i]);
            for (int i = 0; i < nb; i++) sb(S2, y + hi[i]);
            sb(S2, 2 * y);
            int nchi = chi + gapcost(S2, y + D, xh + D);
            int lim = (mode == 0) ? U : U + 1;
            if (clo + nchi >= lim) continue;
            hi[nb++] = y;
            if (rr == 0) {
                leaves++;
                int tot = clo + nchi + gapcost(S2, xl, y + D);
                if (tot < lim) {
                    found++;
                    if (mode == 0) { U = tot; report(tot); }
                    else report(tot);
                }
            } else {
                int mb = mid_bound(S2, xl, y + D, Uc, lim - clo - nchi);
                if (clo + nchi + mb < lim) dfs(p + 1, clo, nchi);
            }
            nb--;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 6) { fprintf(stderr, "usage: p1 n Dlo Dhi U mode\n"); return 1; }
    n = atoi(argv[1]);
    int Dlo = atoi(argv[2]), Dhi = atoi(argv[3]);
    U = atoi(argv[4]);
    mode = atoi(argv[5]);
    t = n * (n + 1) / 2;
    if (Dhi > 255 || n < 3 || n > 16) { fprintf(stderr, "range\n"); return 1; }
    init_tables();
    clock_t c0 = clock();
    long long cum = 0;
    for (D = Dlo; D <= Dhi; D++) {
        int lb = Lfun(t - 1, 2 * D);
        if ((mode == 0 && lb >= U) || (mode == 1 && lb > U)) {
            printf("D=%d skipped: L(t-1,2D)=%d vs U=%d\n", D, lb, U);
            continue;
        }
        nodes = 0;
        memset(SS, 0, sizeof SS);
        sb(SS[2], 0); sb(SS[2], D); sb(SS[2], 2 * D);
        lo[0] = 0; na = 1; hi[0] = D; nb = 1;
        dfs(2, 0, 0);
        cum += nodes;
        printf("D=%d done nodes=%lld cum=%lld U=%d sec=%.1f\n", D, nodes, cum, U,
               (double)(clock() - c0) / CLOCKS_PER_SEC);
        fflush(stdout);
    }
    printf("DONE n=%d D=%d..%d U=%d found=%lld leaves=%lld nodes=%lld\n", n, Dlo, Dhi, U, found, leaves, cum);
    return 0;
}
