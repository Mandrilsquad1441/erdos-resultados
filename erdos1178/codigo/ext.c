/* ext.c -- for a (7,4)-free system S on n points, find the maximum number d of triples
   {n,a,b} through ONE new point n that can be added keeping the system free
   (general check, linearity not required).  Exhaustive DFS over pairs {a,b}.
   Usage: ext < file   (file: n, then triples).  Prints d and one optimal extension. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int n, m; static uint64_t T[4096];
static int np; static int pa[2000], pb[2000];
static int best = 0, cur[64], bestset[64];
static int okAdd(uint64_t t, int k) { /* T[0..k-1] current system, t new: any 3 of them with t on <=7 pts? */
    for (int i = 0; i < k; i++) { uint64_t u1 = t | T[i]; if (__builtin_popcountll(u1) > 7) continue;
        for (int j = i + 1; j < k; j++) { uint64_t u2 = u1 | T[j]; if (__builtin_popcountll(u2) > 7) continue;
            for (int l = j + 1; l < k; l++) if (__builtin_popcountll(u2 | T[l]) <= 7) return 0; } }
    return 1;
}
static int candOK[2000];
static void dfs(int start, int d, int k) {
    if (d > best) { best = d; for (int i = 0; i < d; i++) bestset[i] = cur[i]; }
    for (int p = start; p < np; p++) {
        if (!candOK[p]) continue;
        uint64_t t = (1ULL << n) | (1ULL << pa[p]) | (1ULL << pb[p]);
        /* bound: remaining pairs */
        int rem = 0; for (int q = p; q < np; q++) rem += candOK[q];
        if (d + rem <= best) return;
        /* also each new triple uses 2 old points; new triples pairwise share only point n unless pairs overlap */
        if (!okAdd(t, k)) continue;
        T[k] = t; cur[d] = p;
        dfs(p + 1, d + 1, k + 1);
    }
}
int main(void) {
    if (scanf("%d", &n) != 1) return 1; int a, b, c; m = 0;
    while (scanf("%d %d %d", &a, &b, &c) == 3) T[m++] = (1ULL << a) | (1ULL << b) | (1ULL << c);
    np = 0; for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++) { pa[np] = x; pb[np] = y; np++; }
    for (int p = 0; p < np; p++) candOK[p] = okAdd((1ULL << n) | (1ULL << pa[p]) | (1ULL << pb[p]), m);
    int c0 = 0; for (int p = 0; p < np; p++) c0 += candOK[p];
    dfs(0, 0, m);
    printf("n=%d m=%d singly-addable pairs=%d max_new_point_degree=%d :", n, m, c0, best);
    for (int i = 0; i < best; i++) printf(" {%d,%d,%d}", n, pa[bestset[i]], pb[bestset[i]]);
    printf("\n");
    return 0;
}
