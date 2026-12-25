/* m1109.c -- independent check for Erdos #1109 (own code).
 * Question: is there A ⊆ {1..N}, |A| = K, with every a+b (a,b in A, a=b allowed) squarefree?
 * Reduction (proved in the write-up, re-derived here): every a is odd and squarefree (2a squarefree),
 * all a are congruent mod 4, and for p = 3, 5 the residues mod p^2 avoid having both r and -r.
 * So A lies in one of 2 * 16 * 4096 graphs (class mod 4, side of each pair {r,-r} mod 9 and mod 25);
 * vertices = admissible a <= N in those classes, edges = a+b squarefree. Search a K-clique by
 * branch and bound with a greedy-colouring bound on bitsets.
 * usage: m1109 N K [c9lo c9hi]   (c9 = 0..31 enumerates class mod 4 x profile mod 9; default all)
 * prints FOUND lines with a K-set (checked literally) or "NONE N K nodes".
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef uint64_t u64;
#define MAXV 1024
#define W 16
static int N, K;
static unsigned char *sqf;
static int vert[MAXV], nv;
static u64 adj[MAXV][W];
static int nw;
static long long nodes;
static int clique[128], csz, found;

static int literal_ok(const int *a, int n) {   /* every a_i + a_j (i <= j) squarefree, by trial division */
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        long s = (long)a[i] + a[j];
        for (long p = 2; p * p <= s; p++) if (s % (p * p) == 0) return 0;
    }
    return 1;
}

static void expand(u64 *P) {
    if (found) return;
    nodes++;
    /* greedy colouring of P in vertex order: order[] and colour bound col[] */
    int order[MAXV], col[MAXV], cnt = 0;
    u64 U[W], Q[W];
    memcpy(U, P, sizeof(u64) * nw);
    int color = 0;
    int left = 0; for (int w = 0; w < nw; w++) left += __builtin_popcountll(U[w]);
    while (left) {
        color++;
        memcpy(Q, U, sizeof(u64) * nw);
        for (int w = 0; w < nw; w++) {
            while (Q[w]) {
                int v = w * 64 + __builtin_ctzll(Q[w]);
                Q[w] &= Q[w] - 1;
                U[w] &= ~(1ULL << (v & 63));
                left--;
                for (int x = 0; x < nw; x++) Q[x] &= ~adj[v][x];
                order[cnt] = v; col[cnt] = color; cnt++;
            }
        }
    }
    for (int i = cnt - 1; i >= 0; i--) {
        if (csz + col[i] < K) return;
        int v = order[i];
        u64 NP[W]; int any = 0;
        for (int x = 0; x < nw; x++) { NP[x] = P[x] & adj[v][x]; any |= NP[x] != 0; }
        clique[csz++] = vert[v];
        if (csz >= K) { found = 1; return; }
        if (any) expand(NP);
        if (found) return;
        csz--;
        P[v >> 6] &= ~(1ULL << (v & 63));
    }
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: m1109 N K [c9lo c9hi]\n"); return 1; }
    N = atoi(argv[1]); K = atoi(argv[2]);
    int lo = argc > 4 ? atoi(argv[3]) : 0, hi = argc > 4 ? atoi(argv[4]) : 31;
    sqf = malloc(2 * N + 2);
    for (int i = 0; i <= 2 * N + 1; i++) sqf[i] = 1;
    for (long p = 2; p * p <= 2 * N + 1; p++) for (long m = p * p; m <= 2 * N + 1; m += p * p) sqf[m] = 0;
    for (int c9 = lo; c9 <= hi; c9++) {
        int c4 = (c9 & 1) ? 3 : 1, p9 = c9 >> 1;          /* p9: 4 bits, side of {1,8},{2,7},{3,6},{4,5} */
        for (int p25 = 0; p25 < 4096; p25++) {            /* 12 bits, side of {r,25-r}, r = 1..12 */
            nv = 0;
            for (int a = c4; a <= N; a += 4) {
                if (!sqf[2 * a]) continue;
                int r9 = a % 9, r25 = a % 25;
                if (r9 == 0 || r25 == 0) continue;
                int i9 = r9 <= 4 ? r9 : 9 - r9, s9 = r9 <= 4 ? 0 : 1;
                if (((p9 >> (i9 - 1)) & 1) != s9) continue;
                int i25 = r25 <= 12 ? r25 : 25 - r25, s25 = r25 <= 12 ? 0 : 1;
                if (((p25 >> (i25 - 1)) & 1) != s25) continue;
                if (nv >= MAXV) { fprintf(stderr, "MAXV\n"); return 2; }
                vert[nv++] = a;
            }
            if (nv < K) continue;
            /* order vertices by degree, largest first (colouring then tends to be tighter) */
            static int deg[MAXV], idx[MAXV], tmp[MAXV];
            for (int i = 0; i < nv; i++) { deg[i] = 0; for (int j = 0; j < nv; j++) if (i != j && sqf[vert[i] + vert[j]]) deg[i]++; idx[i] = i; }
            for (int i = 1; i < nv; i++) { int x = idx[i], j = i; while (j > 0 && deg[idx[j - 1]] < deg[x]) { idx[j] = idx[j - 1]; j--; } idx[j] = x; }
            for (int i = 0; i < nv; i++) tmp[i] = vert[idx[i]];
            memcpy(vert, tmp, sizeof(int) * nv);
            nw = (nv + 63) / 64;
            for (int i = 0; i < nv; i++) { memset(adj[i], 0, sizeof(u64) * nw);
                for (int j = 0; j < nv; j++) if (i != j && sqf[vert[i] + vert[j]]) adj[i][j >> 6] |= 1ULL << (j & 63); }
            u64 P[W]; memset(P, 0, sizeof P);
            for (int i = 0; i < nv; i++) P[i >> 6] |= 1ULL << (i & 63);
            csz = 0; found = 0;
            expand(P);
            if (found) {
                if (!literal_ok(clique, K)) { fprintf(stderr, "BAD CLIQUE\n"); return 3; }
                printf("FOUND N=%d K=%d c9=%d p25=%d :", N, K, c9, p25);
                for (int i = 0; i < K; i++) printf(" %d", clique[i]);
                printf("\n");
                return 0;
            }
        }
    }
    printf("NONE N=%d K=%d c9=%d..%d nodes=%lld\n", N, K, lo, hi, nodes);
    return 0;
}
