// Tabu search for colourings of {0..N-1} with K colours such that every
// 4-AP (a,a+d,a+2d,a+3d), d>=1, gets >= 3 distinct colours.
// Cost of an AP = number of equal colour pairs among its 6 pairs minus 1, floored at 0
// (graded, mode g=1) or indicator of "<=2 distinct colours" (mode g=0).
// Usage: tabu N K seed maxiters [initfile] [g]
//   initfile: a line of digits (colours) of length <= N; remaining positions random.
//   Prints the solution as a digit string when cost 0 is reached.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXN 400
#define MAXK 16
static int N, K, G = 1;
static int nap;
static int (*ap)[4];
static int *inc_cnt, **inc_ap; // per position: list of ap indices
static int col[MAXN];
static int apcost[MAXN * MAXN];
static int conf[MAXN]; static int nbad = 0;
static long long delta[MAXN][MAXK];
static long long tabu_until[MAXN][MAXK];
static unsigned long long rs;
static inline unsigned long long rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }

static inline int costq(int a, int b, int c, int d) {
    int e = (a == b) + (a == c) + (a == d) + (b == c) + (b == d) + (c == d);
    if (G) return e > 1 ? e - 1 : 0;
    return e > 1 ? 1 : 0;
}
static inline int apc(int i) {
    int *p = ap[i];
    return costq(col[p[0]], col[p[1]], col[p[2]], col[p[3]]);
}
// contribution of AP i to delta[y][c] for each colour, y = position index j in AP
static void addcontrib(int i, int sign) {
    int *p = ap[i];
    int base = apcost[i];
    int cc[4] = {col[p[0]], col[p[1]], col[p[2]], col[p[3]]};
    for (int j = 0; j < 4; j++) {
        int y = p[j];
        int save = cc[j];
        for (int c = 0; c < K; c++) {
            cc[j] = c;
            int v = costq(cc[0], cc[1], cc[2], cc[3]) - base;
            delta[y][c] += sign * v;
        }
        cc[j] = save;
    }
}

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage\n"); return 1; }
    N = atoi(argv[1]); K = atoi(argv[2]);
    rs = strtoull(argv[3], 0, 10) * 2654435761ULL + 88172645463325252ULL;
    long long maxit = atoll(argv[4]);
    const char *initf = argc > 5 ? argv[5] : NULL;
    if (argc > 6) G = atoi(argv[6]);
    // build APs
    ap = malloc(sizeof(int[4]) * N * N);
    nap = 0;
    for (int d = 1; 3 * d < N; d++)
        for (int a = 0; a + 3 * d < N; a++) {
            ap[nap][0] = a; ap[nap][1] = a + d; ap[nap][2] = a + 2 * d; ap[nap][3] = a + 3 * d; nap++;
        }
    inc_cnt = calloc(N, sizeof(int));
    inc_ap = malloc(N * sizeof(int *));
    for (int i = 0; i < nap; i++) for (int j = 0; j < 4; j++) inc_cnt[ap[i][j]]++;
    for (int x = 0; x < N; x++) { inc_ap[x] = malloc(inc_cnt[x] * sizeof(int)); inc_cnt[x] = 0; }
    for (int i = 0; i < nap; i++) for (int j = 0; j < 4; j++) { int x = ap[i][j]; inc_ap[x][inc_cnt[x]++] = i; }
    for (int x = 0; x < N; x++) col[x] = rnd() % K;
    if (initf && strcmp(initf, "-") != 0) {
        FILE *f = fopen(initf, "r");
        char buf[4096];
        if (f && fgets(buf, sizeof buf, f)) {
            int L = 0;
            for (int i = 0; buf[i] && L < N; i++) if (buf[i] >= '0' && buf[i] <= '9') col[L++] = buf[i] - '0';
            else if (buf[i] >= 'a' && buf[i] <= 'z') col[L++] = buf[i] - 'a' + 10;
            fprintf(stderr, "loaded %d entries\n", L);
        }
        if (f) fclose(f);
    }
    for (int x = 0; x < N; x++) if (col[x] >= K) col[x] = rnd() % K;
    long long cost = 0;
    memset(delta, 0, sizeof delta);
    for (int i = 0; i < nap; i++) { apcost[i] = apc(i); cost += apcost[i]; if (apcost[i]) { nbad++; for (int j = 0; j < 4; j++) conf[ap[i][j]]++; } }
    for (int i = 0; i < nap; i++) addcontrib(i, 1);
    long long best = cost;
    memset(tabu_until, 0, sizeof tabu_until);
    int cand_x[MAXN * MAXK], cand_c[MAXN * MAXK];
    
    time_t t0 = time(0);
    for (long long it = 1; it <= maxit; it++) {
        if (cost == 0) break;
        // positions in conflicting APs
        long long bd = 1LL << 60; int nc = 0;
        for (int x = 0; x < N; x++) {
            if (!conf[x]) continue;
            for (int c = 0; c < K; c++) {
                if (c == col[x]) continue;
                long long dv = delta[x][c];
                int istabu = tabu_until[x][c] > it;
                if (istabu && !(cost + dv < best)) continue;
                if (dv < bd) { bd = dv; nc = 0; }
                if (dv == bd) { cand_x[nc] = x; cand_c[nc] = c; nc++; }
            }
        }
        if (nc == 0) continue;
        int r = rnd() % nc;
        int x = cand_x[r], c = cand_c[r];
        int old = col[x];
        // update
        for (int t = 0; t < inc_cnt[x]; t++) addcontrib(inc_ap[x][t], -1);
        col[x] = c;
        for (int t = 0; t < inc_cnt[x]; t++) {
            int i = inc_ap[x][t];
            int nv = apc(i);
            cost += nv - apcost[i];
            if ((nv > 0) != (apcost[i] > 0)) { int s = nv > 0 ? 1 : -1; nbad += s; for (int j = 0; j < 4; j++) conf[ap[i][j]] += s; }
            apcost[i] = nv;
        }
        for (int t = 0; t < inc_cnt[x]; t++) addcontrib(inc_ap[x][t], 1);
        int ncf = nbad;
        tabu_until[x][old] = it + 10 + rnd() % (ncf + 1) * 1 + (rnd() % 10);
        if (cost < best) {
            best = cost;
        }
        if ((it & ((1 << 20) - 1)) == 0) {
            fprintf(stderr, "it %lld cost %lld best %lld t=%lds\n", it, cost, best, (long)(time(0) - t0));
        }
    }
    if (cost == 0) {
        printf("SOLVED N=%d K=%d: ", N, K);
        for (int x = 0; x < N; x++) printf("%c", col[x] < 10 ? '0' + col[x] : 'a' + col[x] - 10);
        printf("\n");
        return 0;
    }
    printf("FAIL N=%d K=%d best=%lld\n", N, K, best);
    return 2;
}
