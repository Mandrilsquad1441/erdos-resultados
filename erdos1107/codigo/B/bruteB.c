/* bruteB.c -- literal brute force, written independently of verifyB.c.
   For n in [0, N): minimal number of r-full summands (capped at r+2),
   r-fullness decided by complete trial-division factorisation, then an
   unbounded coin-change DP over the r-full numbers <= N.
   usage: bruteB r N outfile        (prints counts at powers of 10)          */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int is_rfull(uint64_t m, int r) {
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (e < r) return 0;
        }
    }
    return m == 1;   /* a leftover m > 1 is a prime to the first power */
}
int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: bruteB r N outfile\n"); return 1; }
    int r = atoi(argv[1]);
    uint64_t N = strtoull(argv[2], 0, 10);
    uint64_t *L = malloc(sizeof(uint64_t) * 100000); size_t nL = 0;
    for (uint64_t m = 1; m < N; m++) if (is_rfull(m, r)) L[nL++] = m;
    fprintf(stderr, "%zu r-full numbers < %llu\n", nL, (unsigned long long)N);
    unsigned char *best = malloc(N);
    int cap = r + 2;
    best[0] = 0;
    for (uint64_t n = 1; n < N; n++) {
        int b = cap;
        for (size_t i = 0; i < nL && L[i] <= n; i++) {
            int v = best[n - L[i]] + 1;
            if (v < b) { b = v; if (b == 1) break; }
        }
        best[n] = (unsigned char)b;
    }
    FILE *f = fopen(argv[3], "wb"); fwrite(best, 1, N, f); fclose(f);
    /* counts of n in [1, P] with best <= k, P = 10, 100, ... < N */
    for (uint64_t P = 10; P < N; P *= 10) {
        uint64_t c[16] = {0};
        for (uint64_t n = 1; n <= P; n++) for (int k = best[n]; k <= r + 1; k++) c[k]++;
        printf("N=%llu", (unsigned long long)P);
        for (int k = 1; k <= r + 1; k++) printf(" <=%d:%llu", k, (unsigned long long)c[k]);
        printf("\n");
    }
    printf("exceptions (not sums of <= %d) below %llu:", r + 1, (unsigned long long)N);
    size_t ne = 0;
    for (uint64_t n = 1; n < N; n++) if (best[n] > r + 1) { ne++; if (ne <= 50) printf(" %llu", (unsigned long long)n); }
    printf("  [total %zu]\n", ne);
    return 0;
}
