/* exact.c -- exhaustive check of small values of M(n) = f_3(n;7,4), written independently of the
   search programs.  Decides whether a (7,4)-free system with m triples on n points exists.
   Plain DFS over triples in lexicographic order; the first (smallest) triple is fixed to {0,1,2}
   (relabel the points of any non-empty system), every partial system is tested with the general
   union test (any 4 triples must cover >= 8 points; no linearity assumed).
   Usage: exact n m   -> prints "exists" with a witness, or "none" */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int n, m, NT; static uint64_t C[4096]; static uint64_t S[64]; static long long nodes = 0;
static int ok(uint64_t t, int k) {
    for (int i = 0; i < k; i++) { uint64_t u1 = t | S[i]; if (__builtin_popcountll(u1) > 7) continue;
        for (int j = i + 1; j < k; j++) { uint64_t u2 = u1 | S[j]; if (__builtin_popcountll(u2) > 7) continue;
            for (int l = j + 1; l < k; l++) if (__builtin_popcountll(u2 | S[l]) <= 7) return 0; } }
    return 1;
}
static int dfs(int start, int k) {
    nodes++;
    if (k == m) return 1;
    if (NT - start < m - k) return 0;
    for (int i = start; i < NT; i++) {
        if (NT - i < m - k) return 0;
        if (!ok(C[i], k)) continue;
        S[k] = C[i];
        if (dfs(i + 1, k + 1)) return 1;
    }
    return 0;
}
int main(int argc, char **argv) {
    n = atoi(argv[1]); m = atoi(argv[2]); NT = 0;
    for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++) for (int z = y + 1; z < n; z++) C[NT++] = (1ULL << x) | (1ULL << y) | (1ULL << z);
    S[0] = C[0]; /* {0,1,2} is the lexicographically first triple */
    int r = (m == 0) ? 1 : dfs(1, 1);
    printf("n=%d m=%d: %s (nodes %lld)\n", n, m, r ? "exists" : "none", nodes);
    if (r) { for (int i = 0; i < m; i++) { for (int v = 0; v < n; v++) if (S[i] >> v & 1) printf("%d ", v); printf("| "); } printf("\n"); }
    return 0;
}
