/* verify_dfs.c -- independent check #1 of a witness family.
   Input lines: "mask nv u-v u-v ..." ; bit l of mask <=> simple cycle of length l.
   Checks: labels in [0, NMAX), simple graph (no loops / repeated edges), every vertex
   label < NMAX (the target order), recomputes the cycle-length set by depth-first
   enumeration of simple cycles rooted at their minimum vertex, compares with mask,
   and checks that all masks are pairwise distinct.  Prints count of distinct masks.
   usage: verify_dfs NMAX file */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int n; static uint32_t adj[32]; static uint32_t found;
static void go(int s, int v, uint32_t vis, int d) {   /* d = vertices on path */
    if (d >= 3 && ((adj[v] >> s) & 1)) found |= 1u << d;
    uint32_t c = adj[v] & ~vis & ~((2u << s) - 1);
    while (c) { int w = __builtin_ctz(c); c &= c - 1; go(s, w, vis | (1u << w), d + 1); }
}
int main(int argc, char **argv) {
    int NMAX = atoi(argv[1]); FILE *f = fopen(argv[2], "r"); if (!f) { perror("open"); return 2; }
    uint8_t *used = calloc((size_t)1 << (NMAX + 1), 1);
    static char line[1 << 16]; long lines = 0, bad = 0, dup = 0, ncont = 0; int maxv = 0;
    while (fgets(line, sizeof line, f)) {
        char *p = line, *e; if (*p == '\n' || !*p) continue;
        lines++;
        unsigned long mask = strtoul(p, &e, 10); p = e;
        long nv = strtol(p, &e, 10); p = e;
        memset(adj, 0, sizeof adj); int ok = 1;
        if (nv < 0 || nv > NMAX) ok = 0;
        while (ok) {
            while (*p == ' ') p++;
            if (*p == '\n' || !*p) break;
            long u = strtol(p, &e, 10); if (e == p || *e != '-') { ok = 0; break; } p = e + 1;
            long v = strtol(p, &e, 10); if (e == p) { ok = 0; break; } p = e;
            if (u < 0 || v < 0 || u >= NMAX || v >= NMAX || u == v) { ok = 0; break; }
            if ((adj[u] >> v) & 1) { ok = 0; break; }       /* repeated edge */
            adj[u] |= 1u << v; adj[v] |= 1u << u;
            if (u + 1 > maxv) maxv = u + 1; if (v + 1 > maxv) maxv = v + 1;
        }
        if (!ok) { bad++; fprintf(stderr, "parse/label error line %ld\n", lines); continue; }
        n = NMAX; found = 0;
        for (int s = 0; s < n; s++) go(s, s, 1u << s, 1);
        if (found != mask) { bad++; fprintf(stderr, "MISMATCH line %ld: claimed %lu got %u\n", lines, mask, found); continue; }
        if (used[mask]) { dup++; fprintf(stderr, "DUPLICATE mask %lu line %ld\n", mask, lines); continue; }
        used[mask] = 1; ncont++;
    }
    printf("verify_dfs: lines=%ld distinct_verified=%ld errors=%ld duplicates=%ld max_label+1=%d (<= %d)\n", lines, ncont, bad, dup, maxv, NMAX);
    return (bad || dup) ? 1 : 0;
}
