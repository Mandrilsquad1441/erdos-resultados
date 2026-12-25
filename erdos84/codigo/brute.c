/* brute.c -- literal brute force: all 2^(n(n-1)/2) labelled graphs on n vertices,
   cycle-length set by DFS from minimum vertex, count distinct sets.  usage: brute n */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static uint32_t adj[16]; static uint32_t found;
static void go(int s, int v, uint32_t vis, int d) {
    if (d >= 3 && ((adj[v] >> s) & 1)) found |= 1u << d;
    uint32_t c = adj[v] & ~vis & ~((2u << s) - 1);
    while (c) { int w = __builtin_ctz(c); c &= c - 1; go(s, w, vis | (1u << w), d + 1); }
}
int main(int argc, char **argv) {
    int n = atoi(argv[1]); int E = n * (n - 1) / 2; int eu[64], ev[64], k = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { eu[k] = i; ev[k] = j; k++; }
    static uint8_t seen[1 << 17]; long cnt = 0;
    for (uint64_t g = 0; g < (1ull << E); g++) {
        for (int i = 0; i < n; i++) adj[i] = 0;
        for (int e = 0; e < E; e++) if ((g >> e) & 1) { adj[eu[e]] |= 1u << ev[e]; adj[ev[e]] |= 1u << eu[e]; }
        found = 0; for (int s = 0; s < n; s++) go(s, s, 1u << s, 1);
        if (!seen[found]) { seen[found] = 1; cnt++; }
    }
    printf("n=%d labelled graphs=%llu distinct cycle sets f(n)=%ld\n", n, 1ull << E, cnt);
    return 0;
}
