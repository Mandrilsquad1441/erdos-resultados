// q33h.c -- heuristic (tabu local search) for witnesses: k offsets covering {0..N}.
// Only used to FIND witnesses quickly; every witness is re-checked by the exact programs/checker.
// Usage: q33h N k iters seed   -> prints FOUND {D} or NOTFOUND
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MX 520
static int N, K;
static int cov[MX], inD[MX], D[64];
static int tabu[MX];
static uint64_t rs = 88172645463325252ULL;
static inline uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }

static int unc_list[MX], unc_pos[MX], nunc;
static void unc_add(int t) { unc_pos[t] = nunc; unc_list[nunc++] = t; }
static void unc_del(int t) { int p = unc_pos[t]; int last = unc_list[--nunc]; unc_list[p] = last; unc_pos[last] = p; }

static void addoff(int d) { inD[d] = 1; for (int m = 0; d + m * m <= N; m++) { int t = d + m * m; if (cov[t]++ == 0) unc_del(t); } }
static void deloff(int d) { inD[d] = 0; for (int m = 0; d + m * m <= N; m++) { int t = d + m * m; if (--cov[t] == 0) unc_add(t); } }

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: q33h N k iters seed\n"); return 1; }
    N = atoi(argv[1]); K = atoi(argv[2]); long long iters = atoll(argv[3]); rs ^= (uint64_t)atoll(argv[4]) * 0x9E3779B97F4A7C15ULL;
    memset(cov, 0, sizeof cov); memset(inD, 0, sizeof inD); nunc = 0;
    for (int t = 0; t <= N; t++) unc_add(t);
    // initial: 0, then greedy max new coverage
    addoff(0); D[0] = 0;
    for (int i = 1; i < K; i++) {
        int bd = -1, bg = -1;
        for (int d = 1; d <= N; d++) if (!inD[d]) { int g = 0; for (int m = 0; d + m * m <= N; m++) if (!cov[d + m * m]) g++; g = g * 1000 + (int)(rnd() % 1000); if (g > bg) { bg = g; bd = d; } }
        addoff(bd); D[i] = bd;
    }
    int best = nunc;
    for (long long it = 1; it <= iters && nunc > 0; it++) {
        // pick a random uncovered target, try all (add y in H_t, remove x in D\{0}) pairs
        int t = unc_list[rnd() % nunc];
        int bestdelta = 1 << 30, bx = -1, by = -1, ties = 0;
        for (int j = 0; j * j <= t; j++) {
            int y = t - j * j; if (inD[y]) continue;
            // gain of adding y
            int gain = 0; for (int m = 0; y + m * m <= N; m++) if (!cov[y + m * m]) gain++;
            for (int i = 1; i < K; i++) {
                int x = D[i];
                if (tabu[x] > it && 0) continue;
                // loss of removing x given y added: targets of x with cov==1 not covered by y
                int loss = 0;
                for (int m = 0; x + m * m <= N; m++) { int s = x + m * m; if (cov[s] == 1) { int r = s - y; int cy = 0; if (r >= 0) { int q = 0; while ((q + 1) * (q + 1) <= r) q++; cy = (q * q == r); } if (!cy) loss++; } }
                int delta = loss - gain;
                int istabu = tabu[y] > it;
                if (istabu && nunc + delta >= best) continue;   // aspiration
                if (delta < bestdelta) { bestdelta = delta; bx = i; by = y; ties = 1; }
                else if (delta == bestdelta && (rnd() % (++ties)) == 0) { bx = i; by = y; }
            }
        }
        if (bx < 0) continue;
        int x = D[bx];
        deloff(x); addoff(by); D[bx] = by;
        tabu[x] = it + 5 + (int)(rnd() % 10);
        if (nunc < best) best = nunc;
    }
    if (nunc == 0) {
        // sort and print
        for (int a = 1; a < K; a++) { int v = D[a], b = a - 1; while (b >= 0 && D[b] > v) { D[b + 1] = D[b]; b--; } D[b + 1] = v; }
        printf("FOUND N=%d k=%d D={", N, K); for (int i = 0; i < K; i++) printf("%d%s", D[i], i + 1 < K ? "," : ""); printf("}\n");
        return 0;
    }
    printf("NOTFOUND N=%d k=%d best_uncovered=%d\n", N, K, best);
    return 0;
}
