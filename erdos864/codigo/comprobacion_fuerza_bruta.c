/* bf864.c -- definition-level brute force: count sets {0 < x1 < ... } ⊂ [0,L] of size m, containing 0,
   in which at most one integer has >= 2 representations a+b (a<=b). No core theory used. */
#include <stdio.h>
#include <stdlib.h>
static int M, L, x[64], n, cnt[512], nrep; static long long total;
static void dfs(int last) {
    if (n == M) { total++; return; }
    if (L - last < M - n) return;
    for (int v = last + 1; v <= L; v++) {
        int added = 0, ok = 1;
        x[n] = v;
        for (int i = 0; i <= n; i++) { int s = x[i] + v; if (++cnt[s] == 2) { nrep++; } added++; if (nrep > 1) { ok = 0; break; } }
        if (ok) { n++; dfs(v); n--; }
        for (int i = 0; i < added; i++) { int s = x[i] + v; if (cnt[s]-- == 2) nrep--; }
    }
}
int main(int c, char **v) { M = atoi(v[1]); L = atoi(v[2]); x[0] = 0; cnt[0] = 1; n = 1; dfs(0); printf("m=%d L=%d brute=%lld\n", M, L, total); return 0; }
