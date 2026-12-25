/* PRUNE hook for geng (method 2): reject a graph as soon as some edge lies in 3 or more
   triangles.  Full (non-incremental) check of every edge at every order; no lower
   condition on triangles.  The property is hereditary, so pruning is safe. */
#include "gtools.h"
int b2full(graph *g, int n, int maxn) {
    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++)
            if ((g[a] & bit[b]) && POPCOUNT(g[a] & g[b]) > 2) return 1;
    return 0;
}
