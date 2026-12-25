/* ogr.c -- least length OGR(k) of a Golomb ruler with k marks, k = 2..K,
 * computed from scratch: for each k and each length L = C(k,2), C(k,2)+1, ...
 * an exhaustive left-to-right search decides whether a k-mark ruler of
 * length exactly L exists.  Pruning uses only OGR(j) for j < k, computed
 * earlier by this same program (a sub-ruler with j marks has length >= OGR(j)).
 * Differences are kept in a 128-bit set, so L <= 127.
 * usage: ogr K
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef unsigned __int128 u128;
static int k, L, ogr[32];
static int marks[32];
static long long nodes;
static int found;

/* marks[0..c-1] placed (marks[0]=0), right end L fixed.  R has bit (L-m) for each placed m. */
static void dfs(int c, u128 R, u128 dset) {
    nodes++;
    int rem = k - c - 1;               /* marks still to place strictly inside, including this one */
    /* this placement x: then rem-1 marks remain strictly between x and L */
    int last = marks[c - 1];
    int xmin = last + 1;
    int xmax = L - ogr[rem + 1];       /* x, (rem-1) marks, L form a ruler with rem+1 marks */
    for (int x = xmin; x <= xmax && !found; x++) {
        /* left part [0,x] has c+1 marks */
        if (x < ogr[c + 1]) continue;
        u128 nd = R >> (L - x);       /* bits x - m for placed m */
        int dr = L - x;
        if (nd & dset) continue;
        if ((dset >> dr) & 1) continue;
        if ((nd >> dr) & 1) continue;  /* x - m == L - x */
        if (rem == 1) {
            /* reflection: first gap <= last gap */
            if (marks[1 < c ? 1 : 0] > dr && c >= 2) continue;
            if (c == 1 && x > dr) continue;
            marks[c] = x;
            found = 1;
            printf("  ruler k=%d L=%d:", k, L);
            for (int i = 0; i <= c; i++) printf(" %d", marks[i]);
            printf(" %d\n", L);
            return;
        }
        marks[c] = x;
        dfs(c + 1, R | ((u128)1 << (L - x)), dset | nd | ((u128)1 << dr));
    }
}

int main(int argc, char **argv) {
    int K = atoi(argv[1]);
    ogr[0] = 0; ogr[1] = 0; ogr[2] = 1;
    clock_t c0 = clock();
    for (k = 3; k <= K; k++) {
        long long tot = 0;
        for (L = k * (k - 1) / 2; L <= 127; L++) {
            nodes = 0; found = 0;
            marks[0] = 0;
            /* mark 0 placed, right end L placed: difference L used */
            dfs(1, (u128)1 << L, (u128)1 << L);
            tot += nodes;
            if (found) break;
        }
        ogr[k] = L;
        printf("OGR(%d) = %d  nodes=%lld  cpu=%.1fs\n", k, L, tot, (double)(clock() - c0) / CLOCKS_PER_SEC);
        fflush(stdout);
    }
    return 0;
}
