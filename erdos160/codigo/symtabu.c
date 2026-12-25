// Tabu search with an imposed reflection symmetry: colour(N-1-x) = pi(colour(x)),
// pi an involution of the K colours swapping pairs (0,1),(2,3),...,(2s-2,2s-1), fixing the rest.
// Variables = orbits {x, N-1-x}. Every 4-AP must get >= 3 distinct colours.
// Usage: symtabu N K s seed maxiters [initfile|-]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAXN 512
#define MAXK 16
static int N, K, S, nap, nvar;
static int (*ap)[4];
static int var_of[MAXN], mir[MAXN];
static int *inc_cnt, **inc_ap;
static int val[MAXN], pi_[MAXK];
static int apcost[MAXN * MAXN / 2];
static int conf[MAXN], nbad;
static long long delta[MAXN][MAXK], tabu_until[MAXN][MAXK];
static unsigned long long rs;
static inline unsigned long long rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static inline int costq(int a, int b, int c, int d) {
    int e = (a == b) + (a == c) + (a == d) + (b == c) + (b == d) + (c == d);
    return e > 1 ? e - 1 : 0;
}
static inline int colp(int p) { int v = val[var_of[p]]; return mir[p] ? pi_[v] : v; }
static inline int apc(int i) { int *p = ap[i]; return costq(colp(p[0]), colp(p[1]), colp(p[2]), colp(p[3])); }
static void addcontrib(int i, int sign) {
    int *p = ap[i]; int base = apcost[i];
    int cc[4] = {colp(p[0]), colp(p[1]), colp(p[2]), colp(p[3])};
    int done[4] = {-1, -1, -1, -1};
    for (int j = 0; j < 4; j++) {
        int o = var_of[p[j]]; int dup = 0;
        for (int u = 0; u < j; u++) if (done[u] == o) dup = 1;
        done[j] = o; if (dup) continue;
        int dd[4];
        for (int c = 0; c < K; c++) {
            for (int u = 0; u < 4; u++) dd[u] = (var_of[p[u]] == o) ? (mir[p[u]] ? pi_[c] : c) : cc[u];
            delta[o][c] += sign * (costq(dd[0], dd[1], dd[2], dd[3]) - base);
        }
    }
}
int main(int argc, char **argv) {
    if (argc < 6) { fprintf(stderr, "usage: symtabu N K s seed maxiters [init]\n"); return 1; }
    N = atoi(argv[1]); K = atoi(argv[2]); S = atoi(argv[3]);
    rs = strtoull(argv[4], 0, 10) * 2654435761ULL + 88172645463325252ULL; for (int i = 0; i < 10; i++) rnd();
    long long maxit = atoll(argv[5]);
    const char *initf = argc > 6 ? argv[6] : "-";
    for (int c = 0; c < K; c++) pi_[c] = c;
    for (int t = 0; t < S; t++) { pi_[2 * t] = 2 * t + 1; pi_[2 * t + 1] = 2 * t; }
    nvar = (N + 1) / 2;
    for (int x = 0; x < N; x++) {
        int y = N - 1 - x;
        if (x <= y) { var_of[x] = x; mir[x] = 0; } else { var_of[x] = y; mir[x] = 1; }
    }
    ap = malloc(sizeof(int[4]) * N * N / 2 + 64); nap = 0;
    for (int d = 1; 3 * d < N; d++) for (int a = 0; a + 3 * d < N; a++) {
        // keep one AP of each mirror pair: AP (a,d) mirrors to (N-1-(a+3d), d)
        int am = N - 1 - (a + 3 * d);
        if (am < a) continue;
        ap[nap][0] = a; ap[nap][1] = a + d; ap[nap][2] = a + 2 * d; ap[nap][3] = a + 3 * d; nap++;
    }
    inc_cnt = calloc(nvar, sizeof(int)); inc_ap = malloc(nvar * sizeof(int *));
    for (int pass = 0; pass < 2; pass++) {
        for (int o = 0; o < nvar; o++) { if (pass) inc_ap[o] = malloc((inc_cnt[o] + 1) * sizeof(int)); inc_cnt[o] = 0; }
        for (int i = 0; i < nap; i++) {
            int seen[4], ns = 0;
            for (int j = 0; j < 4; j++) {
                int o = var_of[ap[i][j]], dup = 0;
                for (int u = 0; u < ns; u++) if (seen[u] == o) dup = 1;
                if (dup) continue; seen[ns++] = o;
                if (pass) inc_ap[o][inc_cnt[o]] = i; inc_cnt[o]++;
            }
        }
    }
    // centre (N odd) must take a pi-fixed colour: restrict
    int centre = (N % 2) ? N / 2 : -1;
    for (int o = 0; o < nvar; o++) val[o] = rnd() % K;
    if (strcmp(initf, "-")) {
        FILE *f = fopen(initf, "r"); char buf[8192]; int L = 0;
        if (f && fgets(buf, sizeof buf, f)) for (int i = 0; buf[i] && L < nvar; i++) if (buf[i] >= '0' && buf[i] <= '9') val[L++] = buf[i] - '0';
        if (f) fclose(f);
    }
    if (centre >= 0) while (pi_[val[centre]] != val[centre]) val[centre] = rnd() % K;
    long long cost = 0; nbad = 0;
    for (int i = 0; i < nap; i++) { apcost[i] = apc(i); cost += apcost[i]; if (apcost[i]) { nbad++; for (int j = 0; j < 4; j++) conf[var_of[ap[i][j]]]++; } }
    for (int i = 0; i < nap; i++) addcontrib(i, 1);
    long long best = cost; int candx[MAXN * MAXK], candc[MAXN * MAXK];
    time_t t0 = time(0); long long it;
    for (it = 1; it <= maxit && cost > 0; it++) {
        long long bd = 1LL << 60; int nc = 0;
        for (int o = 0; o < nvar; o++) {
            if (!conf[o]) continue;
            for (int c = 0; c < K; c++) {
                if (c == val[o]) continue;
                if (o == centre && pi_[c] != c) continue;
                long long dv = delta[o][c];
                if (tabu_until[o][c] > it && !(cost + dv < best)) continue;
                if (dv < bd) { bd = dv; nc = 0; }
                if (dv == bd) { candx[nc] = o; candc[nc] = c; nc++; }
            }
        }
        if (!nc) continue;
        int r = rnd() % nc, o = candx[r], c = candc[r], old = val[o];
        for (int t = 0; t < inc_cnt[o]; t++) addcontrib(inc_ap[o][t], -1);
        val[o] = c;
        for (int t = 0; t < inc_cnt[o]; t++) {
            int i = inc_ap[o][t]; int nv = apc(i);
            cost += nv - apcost[i];
            if ((nv > 0) != (apcost[i] > 0)) { int s = nv > 0 ? 1 : -1; nbad += s; for (int j = 0; j < 4; j++) conf[var_of[ap[i][j]]] += s; }
            apcost[i] = nv;
        }
        for (int t = 0; t < inc_cnt[o]; t++) addcontrib(inc_ap[o][t], 1);
        tabu_until[o][old] = it + 5 + rnd() % (nbad + 1) + rnd() % 6;
        if (cost < best) best = cost;
        if ((it & ((1 << 21) - 1)) == 0) fprintf(stderr, "it %lld cost %lld best %lld t=%lds\n", it, cost, best, (long)(time(0) - t0));
    }
    if (cost == 0) {
        printf("SOLVED N=%d K=%d s=%d t=%lds: ", N, K, S, (long)(time(0) - t0));
        for (int x = 0; x < N; x++) { int v = colp(x); printf("%c", v < 10 ? '0' + v : 'a' + v - 10); }
        printf("\n"); return 0;
    }
    printf("FAIL N=%d K=%d s=%d best=%lld\n", N, K, S, best); return 2;
}
