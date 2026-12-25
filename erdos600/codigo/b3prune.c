/* PRUNE hook for geng: reject any graph with an edge lying in >= R triangles
   (R = BOOKR, default 3, i.e. keep graphs where every edge is in <= R-1 triangles).
   At the final order also reject graphs with an edge in no triangle.
   The property "every edge in <= R-1 triangles" is hereditary, so pruning
   intermediate graphs is safe; incremental test for the new vertex n-1 only.
   Compiled with -DNOFINAL the final-order test is omitted (class: every edge in <= R-1 triangles). */
#include "gtools.h"
#ifndef BOOKR
#define BOOKR 3
#endif
int b3prune(graph *g, int n, int maxn) {
    int v = n - 1;
    setword nv = g[v];
    setword x = nv;
    while (x) {
        int a = FIRSTBITNZ(x); x ^= bit[a];
        if (POPCOUNT(g[a] & nv) >= BOOKR) return 1;          /* edge va */
        setword y = x & g[a];                                   /* b > a, b ~ v, b ~ a */
        while (y) {
            int b = FIRSTBITNZ(y); y ^= bit[b];
            if (POPCOUNT(g[a] & g[b]) >= BOOKR) return 1;      /* edge ab gained v */
        }
    }
#ifndef NOFINAL
    if (n == maxn) {
        for (int a = 0; a < n; a++) {
            setword z = g[a];
            while (z) {
                int b = FIRSTBITNZ(z); z ^= bit[b];
                if (b > a && POPCOUNT(g[a] & g[b]) == 0) return 1;
            }
        }
    }
#endif
    return 0;
}
