/* verifyB.c -- Program B: independent verifier of the leaf certificates of Program A.
   Different implementation: subset sums by the classical in-place 0/1 knapsack
   recurrence on a BYTE array (descending loop), no word shifts, no symmetry trick:
   the whole interval [g+1, S-g-1] is scanned explicitly.
   Reads lines "L d K M g S W" (A's format) from stdin; verifies leaves with d <= DmaxB.
   For each verified leaf it recomputes everything from (d,K,M) alone:
     prefix a_n = floor(K/2^(d-n)), b_n = floor(M/2^(d-n)), n=0..d;
     P = subset sums; g' = largest m in [1, floor(S/2)] not in P (0 if none);
   and checks: g' == g, S' == S, P[g]==0, P[m]==1 for all m in [g+1, S-g-1],
   K+1 <= M, M+1 <= 2K (alpha<=beta<=2alpha on the cell),
   max(next a) = 2K+1 <= W+1, max(next b) - min(next a) = 2M+1-2K <= W+1,
   g < 2K = min(next a) <= min(next b).                                     */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char **argv) {
    int DmaxB = argc > 1 ? atoi(argv[1]) : 99;
    char typ[4]; int d; long K, M, g, S, W;
    long nver = 0, nskip = 0, nbad = 0;
    unsigned char *P = NULL; long cap = 0;
    char line[512];
    while (fgets(line, sizeof line, stdin)) {
        if (sscanf(line, "%3s %d %ld %ld %ld %ld %ld", typ, &d, &K, &M, &g, &S, &W) != 7) continue;
        if (typ[0] != 'L') continue;
        if (d > DmaxB) { nskip++; continue; }
        long t[200]; int nt = 0; long S2 = 0;
        for (int n = 0; n <= d; n++) {
            long a = K / (1L << (d - n)), b = M / (1L << (d - n));
            t[nt++] = a; t[nt++] = b; S2 += a + b;
        }
        if (S2 + 1 > cap) { cap = S2 + 1; P = realloc(P, cap); }
        memset(P, 0, S2 + 1); P[0] = 1;
        long cur = 0;
        for (int i = 0; i < nt; i++) {
            long w = t[i]; cur += w;
            for (long m = cur; m >= w; m--) if (P[m - w]) P[m] = 1;
        }
        long g2 = 0;
        for (long m = S2 / 2; m >= 1; m--) if (!P[m]) { g2 = m; break; }
        int ok = (g2 == g) && (S2 == S) && (P[g] == 0 || g == 0);
        for (long m = g + 1; ok && m <= S2 - g - 1; m++) if (!P[m]) ok = 0;
        long W2 = S2 - 2 * g - 2;
        ok = ok && (W2 == W) && (K + 1 <= M) && (M + 1 <= 2 * K)
                && (2 * K + 1 <= W2 + 1) && (2 * M + 1 - 2 * K <= W2 + 1) && (g < 2 * K);
        if (!ok) { nbad++; printf("FAIL %s", line); }
        nver++;
    }
    printf("verified=%ld failures=%ld skipped(deeper than %d)=%ld\n", nver, nbad, DmaxB, nskip);
    return nbad != 0;
}
