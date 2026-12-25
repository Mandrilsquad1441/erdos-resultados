// Erdos #1143, method C: second, separately written residue search (no bitmasks, one window at a time).
// cov[n] = number of chosen classes r_i + p_i Z containing n (0 <= n < L); c = #{n : cov[n] > 0}.
// Children are tried in order of increasing number of newly covered integers; a branch is cut when
// c >= best (c never decreases along a branch).  best starts at L + 1, so the result is the exact minimum.
// usage: dfsC u   -> prints the 8 minima for the first u primes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const int PR[30] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113};
static int u, L, best, c;
static unsigned char cov[1200];
static int cur[30], sol[30];
static unsigned long long nodes;
static void go(int d) {
    if (d == u) { if (c < best) { best = c; memcpy(sol, cur, sizeof sol); } return; }
    int p = PR[d], gain[113], ord[113];
    for (int r = 0; r < p; r++) { int g = 0; for (int n = r; n < L; n += p) g += (cov[n] == 0); gain[r] = g; ord[r] = r; }
    for (int a = 1; a < p; a++) { int x = ord[a], b = a - 1; while (b >= 0 && gain[ord[b]] > gain[x]) { ord[b+1] = ord[b]; b--; } ord[b+1] = x; }
    for (int a = 0; a < p; a++) {
        int r = ord[a];
        if (c + gain[r] >= best) break;          // later children have gain >= this one
        nodes++;
        for (int n = r; n < L; n += p) cov[n]++;
        c += gain[r]; cur[d] = r;
        go(d + 1);
        c -= gain[r];
        for (int n = r; n < L; n += p) cov[n]--;
    }
}
int main(int argc, char **argv) {
    u = atoi(argv[1]);
    int P = PR[u-1];
    int LL[8] = {2*P+1, (5*P)/2, 3*P, 4*P, 5*P, 6*P, 8*P, 10*P};
    printf("u=%d P=%d:", u, P);
    for (int j = 0; j < 8; j++) {
        L = LL[j]; best = L + 1; c = 0; memset(cov, 0, sizeof cov);
        go(0);
        // recount the witness from scratch
        int cnt = 0;
        for (int n = 0; n < L; n++) { int hit = 0; for (int i = 0; i < u; i++) if (n % PR[i] == sol[i]) hit = 1; cnt += hit; }
        if (cnt != best) { printf(" MISMATCH"); return 1; }
        printf(" %d", best); fflush(stdout);
    }
    printf("  nodes=%llu\n", nodes);
    return 0;
}
