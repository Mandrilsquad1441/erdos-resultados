/* tabu.c -- tabu search for linear (7,4)-free triple systems with n points and m triples.
   (7,4)-free: every 4 triples cover >= 8 points.  The search keeps the system linear
   (two triples share <= 1 point) and minimises the number of "bad" 4-sets
   (4 triples on <= 7 points).  Output: a free system when found.
   Usage: tabu n m seed maxiters [initfile]
   Build: cc -O3 -march=native -o tabu tabu.c */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAXN 40
#define MAXT 10000
static int n, m;
static int NT;                     /* number of triples C(n,3) */
static int tv[MAXT][3];            /* points of triple */
static uint64_t tmask[MAXT];
static int tpair[MAXT][3];         /* pair ids */
static int pid[MAXN][MAXN];        /* pair id */
static int tid[MAXN][MAXN][MAXN];  /* triple id of sorted x<y<z */
static int pairOcc[MAXN * MAXN];   /* triple in H covering pair, or -1 */
static int inH[MAXT];              /* position+1 in Hlist, 0 if not in H */
static int Hlist[MAXT], Hn;
static int ptl[MAXN][MAXT / 4], ptn[MAXN]; /* triples of H through a point */
static long long bc[MAXT];         /* bad 4-sets containing triple (for H members) */
static long long total;
static uint64_t cov[MAXN];         /* covered pair adjacency */
static long long tabuUntil[MAXT];
static long long iter;

static uint64_t rng_s[2];
static inline uint64_t rnd(void) {
    uint64_t s1 = rng_s[0]; const uint64_t s0 = rng_s[1];
    rng_s[0] = s0; s1 ^= s1 << 23;
    rng_s[1] = s1 ^ s0 ^ (s1 >> 17) ^ (s0 >> 26);
    return rng_s[1] + s0;
}
static inline int rndint(int k) { return (int)(rnd() % (uint64_t)k); }

/* enumerate bad 4-sets {t,a,b,c} with a,b,c in H\{t}.  mode 0: just count.
   mode +1/-1: add/subtract 1 to bc of a,b,c (and t). Returns count. */
static int Nl[256], posN[MAXT], stamp[MAXT], stampv = 1;
static int EXCL = -1;
static long long enumBad(int t, int mode) {
    int nn = 0;
    for (int k = 0; k < 3; k++) {
        int v = tv[t][k];
        for (int i = 0; i < ptn[v]; i++) {
            int a = ptl[v][i];
            if (a == t || a == EXCL) continue;
            if (posN[a]) continue; /* should not happen in linear case */
            Nl[nn++] = a; posN[a] = nn;
        }
    }
    long long cnt = 0;
    for (int i = 0; i < nn; i++) {
        int a = Nl[i];
        uint64_t Ua = tmask[t] | tmask[a];
        for (int j = i + 1; j < nn; j++) {
            int b = Nl[j];
            uint64_t U = Ua | tmask[b];
            int u = __builtin_popcountll(U);
            if (u > 7) continue;
            /* candidates c: triples of H with >=2 points in U (via pairs inside U) */
            int pts[8], np = 0;
            uint64_t x = U;
            while (x) { int v = __builtin_ctzll(x); x &= x - 1; pts[np++] = v; }
            stampv++;
            for (int p = 0; p < np; p++) for (int q = p + 1; q < np; q++) {
                int c = pairOcc[pid[pts[p]][pts[q]]];
                if (c < 0 || c == t || c == a || c == b || c == EXCL) continue;
                if (stamp[c] == stampv) continue;
                stamp[c] = stampv;
                if (__builtin_popcountll(U | tmask[c]) > 7) continue;
                if (posN[c] && posN[c] - 1 < j) continue; /* counted at another pair */
                cnt++;
                if (mode) { bc[a] += mode; bc[b] += mode; bc[c] += mode; bc[t] += mode; }
            }
        }
    }
    for (int i = 0; i < nn; i++) posN[Nl[i]] = 0;
    return cnt;
}

static void addT(int t) {
    long long d = enumBad(t, +1);
    total += d;
    inH[t] = ++Hn; Hlist[Hn - 1] = t;
    for (int k = 0; k < 3; k++) { int v = tv[t][k]; ptl[v][ptn[v]++] = t; }
    for (int k = 0; k < 3; k++) pairOcc[tpair[t][k]] = t;
    int a = tv[t][0], b = tv[t][1], c = tv[t][2];
    cov[a] |= (1ULL << b) | (1ULL << c); cov[b] |= (1ULL << a) | (1ULL << c); cov[c] |= (1ULL << a) | (1ULL << b);
}
static void remT(int t) {
    /* remove from structures first, then subtract its bad sets */
    int pos = inH[t] - 1; int last = Hlist[Hn - 1]; Hlist[pos] = last; inH[last] = pos + 1; Hn--; inH[t] = 0;
    for (int k = 0; k < 3; k++) {
        int v = tv[t][k];
        for (int i = 0; i < ptn[v]; i++) if (ptl[v][i] == t) { ptl[v][i] = ptl[v][--ptn[v]]; break; }
    }
    for (int k = 0; k < 3; k++) pairOcc[tpair[t][k]] = -1;
    int a = tv[t][0], b = tv[t][1], c = tv[t][2];
    cov[a] &= ~((1ULL << b) | (1ULL << c)); cov[b] &= ~((1ULL << a) | (1ULL << c)); cov[c] &= ~((1ULL << a) | (1ULL << b));
    long long d = enumBad(t, -1);
    total -= d;
    bc[t] = 0;
}

static int cand[MAXT];
static int listCand(void) {
    int k = 0; uint64_t all = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
    for (int x = 0; x < n; x++) {
        uint64_t fx = ~cov[x] & all & ~((2ULL << x) - 1);
        uint64_t f1 = fx;
        while (f1) {
            int y = __builtin_ctzll(f1); f1 &= f1 - 1;
            uint64_t fz = fx & ~cov[y] & ~((2ULL << y) - 1);
            while (fz) { int z = __builtin_ctzll(fz); fz &= fz - 1; cand[k++] = tid[x][y][z]; }
        }
    }
    return k;
}

static void printH(FILE *f) {
    fprintf(f, "%d\n", n);
    for (int i = 0; i < Hn; i++) { int t = Hlist[i]; fprintf(f, "%d %d %d\n", tv[t][0], tv[t][1], tv[t][2]); }
}


static int pairConf(int t, int *who) { /* number of distinct H triples sharing a pair with t */
    int k = 0;
    for (int q = 0; q < 3; q++) { int c = pairOcc[tpair[t][q]]; if (c >= 0) { int dup = 0; for (int i = 0; i < k; i++) if (who[i] == c) dup = 1; if (!dup) who[k++] = c; } }
    return k;
}
int main(int argc, char **argv) {
    if (argc < 7) { fprintf(stderr, "usage: sa n m seed maxiters T0 T1 [initfile]\n"); return 1; }
    n = atoi(argv[1]); m = atoi(argv[2]); uint64_t seed = strtoull(argv[3], 0, 10); long long maxit = atoll(argv[4]);
    double T0 = atof(argv[5]), T1 = atof(argv[6]);
    rng_s[0] = seed * 0x9E3779B97F4A7C15ULL + 1; rng_s[1] = (seed + 7) * 0xBF58476D1CE4E5B9ULL + 3;
    for (int i = 0; i < 20; i++) rnd();
    int p = 0; for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++) { pid[x][y] = pid[y][x] = p++; }
    NT = 0;
    for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++) for (int z = y + 1; z < n; z++) {
        tv[NT][0] = x; tv[NT][1] = y; tv[NT][2] = z; tmask[NT] = (1ULL << x) | (1ULL << y) | (1ULL << z);
        tpair[NT][0] = pid[x][y]; tpair[NT][1] = pid[x][z]; tpair[NT][2] = pid[y][z]; tid[x][y][z] = NT; NT++; }
    for (int i = 0; i < p; i++) pairOcc[i] = -1;
    Hn = 0; total = 0;
    if (argc > 7) {
        FILE *f = fopen(argv[7], "r"); int nn; if (!f || fscanf(f, "%d", &nn) != 1) { fprintf(stderr, "bad init\n"); return 1; }
        int a[3];
        while (fscanf(f, "%d %d %d", &a[0], &a[1], &a[2]) == 3) {
            for (int i = 0; i < 3; i++) for (int j = i + 1; j < 3; j++) if (a[j] < a[i]) { int s = a[i]; a[i] = a[j]; a[j] = s; }
            int t = tid[a[0]][a[1]][a[2]];
            if (pairOcc[tpair[t][0]] < 0 && pairOcc[tpair[t][1]] < 0 && pairOcc[tpair[t][2]] < 0 && Hn < m) addT(t);
        }
        fclose(f);
    }
    while (Hn < m) {
        int k = listCand(); if (k == 0) { fprintf(stderr, "no candidate\n"); return 1; }
        long long best = 1LL << 60; int bt = -1, ties = 0;
        for (int i = 0; i < k; i++) { long long d = enumBad(cand[i], 0); if (d < best) { best = d; bt = cand[i]; ties = 1; } else if (d == best && rndint(++ties) == 0) bt = cand[i]; }
        addT(bt);
    }
    clock_t t0 = clock();
    long long bestTotal = total;
    fprintf(stderr, "init total=%lld\n", total);
    double lg = log(T1 / T0);
    long long cycle = maxit; /* one annealing cycle per maxit, repeated */
    int who[3];
    long long acc = 0;
    for (iter = 1; ; iter++) {
        if (total == 0) break;
        long long ci = iter % cycle;
        if (ci == 0) { if (iter >= cycle * 1000) break; fprintf(stderr, "cycle end it=%lld total=%lld best=%lld acc=%lld %.1fs\n", iter, total, bestTotal, acc, (double)(clock() - t0) / CLOCKS_PER_SEC); acc = 0; }
        double T = T0 * exp(lg * (double)ci / (double)cycle);
        int t = rndint(NT);
        if (inH[t]) continue;
        int k = pairConf(t, who);
        int r;
        if (k >= 2) continue;
        if (k == 1) r = who[0];
        else {
            /* choose r: half the time a conflicting triple, else uniform */
            r = Hlist[rndint(Hn)];
            if (total > 0 && (rnd() & 1)) { for (int tries = 0; tries < 30; tries++) { int rr = Hlist[rndint(Hn)]; if (bc[rr] > 0) { r = rr; break; } } }
        }
        EXCL = r; long long d = enumBad(t, 0); EXCL = -1;
        long long delta = d - bc[r];
        if (delta <= 0 || (double)(rnd() >> 11) * (1.0 / 9007199254740992.0) < exp(-(double)delta / T)) {
            remT(r); addT(t); acc++;
            if (total < bestTotal) { bestTotal = total; }
        }
    }
    if (total == 0) {
        fprintf(stderr, "FOUND n=%d m=%d at iter %lld (%.1fs)\n", n, m, iter, (double)(clock() - t0) / CLOCKS_PER_SEC);
        printH(stdout);
        return 0;
    }
    fprintf(stderr, "not found, best=%lld\n", bestTotal);
    return 3;
}
