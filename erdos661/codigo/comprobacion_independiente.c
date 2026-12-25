/* m661.c -- independent check of step 2 of Erdős #661, F(5) >= 3 (own code).
 * M[i][j] in {0,1} = which of the two cross distances d(a_i,b_j) is. Necessary conditions, applied to M and to M^T:
 *  (C)  two rows i<i': each pattern (M[i][j],M[i'][j]) occurs in at most 2 columns j      [two circles meet in <= 2 points]
 *  (L1) column pairs P != Q with |Eq(P) & Eq(Q)| >= 2  ==>  P, Q disjoint and Eq(P) = Eq(Q) [a line is the bisector of one segment through each point]
 *  (L2) for a column pair P and any column k, no 3 rows of Eq(P) share the value M[.][k] [Eq(P) is collinear; circle meets line in <= 2 points]
 * where Eq({j,j'}) = rows i with M[i][j] = M[i][j']. Prints the counts and checks that the survivors are exactly the orbit of T
 * under row and column permutations, 0<->1 and transposition. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int get(unsigned m, int i, int j) { return (m >> (5 * i + j)) & 1; }
static unsigned tr(unsigned m) { unsigned t = 0; for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) if (get(m, i, j)) t |= 1u << (5 * j + i); return t; }
static int condC(unsigned m) {
    for (int i = 0; i < 5; i++) for (int k = i + 1; k < 5; k++) { int c[4] = {0, 0, 0, 0};
        for (int j = 0; j < 5; j++) if (++c[2 * get(m, i, j) + get(m, k, j)] > 2) return 0; }
    return 1;
}
static int eq(unsigned m, int j, int k) { int s = 0; for (int i = 0; i < 5; i++) if (get(m, i, j) == get(m, i, k)) s |= 1 << i; return s; }
static int condL1(unsigned m) {
    int P[10][2], np = 0, E[10];
    for (int j = 0; j < 5; j++) for (int k = j + 1; k < 5; k++) { P[np][0] = j; P[np][1] = k; E[np] = eq(m, j, k); np++; }
    for (int a = 0; a < np; a++) for (int b = a + 1; b < np; b++)
        if (__builtin_popcount(E[a] & E[b]) >= 2) {
            int share = P[a][0] == P[b][0] || P[a][0] == P[b][1] || P[a][1] == P[b][0] || P[a][1] == P[b][1];
            if (share || E[a] != E[b]) return 0;
        }
    return 1;
}
static int condL2(unsigned m) {
    for (int j = 0; j < 5; j++) for (int k = j + 1; k < 5; k++) { int e = eq(m, j, k);
        for (int c = 0; c < 5; c++) { int n0 = 0, n1 = 0; for (int i = 0; i < 5; i++) if (e >> i & 1) { if (get(m, i, c)) n1++; else n0++; }
            if (n0 >= 3 || n1 >= 3) return 0; } }
    return 1;
}
static int perms[120][5], npm = 0;
static void gen(int *p, int k, int used) { if (k == 5) { memcpy(perms[npm++], p, sizeof(int) * 5); return; } for (int v = 0; v < 5; v++) if (!(used >> v & 1)) { p[k] = v; gen(p, k + 1, used | 1 << v); } }
int main(void) {
    int p[5]; gen(p, 0, 0);
    static unsigned char orbit[1 << 25]; long orb = 0;
    unsigned T = 0; int Tm[5][5] = {{0,0,0,0,1},{0,0,1,1,0},{0,1,0,1,0},{1,0,1,0,0},{1,1,0,0,0}};
    for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) if (Tm[i][j]) T |= 1u << (5 * i + j);
    for (int t = 0; t < 2; t++) for (int f = 0; f < 2; f++) for (int a = 0; a < 120; a++) for (int b = 0; b < 120; b++) {
        unsigned base = t ? tr(T) : T, m = 0;
        for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) if (get(base, i, j) ^ f) m |= 1u << (5 * perms[a][i] + perms[b][j]);
        if (!orbit[m]) { orbit[m] = 1; orb++; }
    }
    long nC = 0, nL1 = 0, nL2 = 0, surv = 0, survOut = 0, orbFail = 0;
    for (unsigned m = 0; m < (1u << 25); m++) {
        unsigned t = tr(m);
        int c = condC(m) && condC(t);
        if (orbit[m] && !(c && condL1(m) && condL1(t) && condL2(m) && condL2(t))) orbFail++;
        if (!c) continue;
        nC++;
        if (!(condL1(m) && condL1(t))) { nL1++; continue; }
        if (!(condL2(m) && condL2(t))) { nL2++; continue; }
        surv++; if (!orbit[m]) survOut++;
    }
    printf("orbit of T: %ld matrices (orbit members failing a condition: %ld)\n", orb, orbFail);
    printf("pass (C): %ld; then fail (L1): %ld; then fail (L2): %ld; survivors: %ld; survivors outside the orbit of T: %ld\n", nC, nL1, nL2, surv, survOut);
    return 0;
}
