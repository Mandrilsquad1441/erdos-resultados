/* rmfill.c -- like rmext, but the added triples are arbitrary triples on the SAME n points
   (no new point); removed triples are not re-added.
   original: rmext.c -- for a (7,4)-free system S (n points, m triples) and j in {0..J}:
   for every set R of j triples of S, compute the maximum degree d of a new point n that can be
   added to S - R (triples {n,a,b}, general freeness check).  Reports every R with m - j + d > m
   (i.e. d > j), and the best total.  Usage: rmext file J [maxprint] */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int n, m, J; static uint64_t S[256], T[256];
static int np; static uint64_t CT[20000];
static int okAdd(uint64_t t, int len) {
    for (int i = 0; i < len; i++) { if (T[i] == t) return 0; uint64_t u1 = t | T[i]; if (__builtin_popcountll(u1) > 7) continue;
        for (int j = i + 1; j < len; j++) { uint64_t u2 = u1 | T[j]; if (__builtin_popcountll(u2) > 7) continue;
            for (int l = j + 1; l < len; l++) if (__builtin_popcountll(u2 | T[l]) <= 7) return 0; } }
    return 1;
}
static int best, need, curp[64], bestp[64];
static void dfs(int *cand, int nc, int d, int len) {
    if (d > best) { best = d; for (int i = 0; i < d; i++) bestp[i] = curp[i]; }
    if (d + nc <= best) return;
    int nb[20000];
    for (int i = 0; i < nc; i++) {
        if (d + (nc - i) <= best) return;
        int p = cand[i]; T[len] = CT[p]; curp[d] = p;
        int nn = 0; for (int q = i + 1; q < nc; q++) { uint64_t t = CT[cand[q]]; if (okAdd(t, len + 1)) nb[nn++] = cand[q]; }
        dfs(nb, nn, d + 1, len + 1);
    }
}
static int maxprint = 20, printed = 0, overall = 0;
static int rem[8];
static void evalR(int j) {
    int len = 0;
    for (int i = 0; i < m; i++) { int skip = 0; for (int q = 0; q < j; q++) if (rem[q] == i) skip = 1; if (!skip) T[len++] = S[i]; }
    static int cand[20000]; int nc = 0;
    for (int p = 0; p < np; p++) { int isRem = 0; for (int q = 0; q < j; q++) if (S[rem[q]] == CT[p]) isRem = 1; if (!isRem && okAdd(CT[p], len)) cand[nc++] = p; }
    best = j; /* only interested in d > j */
    dfs(cand, nc, 0, len);
    if (best > j) {
        if (m - j + best > overall) overall = m - j + best;
        if (printed < maxprint) { printed++;
            printf("remove"); for (int q = 0; q < j; q++) printf(" #%d", rem[q]); printf(" add %d triples:", best);
            for (int i = 0; i < best; i++) { printf(" {"); int fst = 1; for (int v = 0; v < n; v++) if (CT[bestp[i]] >> v & 1) { printf(fst ? "%d" : ",%d", v); fst = 0; } printf("}"); } printf("  total %d\n", m - j + best); fflush(stdout); }
    }
}
static long long count = 0;
static void rec(int start, int j, int depth) {
    if (depth == j) { count++; evalR(j); return; }
    for (int i = start; i < m; i++) { rem[depth] = i; rec(i + 1, j, depth + 1); }
}
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); if (!f || fscanf(f, "%d", &n) != 1) return 1;
    int a, b, c; m = 0; while (fscanf(f, "%d %d %d", &a, &b, &c) == 3) S[m++] = (1ULL << a) | (1ULL << b) | (1ULL << c);
    J = atoi(argv[2]); if (argc > 3) maxprint = atoi(argv[3]);
    np = 0; for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++) for (int z = y + 1; z < n; z++) { uint64_t t = (1ULL << x) | (1ULL << y) | (1ULL << z); int in = 0; for (int i = 0; i < m; i++) if (S[i] == t) in = 1; if (!in) CT[np++] = t; }
    for (int j = 0; j <= J; j++) { count = 0; rec(0, j, 0); printf("j=%d: %lld removal sets examined; best total so far %d\n", j, count, overall); fflush(stdout); }
    return 0;
}
