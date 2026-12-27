/*
 * rvj.c -- reviewer's second exact search for Erdos #32 (TEAM-32), written blind
 * (without reading the solver's code).  Joint search in "halved" coordinates.
 *
 * Question: is there A, |A| <= K, A subset of Z_{>=0}, with [2,N] subset of P + A ?
 *
 * Halved coordinates.  Q = {(p-1)/2 : p odd prime}.
 *   odd target  n = 2m+1 (m >= 1):  even shift a = 2b covers it iff m - b in Q;
 *                                    odd shift a = 2b+1 covers it iff p = 2, i.e. b = m-1.
 *   even target n = 2m+2 (m >= 0):  odd shift a = 2b+1 covers it iff m - b in Q;
 *                                    even shift a = 2b covers it iff p = 2, i.e. b = m.
 * (n - a odd prime p = 2q+1 gives m = b + q in both cases.)  n = 2 (m = 0, even)
 * can only be p = 2, a = 0, so b = 0 is an even shift of every solution.
 * Let H1 = odd targets m in [1, M1], H0 = even targets m in [1, M0],
 * M1 = floor((N-1)/2), M0 = floor((N-2)/2).
 *
 * Search: depth-first; at each node take the smallest uncovered target of H1
 * and of H0 and branch on the one with fewer admissible covering shifts (ties:
 * the smaller integer n).  Its admissible shifts are tried in increasing order,
 * the patch shift last; each branch excludes the shifts tried before it, so the
 * branches partition the solutions.
 * Pruning: (1) a target with no admissible shift; (2) a packing bound: targets
 * (of both halves) with pairwise disjoint admissible shift sets need distinct
 * new shifts; (3) with one shift left, it must cover every uncovered target.
 *
 * Usage: rvj N K [threads] [split_depth]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>

#define MAXM 900
#define W 15             /* 15*64 = 960 > MAXM */
#define MAXK 40

typedef struct { uint64_t w[W]; } bs;

static int N, K, NW, M1, M0, BE, BO;  /* BE = #even shifts (b=0..BE-1), BO = #odd shifts */
static unsigned char isp[2 * MAXM + 10];
static bs QS[MAXM + 2];   /* QS[b] = (b + Q) as a set of m, restricted to [1, max(M1,M0)] */
static bs CQ[MAXM + 2];   /* CQ[m] = { b >= 0 : m - b in Q } */
static bs mask1, mask0, maskE, maskO;

static inline void bset(bs *b, int i) { b->w[i >> 6] |= 1ULL << (i & 63); }
static inline int bget(const bs *b, int i) { return (int)((b->w[i >> 6] >> (i & 63)) & 1); }
static double now(void) { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return ts.tv_sec + 1e-9 * ts.tv_nsec; }

static inline int first_unc(const bs *cov, const bs *mask) {
    for (int w = 0; w < NW; w++) { uint64_t x = mask->w[w] & ~cov->w[w]; if (x) return w * 64 + __builtin_ctzll(x); }
    return -1;
}
static inline int popc_andnot(const bs *a, const bs *ex) {
    int c = 0; for (int w = 0; w < NW; w++) c += __builtin_popcountll(a->w[w] & ~ex->w[w]); return c;
}

static void setup(void) {
    int L = 2 * MAXM + 9;
    memset(isp, 1, sizeof isp); isp[0] = isp[1] = 0;
    for (int i = 2; i * i <= L; i++) if (isp[i]) for (int j = i * i; j <= L; j += i) isp[j] = 0;
    M1 = (N - 1) / 2; M0 = (N - 2) / 2;
    BE = (N - 2) / 2 + 1;           /* a = 2b <= N-2 */
    BO = (N - 3) / 2 + 1;           /* a = 2b+1 <= N-2 */
    int mx = M1 + 1; if (M0 + 1 > mx) mx = M0 + 1; if (BE > mx) mx = BE; if (BO > mx) mx = BO;
    NW = (mx + 63) / 64;
    if (NW > W || M1 > MAXM - 2) { fprintf(stderr, "N too large\n"); exit(1); }
    memset(QS, 0, sizeof QS); memset(CQ, 0, sizeof CQ);
    memset(&mask1, 0, sizeof mask1); memset(&mask0, 0, sizeof mask0);
    memset(&maskE, 0, sizeof maskE); memset(&maskO, 0, sizeof maskO);
    for (int m = 1; m <= M1; m++) bset(&mask1, m);
    for (int m = 1; m <= M0; m++) bset(&mask0, m);
    for (int b = 0; b < BE; b++) bset(&maskE, b);
    for (int b = 0; b < BO; b++) bset(&maskO, b);
    int Mx = M1 > M0 ? M1 : M0;
    for (int b = 0; b <= Mx; b++) for (int m = b + 1; m <= Mx; m++) {
        int p = 2 * (m - b) + 1;
        if (isp[p]) { bset(&QS[b], m); bset(&CQ[m], b); }
    }
}

typedef struct {
    int E[MAXK], O[MAXK]; int ne, no;
    long long nodes;
    long long hist[MAXK];
    int cx[3], cy[3];
} Ctx;

static atomic_int found;
static int solA[MAXK], solk;
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;

static int direct_check(const int *A, int k) {   /* from the definition, in n-coordinates */
    for (int n = 2; n <= N; n++) {
        int ok = 0;
        for (int j = 0; j < k && !ok; j++) { int p = n - A[j]; if (p >= 2 && isp[p]) ok = 1; }
        if (!ok) return n;
    }
    return 0;
}

static void record(Ctx *c) {
    int A[MAXK], k = 0;
    for (int i = 0; i < c->ne; i++) A[k++] = 2 * c->E[i];
    for (int i = 0; i < c->no; i++) A[k++] = 2 * c->O[i] + 1;
    int bad = direct_check(A, k);
    pthread_mutex_lock(&mu);
    if (!found) {
        if (bad || k > K) { fprintf(stderr, "INTERNAL ERROR: bad solution (miss %d, k %d)\n", bad, k); exit(3); }
        memcpy(solA, A, sizeof(int) * k); solk = k; found = 1;
    }
    pthread_mutex_unlock(&mu);
}

/* add even shift b: H1 gets QS[b], H0 gets {b} */
static inline void addE(bs *c1, bs *c0, int b) {
    for (int w = 0; w < NW; w++) c1->w[w] |= QS[b].w[w];
    if (b >= 1 && b <= M0) bset(c0, b);
}
/* add odd shift b: H0 gets QS[b], H1 gets {b+1} */
static inline void addO(bs *c1, bs *c0, int b) {
    for (int w = 0; w < NW; w++) c0->w[w] |= QS[b].w[w];
    if (b + 1 <= M1) bset(c1, b + 1);
}

typedef struct { bs c1, c0, xE, xO; int ne, no; int E[MAXK], O[MAXK]; } Node;
static Node *front; static int nfront, capfront, split_depth;

static void push_node(Ctx *c, const bs *c1, const bs *c0, const bs *xE, const bs *xO) {
    if (nfront == capfront) { capfront = capfront ? 2 * capfront : 4096; front = realloc(front, (size_t)capfront * sizeof(Node)); }
    Node *nd = &front[nfront++];
    nd->c1 = *c1; nd->c0 = *c0; nd->xE = *xE; nd->xO = *xO;
    nd->ne = c->ne; nd->no = c->no;
    memcpy(nd->E, c->E, sizeof c->E); memcpy(nd->O, c->O, sizeof c->O);
}


static int RMIN = 3;
static int ORDMIN = 3;
static int SIDEMODE = 0;
static int capE = 1000, capO = 1000;   /* caps on the numbers of even / odd shifts */  /* 0 = fewer candidates, 1 = odd half first, 2 = even half first */   /* order moves by coverage when rem >= ORDMIN */   /* apply the counting bound when rem >= RMIN */
static long long cntprune[MAXK];
static int CHILDF = 1, CFMIN = 3;
static _Thread_local long long childpruned;

/* Counting bound by residue mod 3 (halved coordinates).  Q\{1} lies in {0,2} mod 3:
 * q = (p-1)/2 is 0 mod 3 for p = 1 mod 6, 2 mod 3 for p = 5 mod 6, and q = 1 only for p = 3.
 * So a shift b of class s = b mod 3 covers, in its main half, targets of class s
 * (q = 0 mod 3) and of class s-1 (q = 2 mod 3), and the single point b+1 (class s+1);
 * in the other half it covers the single point b (even shift, H0) or b+1 (odd shift, H1).
 * For every target class we bound what x_s new even and y_s new odd shifts can cover
 * by top-x sums of single-shift coverage counts, and we require an integer vector
 * (x_0,x_1,x_2,y_0,y_1,y_2) with sum <= rem meeting all six demands.  Returns 0 if none. */
static bs CM1[3], CM0[3];
/* allowed final class-count vectors (from classtab: relaxation of review.md R1) */
static int nV = 0, Vx[20000][3], Vy[20000][3];
static void load_V(const char *path) {
    FILE *f = fopen(path, "r"); if (!f) { perror(path); exit(2); }
    char line[512];
    while (fgets(line, sizeof line, f)) {
        int a, b, c, d, e, g;
        if (sscanf(line, "pass: x=(%d,%d,%d) y=(%d,%d,%d)", &a, &b, &c, &d, &e, &g) == 6) {
            if (nV >= 20000) { fprintf(stderr, "too many vectors\n"); exit(2); }
            Vx[nV][0] = a; Vx[nV][1] = b; Vx[nV][2] = c; Vy[nV][0] = d; Vy[nV][1] = e; Vy[nV][2] = g; nV++;
        }
    }
    fclose(f);
}
static void setup_classes(void) {
    memset(CM1, 0, sizeof CM1); memset(CM0, 0, sizeof CM0);
    for (int m = 1; m <= M1; m++) bset(&CM1[m % 3], m);
    for (int m = 1; m <= M0; m++) bset(&CM0[m % 3], m);
}
static inline void ins_top(int *top, int k, int cv) {
    if (cv <= top[k - 1]) return;
    int i = k - 1; while (i > 0 && top[i - 1] < cv) { top[i] = top[i - 1]; i--; } top[i] = cv;
}
typedef struct { int TE0[3][MAXK + 1], TE2[3][MAXK + 1], TO0[3][MAXK + 1], TO2[3][MAXK + 1], TEall[MAXK + 1], TOall[MAXK + 1]; int R; } Tab;
static int ip_ok(const Tab *T, const int *u1, const int *u0, int rem, const int *cx, const int *cy);
/* Computes the top-sum tables for the current uncovered sets into *T (top values up to rem),
   the class demands u1o/u0o, and returns the result of the integer test. */
static int counting_ok(const bs *c1, const bs *c0, const bs *xE, const bs *xO, int rem, const int *cx, const int *cy, Tab *T, int *u1o, int *u0o) {
    bs U1[3], U0[3]; int u1[3] = {0,0,0}, u0[3] = {0,0,0}; int hi1 = 0, hi0 = 0, lo1 = -1, lo0 = -1;
    bs A1, A0;
    for (int w = 0; w < NW; w++) {
        A1.w[w] = mask1.w[w] & ~c1->w[w]; A0.w[w] = mask0.w[w] & ~c0->w[w];
        if (A1.w[w]) { hi1 = w + 1; if (lo1 < 0) lo1 = w; }
        if (A0.w[w]) { hi0 = w + 1; if (lo0 < 0) lo0 = w; }
        for (int r = 0; r < 3; r++) {
            U1[r].w[w] = A1.w[w] & CM1[r].w[w]; u1[r] += __builtin_popcountll(U1[r].w[w]);
            U0[r].w[w] = A0.w[w] & CM0[r].w[w]; u0[r] += __builtin_popcountll(U0[r].w[w]);
        }
    }
    /* TE0[s][i]: top coverage of class-s even shifts on H1 class s; TE2[s][i]: on H1 class s-1 */
    int (*TE0)[MAXK + 1] = T->TE0, (*TE2)[MAXK + 1] = T->TE2, (*TO0)[MAXK + 1] = T->TO0, (*TO2)[MAXK + 1] = T->TO2; T->R = rem;
    for (int s = 0; s < 3; s++) for (int i = 0; i <= rem; i++) TE0[s][i] = TE2[s][i] = TO0[s][i] = TO2[s][i] = 0;
    int *TEall = T->TEall, *TOall = T->TOall;   /* untyped: whole-half coverage incl. the point b+1 */
    for (int i = 0; i <= rem; i++) TEall[i] = TOall[i] = 0;
    if (hi1) {
        int bmax = 64 * hi1; if (bmax > BE) bmax = BE;
        for (int b = 0; b < bmax; b++) {
            if (bget(xE, b)) continue;
            int s = b % 3, sm = (s + 2) % 3;
            int c0v = 0, c2v = 0;
            for (int w = ((b >> 6) > lo1 ? (b >> 6) : lo1); w < hi1; w++) { c0v += __builtin_popcountll(QS[b].w[w] & U1[s].w[w]); c2v += __builtin_popcountll(QS[b].w[w] & U1[sm].w[w]); }
            ins_top(TE0[s], rem, c0v); ins_top(TE2[s], rem, c2v);
            ins_top(TEall, rem, c0v + c2v + ((b + 1 <= M1 && bget(&A1, b + 1)) ? 1 : 0));
        }
    }
    if (hi0) {
        int bmax = 64 * hi0; if (bmax > BO) bmax = BO;
        for (int b = 0; b < bmax; b++) {
            if (bget(xO, b)) continue;
            int s = b % 3, sm = (s + 2) % 3;
            int c0v = 0, c2v = 0;
            for (int w = ((b >> 6) > lo0 ? (b >> 6) : lo0); w < hi0; w++) { c0v += __builtin_popcountll(QS[b].w[w] & U0[s].w[w]); c2v += __builtin_popcountll(QS[b].w[w] & U0[sm].w[w]); }
            ins_top(TO0[s], rem, c0v); ins_top(TO2[s], rem, c2v);
            ins_top(TOall, rem, c0v + c2v + ((b + 1 <= M0 && bget(&A0, b + 1)) ? 1 : 0));
        }
    }
    /* prefix sums */
    for (int s = 0; s < 3; s++) {
        int a = 0, b2 = 0, c = 0, d = 0;
        for (int i = 0; i < rem; i++) {
            int t0 = TE0[s][i], t1 = TE2[s][i], t2 = TO0[s][i], t3 = TO2[s][i];
            TE0[s][i] = a; TE2[s][i] = b2; TO0[s][i] = c; TO2[s][i] = d;
            a += t0; b2 += t1; c += t2; d += t3;
        }
        TE0[s][rem] = a; TE2[s][rem] = b2; TO0[s][rem] = c; TO2[s][rem] = d;
    }
    {
        int a = 0, c = 0;
        for (int i = 0; i < rem; i++) { int t0 = TEall[i], t2 = TOall[i]; TEall[i] = a; TOall[i] = c; a += t0; c += t2; }
        TEall[rem] = a; TOall[rem] = c;
    }
    for (int r = 0; r < 3; r++) { u1o[r] = u1[r]; u0o[r] = u0[r]; }
    return ip_ok(T, u1, u0, rem, cx, cy);
}
/* Integer test: is there (x_0..2, y_0..2), sum <= rem, meeting the six class demands and the two
   untyped demands, using top-sum tables T (valid upper bounds for any node below the one where
   T was computed, as coverage only shrinks and exclusions only grow). */
static int ip_ok(const Tab *T, const int *u1, const int *u0, int rem, const int *cx, const int *cy) {
    const int (*TE0)[MAXK + 1] = T->TE0, (*TE2)[MAXK + 1] = T->TE2, (*TO0)[MAXK + 1] = T->TO0, (*TO2)[MAXK + 1] = T->TO2;
    const int *TEall = T->TEall, *TOall = T->TOall;
    if (rem > T->R) { fprintf(stderr, "ip_ok: rem > table range\n"); exit(3); }
    int U1t = u1[0] + u1[1] + u1[2], U0t = u0[0] + u0[1] + u0[2];
    /* H1 class r: TE0[r](x_r) + TE2[r+1](x_{r+1}) + x_{r-1} + y_{r-1} >= u1[r]
       H0 class r: TO0[r](y_r) + TO2[r+1](y_{r+1}) + y_{r-1} + x_r     >= u0[r] */
    int x[3], y[3];
    if (nV) {
        for (int i = 0; i < nV; i++) {
            int sx = 0, sy = 0, ok = 1;
            for (int r = 0; r < 3; r++) { x[r] = Vx[i][r] - cx[r]; y[r] = Vy[i][r] - cy[r]; if (x[r] < 0 || y[r] < 0) ok = 0; sx += x[r]; sy += y[r]; }
            if (!ok || sx + sy > rem) continue;
            if (sx > capE - (cx[0] + cx[1] + cx[2]) || sy > capO - (cy[0] + cy[1] + cy[2])) continue;
            if (TEall[sx] + sy < U1t || TOall[sy] + sx < U0t) continue;
            int good = 1;
            for (int r = 0; r < 3 && good; r++) {
                if (TE0[r][x[r]] + TE2[(r + 1) % 3][x[(r + 1) % 3]] + x[(r + 2) % 3] + y[(r + 2) % 3] < u1[r]) good = 0;
                else if (TO0[r][y[r]] + TO2[(r + 1) % 3][y[(r + 1) % 3]] + y[(r + 2) % 3] + x[r] < u0[r]) good = 0;
            }
            if (good) return 1;
        }
        return 0;
    }
    for (x[0] = 0; x[0] <= rem; x[0]++)
    for (x[1] = 0; x[0] + x[1] <= rem; x[1]++)
    for (x[2] = 0; x[0] + x[1] + x[2] <= rem; x[2]++) {
        int sx = x[0] + x[1] + x[2];
        int ylo[3], sylo = 0, ok = 1;
        for (int r = 0; r < 3; r++) {
            int need = u1[r] - TE0[r][x[r]] - TE2[(r + 1) % 3][x[(r + 1) % 3]] - x[(r + 2) % 3];
            ylo[(r + 2) % 3] = need > 0 ? need : 0;
        }
        for (int r = 0; r < 3; r++) sylo += ylo[r];
        if (sx + sylo > rem) ok = 0;
        if (sx > capE - (cx[0] + cx[1] + cx[2])) ok = 0;
        if (!ok) continue;
        if (TEall[sx] + (rem - sx) < U1t) continue;
        int yr = rem - sx;
        for (y[0] = ylo[0]; y[0] <= yr; y[0]++)
        for (y[1] = ylo[1]; y[0] + y[1] <= yr; y[1]++)
        for (y[2] = ylo[2]; y[0] + y[1] + y[2] <= yr; y[2]++) {
            int sy = y[0] + y[1] + y[2];
            if (sy > capO - (cy[0] + cy[1] + cy[2])) continue;
            if (TEall[sx] + sy < U1t || TOall[sy] + sx < U0t) continue;
            int good = 1;
            for (int r = 0; r < 3 && good; r++)
                if (TO0[r][y[r]] + TO2[(r + 1) % 3][y[(r + 1) % 3]] + y[(r + 2) % 3] + x[r] < u0[r]) good = 0;
            if (good) return 1;
        }
    }
    return 0;
}

static int search(Ctx *c, const bs *c1, const bs *c0, bs *xE, bs *xO, int depth, int collect, const Tab *PT) {
    if (found) return 1;
    c->nodes++;
    int t1 = first_unc(c1, &mask1), t0 = first_unc(c0, &mask0);
    if (t1 < 0 && t0 < 0) { record(c); return 1; }
    int rem = K - c->ne - c->no;
    if (rem <= 0) return 0;
    c->hist[rem]++;
    if (collect && depth == split_depth) { push_node(c, c1, c0, xE, xO); return 0; }

    if (rem == 1) {
        /* one shift must cover all uncovered targets of both halves */
        bs I; int have = 0;
        /* candidate even shifts: must cover all of U1 via Q, and U0 must be empty or = {b} */
        int u0 = 0, lastu0 = -1;
        for (int w = 0; w < NW; w++) { uint64_t x = mask0.w[w] & ~c0->w[w]; u0 += __builtin_popcountll(x); if (x) lastu0 = w * 64 + 63 - __builtin_clzll(x); }
        int u1 = 0, lastu1 = -1;
        for (int w = 0; w < NW; w++) { uint64_t x = mask1.w[w] & ~c1->w[w]; u1 += __builtin_popcountll(x); if (x) lastu1 = w * 64 + 63 - __builtin_clzll(x); }
        /* even shift b */
        if (u0 <= 1) {
            for (int w = 0; w < NW; w++) I.w[w] = maskE.w[w] & ~xE->w[w];
            have = 1;
            for (int w = 0; w < NW && have; w++) {
                uint64_t x = mask1.w[w] & ~c1->w[w];
                while (x) { int m = w * 64 + __builtin_ctzll(x); x &= x - 1;
                    int nz = 0; for (int q = 0; q < NW; q++) { I.w[q] &= CQ[m].w[q]; if (I.w[q]) nz = 1; }
                    if (!nz) { have = 0; break; } }
            }
            if (have && u0 == 1) { if (!bget(&I, lastu0)) have = 0; else { memset(&I, 0, sizeof I); bset(&I, lastu0); } }
            if (have) {
                int b = first_unc(&(bs){0}, &I);   /* first set bit of I */
                if (b >= 0) { c->E[c->ne++] = b; record(c); c->ne--; return 1; }
            }
        }
        if (u1 <= 1) {
            for (int w = 0; w < NW; w++) I.w[w] = maskO.w[w] & ~xO->w[w];
            have = 1;
            for (int w = 0; w < NW && have; w++) {
                uint64_t x = mask0.w[w] & ~c0->w[w];
                while (x) { int m = w * 64 + __builtin_ctzll(x); x &= x - 1;
                    int nz = 0; for (int q = 0; q < NW; q++) { I.w[q] &= CQ[m].w[q]; if (I.w[q]) nz = 1; }
                    if (!nz) { have = 0; break; } }
            }
            if (have && u1 == 1) { int b = lastu1 - 1; if (b < 0 || !bget(&I, b)) have = 0; else { memset(&I, 0, sizeof I); bset(&I, b); } }
            if (have) {
                int b = first_unc(&(bs){0}, &I);
                if (b >= 0) { c->O[c->no++] = b; record(c); c->no--; return 1; }
            }
        }
        return 0;
    }

    Tab T; int tu1[3], tu0[3]; const Tab *UT = PT;   /* tables valid here: own, else inherited from an ancestor */
    if (rem >= RMIN) { if (!counting_ok(c1, c0, xE, xO, rem, c->cx, c->cy, &T, tu1, tu0)) { cntprune[rem]++; return 0; } UT = &T; }
    /* packing bound over both halves, targets in increasing n */
    {
        bs UE, UO; memset(&UE, 0, sizeof UE); memset(&UO, 0, sizeof UO);
        int cnt = 0;
        int Mx = M1 > M0 ? M1 : M0;
        int start = t1 < 0 ? t0 : (t0 < 0 ? t1 : (t1 < t0 ? t1 : t0));
        for (int m = start; m <= Mx; m++) {
            /* odd target m (n = 2m+1) */
            if (m <= M1 && !bget(c1, m)) {
                int disj = 1, empty = 1;
                for (int w = 0; w < NW; w++) { uint64_t e = CQ[m].w[w] & ~xE->w[w]; if (e) empty = 0; if (e & UE.w[w]) { disj = 0; break; } }
                int pb = m - 1; int pav = (pb >= 0 && !bget(xO, pb));
                if (pav) { empty = 0; if (bget(&UO, pb)) disj = 0; }
                if (empty) return 0;
                if (disj) {
                    cnt++; if (cnt > rem) return 0;
                    for (int w = 0; w < NW; w++) UE.w[w] |= CQ[m].w[w] & ~xE->w[w];
                    if (pav) bset(&UO, pb);
                }
            }
            /* even target m (n = 2m+2) */
            if (m <= M0 && !bget(c0, m)) {
                int disj = 1, empty = 1;
                for (int w = 0; w < NW; w++) { uint64_t o = CQ[m].w[w] & ~xO->w[w]; if (o) empty = 0; if (o & UO.w[w]) { disj = 0; break; } }
                int pb = m; int pav = (pb < BE && !bget(xE, pb));
                if (pav) { empty = 0; if (bget(&UE, pb)) disj = 0; }
                if (empty) return 0;
                if (disj) {
                    cnt++; if (cnt > rem) return 0;
                    for (int w = 0; w < NW; w++) UO.w[w] |= CQ[m].w[w] & ~xO->w[w];
                    if (pav) bset(&UE, pb);
                }
            }
        }
    }

    /* choose branching target: fewer admissible shifts; tie -> smaller n */
    int side;  /* 1 = odd target t1, 0 = even target t0 */
    if (t1 < 0) side = 0; else if (t0 < 0) side = 1;
    else if (SIDEMODE == 1) side = 1;
    else if (SIDEMODE == 2) side = 0;
    else if (SIDEMODE == 3) {
        /* fewest admissible shifts among the smallest uncovered target of each of the 6 classes */
        int best = 1 << 30, bn = 1 << 30; side = 1;
        for (int h = 0; h < 2; h++) for (int r = 0; r < 3; r++) {
            int m = h ? first_unc(c1, &CM1[r]) : first_unc(c0, &CM0[r]);
            if (m < 0) continue;
            int k = h ? popc_andnot(&CQ[m], xE) + ((m - 1 >= 0 && !bget(xO, m - 1)) ? 1 : 0)
                      : popc_andnot(&CQ[m], xO) + ((m < BE && !bget(xE, m)) ? 1 : 0);
            int n = h ? 2 * m + 1 : 2 * m + 2;
            if (k < best || (k == best && n < bn)) { best = k; bn = n; side = h; if (h) t1 = m; else t0 = m; }
        }
    } else {
        int k1 = popc_andnot(&CQ[t1], xE) + ((t1 - 1 >= 0 && !bget(xO, t1 - 1)) ? 1 : 0);
        int k0 = popc_andnot(&CQ[t0], xO) + ((t0 < BE && !bget(xE, t0)) ? 1 : 0);
        if (k1 < k0) side = 1; else if (k0 < k1) side = 0;
        else side = (2 * t1 + 1 < 2 * t0 + 2) ? 1 : 0;
    }
    /* moves: (type, b); type 0 = even shift, 1 = odd shift.  Ordered by decreasing
       number of newly covered targets (when rem >= 3), then tried in that order, each
       failed move excluded for its later siblings (branches partition the solutions). */
    int mt[MAXM + 2], mb[MAXM + 2], ms[MAXM + 2], nm = 0;
    bs U1, U0;
    for (int w = 0; w < NW; w++) { U1.w[w] = mask1.w[w] & ~c1->w[w]; U0.w[w] = mask0.w[w] & ~c0->w[w]; }
    if (side == 1) {
        int m = t1;
        for (int w = 0; w < NW; w++) { uint64_t x = CQ[m].w[w] & ~xE->w[w]; while (x) { int b = w * 64 + __builtin_ctzll(x); x &= x - 1; mt[nm] = 0; mb[nm] = b; nm++; } }
        if (m - 1 >= 0 && !bget(xO, m - 1)) { mt[nm] = 1; mb[nm] = m - 1; nm++; }
    } else {
        int m = t0;
        for (int w = 0; w < NW; w++) { uint64_t x = CQ[m].w[w] & ~xO->w[w]; while (x) { int b = w * 64 + __builtin_ctzll(x); x &= x - 1; mt[nm] = 1; mb[nm] = b; nm++; } }
        if (m < BE && !bget(xE, m)) { mt[nm] = 0; mb[nm] = m; nm++; }
    }
    if (rem >= ORDMIN) {
        for (int i = 0; i < nm; i++) {
            int b = mb[i], sc = 0;
            if (mt[i] == 0) { for (int w = 0; w < NW; w++) sc += __builtin_popcountll(QS[b].w[w] & U1.w[w]); if (b >= 1 && b <= M0 && bget(&U0, b)) sc++; }
            else { for (int w = 0; w < NW; w++) sc += __builtin_popcountll(QS[b].w[w] & U0.w[w]); if (b + 1 <= M1 && bget(&U1, b + 1)) sc++; }
            ms[i] = sc;
        }
        /* insertion sort, decreasing score, ties by smaller b */
        for (int i = 1; i < nm; i++) { int a = mt[i], b = mb[i], sc = ms[i], j = i - 1;
            while (j >= 0 && (ms[j] < sc || (ms[j] == sc && mb[j] > b))) { mt[j + 1] = mt[j]; mb[j + 1] = mb[j]; ms[j + 1] = ms[j]; j--; }
            mt[j + 1] = a; mb[j + 1] = b; ms[j + 1] = sc; }
    }
    int r = 0, done = 0;
    for (int i = 0; i < nm; i++) {
        int b = mb[i];
        if ((mt[i] == 0 && c->ne >= capE) || (mt[i] == 1 && c->no >= capO)) { done = i + 1; bset(mt[i] == 0 ? xE : xO, b); continue; }
        bs n1 = *c1, n0 = *c0;
        if (mt[i] == 0) { addE(&n1, &n0, b); c->E[c->ne++] = b; c->cx[b % 3]++; }
        else { addO(&n1, &n0, b); c->O[c->no++] = b; c->cy[b % 3]++; }
        int skip = 0;
        if (CHILDF && UT && rem - 1 >= CFMIN) {
            int v1[3], v0[3];
            for (int q = 0; q < 3; q++) { v1[q] = 0; v0[q] = 0; }
            for (int w = 0; w < NW; w++) for (int q = 0; q < 3; q++) {
                v1[q] += __builtin_popcountll(mask1.w[w] & CM1[q].w[w] & ~n1.w[w]);
                v0[q] += __builtin_popcountll(mask0.w[w] & CM0[q].w[w] & ~n0.w[w]);
            }
            if (!ip_ok(UT, v1, v0, rem - 1, c->cx, c->cy)) { skip = 1; childpruned++; }
        }
        r = skip ? 0 : search(c, &n1, &n0, xE, xO, depth + 1, collect, UT);
        if (mt[i] == 0) { c->ne--; c->cx[b % 3]--; } else { c->no--; c->cy[b % 3]--; }
        done = i + 1;
        if (r) break;
        if (mt[i] == 0) bset(xE, b); else bset(xO, b);
    }
    for (int i = 0; i < done; i++) { int b = mb[i]; if (mt[i] == 0) xE->w[b >> 6] &= ~(1ULL << (b & 63)); else xO->w[b >> 6] &= ~(1ULL << (b & 63)); }
    return r;
}

static atomic_int next_node;
static atomic_llong totnodes;
static atomic_llong childpr_total;
static atomic_llong tothist[MAXK];
static int nthreads;
static double tstart;

static void *worker(void *arg) {
    (void)arg;
    Ctx *c = calloc(1, sizeof(Ctx));
    for (;;) {
        if (found) break;
        int i = atomic_fetch_add(&next_node, 1);
        if (i >= nfront) break;
        if (nfront >= 20 && i % (nfront / 20) == 0) { fprintf(stderr, "progress: frontier node %d of %d started at %.0fs\n", i, nfront, now() - tstart); fflush(stderr); }
        Node *nd = &front[i];
        c->ne = nd->ne; c->no = nd->no;
        memcpy(c->E, nd->E, sizeof c->E); memcpy(c->O, nd->O, sizeof c->O);
        for (int r = 0; r < 3; r++) c->cx[r] = c->cy[r] = 0;
        for (int j = 0; j < c->ne; j++) c->cx[c->E[j] % 3]++;
        for (int j = 0; j < c->no; j++) c->cy[c->O[j] % 3]++;
        bs xE = nd->xE, xO = nd->xO;
        search(c, &nd->c1, &nd->c0, &xE, &xO, 1 << 20, 0, NULL);
        if ((i + 1) % 2000 == 0) { fprintf(stderr, "  progress %d/%d  %.0fs\n", i + 1, nfront, now() - tstart); }
    }
    atomic_fetch_add(&totnodes, c->nodes);
    atomic_fetch_add(&childpr_total, childpruned); childpruned = 0;
    for (int i = 0; i < MAXK; i++) atomic_fetch_add(&tothist[i], c->hist[i]);
    free(c);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: rvj N K [threads] [split_depth]\n"); return 2; }
    N = atoi(argv[1]); K = atoi(argv[2]);
    nthreads = argc > 3 ? atoi(argv[3]) : 1;
    split_depth = argc > 4 ? atoi(argv[4]) : 5;
    if (argc > 5) RMIN = atoi(argv[5]);
    if (argc > 6) ORDMIN = atoi(argv[6]);
    if (argc > 7) SIDEMODE = atoi(argv[7]);
    if (argc > 8 && strcmp(argv[8], "-")) load_V(argv[8]);
    if (argc > 9) capE = atoi(argv[9]);
    if (argc > 10) capO = atoi(argv[10]);
    if (argc > 11) CHILDF = atoi(argv[11]);
    if (argc > 12) CFMIN = atoi(argv[12]);
    if (N < 3 || K < 1 || K >= MAXK - 1) { fprintf(stderr, "bad args\n"); return 2; }
    tstart = now();
    setup();
    setup_classes();
    printf("rvj N=%d K=%d threads=%d split_depth=%d M1=%d M0=%d RMIN=%d ORDMIN=%d SIDEMODE=%d classvectors=%d capE=%d capO=%d\n", N, K, nthreads, split_depth, M1, M0, RMIN, ORDMIN, SIDEMODE, nV, capE, capO); fflush(stdout);
    Ctx *c0 = calloc(1, sizeof(Ctx));
    bs c1, cv0, xE, xO; memset(&c1, 0, sizeof c1); memset(&cv0, 0, sizeof cv0); memset(&xE, 0, sizeof xE); memset(&xO, 0, sizeof xO);
    /* b = 0 even shift (a = 0) is forced by n = 2 */
    addE(&c1, &cv0, 0); c0->E[c0->ne++] = 0; c0->cx[0] = 1;
    search(c0, &c1, &cv0, &xE, &xO, 0, 1, NULL);
    printf("frontier nodes: %d\n", nfront); fflush(stdout);
    pthread_t th[64];
    for (int i = 0; i < nthreads; i++) pthread_create(&th[i], NULL, worker, NULL);
    for (int i = 0; i < nthreads; i++) pthread_join(th[i], NULL);
    double t = now() - tstart;
    long long nodes = totnodes + c0->nodes;
    if (found) {
        for (int i = 0; i < solk; i++) for (int j = i + 1; j < solk; j++) if (solA[j] < solA[i]) { int z = solA[i]; solA[i] = solA[j]; solA[j] = z; }
        printf("RESULT N=%d K=%d: SAT  A =", N, K);
        for (int i = 0; i < solk; i++) printf(" %d", solA[i]);
        printf("  (|A|=%d)\n", solk);
    } else printf("RESULT N=%d K=%d: UNSAT (no set of <= %d shifts covers [2,%d])\n", N, K, K, N);
    printf("nodes=%lld  time %.1fs  childfilter_pruned=%lld (CHILDF=%d)\n", nodes, t, (long long)childpr_total + childpruned, CHILDF);
    printf("nodes by remaining budget:"); for (int i = 1; i <= K; i++) printf(" r%d:%lld", i, (long long)tothist[i] + c0->hist[i]); printf("\n");
    return 0;
}
