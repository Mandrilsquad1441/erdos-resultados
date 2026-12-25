/* ext600.c -- method 2 for Erdos #600 (r = 3, i.e. every edge in 1 or 2 triangles).
   Reads graphs H on m vertices (graph6, decoded here, not with nauty) from stdin.
   For each H and each set S of exactly d vertices, forms G = H + z with N(z) = S and
   reports G if: |E(G)| >= emin, every vertex of G has degree >= d (so z is a
   minimum-degree vertex), and every edge of G lies in at least 1 and at most 2 triangles.
   usage: ext600 d emin < graphs.g6 > found.txt     (found.txt: one edge list per line) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int m, n; static uint32_t adj[32];
static int decode(const char *s) {
    int len = strlen(s); while (len && (s[len-1]=='\n'||s[len-1]=='\r')) len--;
    if (len < 1) return 0;
    m = s[0] - 63; if (m < 1 || m > 30) { fprintf(stderr, "bad n\n"); exit(1); }
    memset(adj, 0, sizeof adj);
    int bit = 0, nb = (len - 1) * 6;
    for (int j = 1; j < m; j++) for (int i = 0; i < j; i++) {
        if (bit >= nb) { fprintf(stderr, "short line\n"); exit(1); }
        int c = s[1 + bit/6] - 63, b = (c >> (5 - bit%6)) & 1; bit++;
        if (b) { adj[i] |= 1u << j; adj[j] |= 1u << i; }
    }
    return 1;
}
static int admissible(int N) {                     /* every edge in 1..2 triangles */
    for (int a = 0; a < N; a++) { uint32_t x = adj[a] & ~((2u << a) - 1);
        while (x) { int b = __builtin_ctz(x); x &= x - 1;
            int t = __builtin_popcount(adj[a] & adj[b]); if (t < 1 || t > 2) return 0; } }
    return 1;
}
int main(int argc, char **argv) {
    int d = atoi(argv[1]), emin = atoi(argv[2]); char line[256];
    long long nin = 0, nout = 0, maxe = -1;
    while (fgets(line, sizeof line, stdin)) {
        if (!decode(line)) continue; nin++; n = m + 1; int z = m;
        int eH = 0; for (int i = 0; i < m; i++) eH += __builtin_popcount(adj[i]); eH /= 2;
        if (eH + d < emin) continue;
        /* enumerate d-subsets S of {0..m-1} via Gosper's hack */
        if (d > m) continue;
        uint32_t S = (1u << d) - 1, lim = 1u << m;
        while (S < lim) {
            int ok = 1;
            for (int i = 0; i < m && ok; i++) if (__builtin_popcount(adj[i]) + ((S >> i) & 1) < d) ok = 0;
            if (ok) {
                uint32_t sv[32]; memcpy(sv, adj, sizeof sv);
                adj[z] = S; for (int i = 0; i < m; i++) if ((S >> i) & 1) adj[i] |= 1u << z;
                if (admissible(n)) {
                    nout++; if (eH + d > maxe) maxe = eH + d;
                    printf("%d", eH + d);
                    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if ((adj[a] >> b) & 1) printf(" %d-%d", a, b);
                    printf("\n");
                }
                memcpy(adj, sv, sizeof sv);
            }
            uint32_t c = S & -S, r = S + c; S = (((r ^ S) >> 2) / c) | r;
        }
    }
    fprintf(stderr, "ext600 d=%d emin=%d: input graphs=%lld, admissible extensions=%lld, max edges=%lld\n", d, emin, nin, nout, maxe);
    return 0;
}
