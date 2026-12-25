/* verify_dp.c -- independent check #2: cycle-length set by subset dynamic programming.
   For each root s (smallest vertex of the cycle) and each set T of vertices > s,
   R[T] = set of w in T such that some path s -> ... -> w uses exactly {s} U T.
   A cycle of length |T|+1 exists iff |T| >= 2 and R[T] meets N(s).
   Vertices are first compressed to the non-isolated ones.  usage: verify_dp NMAX file */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
int main(int argc, char **argv) {
    int NMAX = atoi(argv[1]); FILE *f = fopen(argv[2], "r"); if (!f) { perror("open"); return 2; }
    uint32_t *R = malloc(sizeof(uint32_t) << 21);
    uint8_t *used = calloc((size_t)1 << (NMAX + 1), 1);
    static char line[1 << 16]; long lines = 0, bad = 0, dup = 0, good = 0;
    while (fgets(line, sizeof line, f)) {
        char *p = line, *e; if (*p == '\n' || !*p) continue; lines++;
        unsigned long long mask = strtoull(p, &e, 10); p = e; long nv = strtol(p, &e, 10); p = e;
        uint32_t A[32]; memset(A, 0, sizeof A); int ok = (nv >= 0 && nv <= NMAX);
        while (ok) {
            while (*p == ' ') p++; if (*p == '\n' || !*p) break;
            long u = strtol(p, &e, 10); if (e == p || *e != '-') { ok = 0; break; } p = e + 1;
            long v = strtol(p, &e, 10); if (e == p) { ok = 0; break; } p = e;
            if (u < 0 || v < 0 || u >= NMAX || v >= NMAX || u == v || ((A[u] >> v) & 1)) { ok = 0; break; }
            A[u] |= 1u << v; A[v] |= 1u << u;
        }
        if (!ok) { bad++; fprintf(stderr, "parse error line %ld\n", lines); continue; }
        /* compress */
        int id[32], m = 0; for (int i = 0; i < NMAX; i++) id[i] = A[i] ? m++ : -1;
        uint32_t B[32]; memset(B, 0, sizeof B);
        for (int i = 0; i < NMAX; i++) if (A[i]) for (int j = 0; j < NMAX; j++) if ((A[i] >> j) & 1) B[id[i]] |= 1u << id[j];
        unsigned long long got = 0;
        for (int s = 0; s + 2 < m; s++) {
            int k = m - 1 - s;                 /* vertices s+1..m-1 -> bits 0..k-1 */
            uint32_t nb[32]; for (int i = 0; i < k; i++) nb[i] = B[s + 1 + i] >> (s + 1);
            uint32_t ns = B[s] >> (s + 1);
            uint32_t full = 1u << k;
            R[0] = 0;
            for (uint32_t T = 1; T < full; T++) {
                uint32_t r = 0, t = T;
                if ((T & (T - 1)) == 0) { r = T & ns; }
                else while (t) { int w = __builtin_ctz(t); t &= t - 1; if (R[T ^ (1u << w)] & nb[w]) r |= 1u << w; }
                R[T] = r;
                int c = __builtin_popcount(T);
                if (c >= 2 && (r & ns)) got |= 1ull << (c + 1);
            }
        }
        if (got != mask) { bad++; fprintf(stderr, "MISMATCH line %ld claimed %llu got %llu\n", lines, mask, got); continue; }
        if (used[mask]) { dup++; continue; }
        used[mask] = 1; good++;
    }
    printf("verify_dp: lines=%ld distinct_verified=%ld errors=%ld duplicates=%ld\n", lines, good, bad, dup);
    return (bad || dup) ? 1 : 0;
}
