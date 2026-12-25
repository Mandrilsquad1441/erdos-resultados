/* brute600.c -- literal brute force over all 2^(n(n-1)/2) labelled graphs on n vertices:
   F_r(n) = max edges such that every edge lies in between 1 and r-1 triangles. usage: brute600 n */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc, char **argv) {
    int n = atoi(argv[1]); int E = n*(n-1)/2, eu[64], ev[64], k = 0;
    for (int i = 0; i < n; i++) for (int j = i+1; j < n; j++) { eu[k] = i; ev[k] = j; k++; }
    int best[16]; for (int r = 0; r < 16; r++) best[r] = 0;
    for (uint64_t g = 0; g < (1ull << E); g++) {
        uint32_t adj[16] = {0}; int ne = 0;
        for (int e = 0; e < E; e++) if ((g >> e) & 1) { adj[eu[e]] |= 1u << ev[e]; adj[ev[e]] |= 1u << eu[e]; ne++; }
        int mn = 99, mx = 0;
        for (int e = 0; e < E; e++) if ((g >> e) & 1) { int t = __builtin_popcount(adj[eu[e]] & adj[ev[e]]); if (t < mn) mn = t; if (t > mx) mx = t; }
        if (ne == 0) { for (int r = 2; r < 16; r++) if (best[r] < 0) best[r] = 0; continue; }
        if (mn < 1) continue;
        for (int r = mx + 1; r < 16; r++) if (ne > best[r]) best[r] = ne;
    }
    printf("n=%d:", n); for (int r = 2; r <= 9; r++) printf(" F_%d=%d", r, best[r]); printf("\n");
    return 0;
}
