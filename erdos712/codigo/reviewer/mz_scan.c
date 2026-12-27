/* mz_scan.c -- Reviewer (Claude Opus 5.5), TEAM-712.
 * Question from the coordinator: does the Ma-Zhao type construction (arXiv:2612.29241, in the explicit
 * class form of vltanh/network-science-open-questions, package turan1941.3-triples, docs/paper.tex,
 * Section "The pair colouring") give a Turan (n,5,3)-system with fewer than 645 triples at n = 27
 * (or beat the [BdHS] bound at odd n near 27)?
 *
 * Classes 0..10 = X1 X2 X3 Y1 P Q S Y2 Z2 Y3 Z3 (empty allowed). Red cliques: X (= X1+X2+X3), Y1, Q, S, Y2, Y3.
 * Red pairs between classes: X_i Y_i; (X - X_i) Z_i with Z1 = P+Q+S; Z1 (W2+W3), W_i = Y_i+Z_i; P(Q+S);
 * Y2Z3; Z2Y3; Y2Z2; Y3Z3. Y1Q arbitrary; all else blue.
 * H = all monochromatic triangles except triples with one vertex in each X_i.  (Their Lemma: every 5-set
 * of V contains a triple of H, for any sizes and any Y1Q colouring; we re-verify the best instances by
 * brute force with check712.py-style code in mz_verify.py.)
 * |H| = C(n,3) - (1/2) sum_v d_v (n-1-d_v) - x1 x2 x3   (Goodman count; d_v = red degree).
 * The Y1Q colouring only changes red degrees of Y1 and Q vertices; for a fixed number E of red Y1Q pairs the
 * best is an even split on both sides (f(d) = d(n-1-d) is concave; near-regular bipartite degree sequences
 * are realisable), and we scan all E.
 * Usage: mz_scan n  -> prints the minimum |H| over all class-size vectors and the argmin.
 */
#include <stdio.h>
#include <stdlib.h>

static int n;
static int R[11][11];    /* red between classes (i != j) and red inside (i == j) */
static int sz[11];
static long best = 1L << 60;
static int bestsz[11], bestE;
static long cnt;

static long f(long d) { return d * (n - 1 - d); }

static void setred(int a, int b) { R[a][b] = R[b][a] = 1; }

static void evaluate(void) {
    int c, c2;
    long base[11];
    long sumf2 = 0;   /* 2 * sum of d(n-1-d) contributions ... we keep sum_v f(d_v) */
    for (c = 0; c < 11; c++) {
        long d = 0;
        for (c2 = 0; c2 < 11; c2++) {
            if (c2 == c) { if (R[c][c] && sz[c] > 0) d += sz[c] - 1; }
            else if (R[c][c2]) d += sz[c2];
        }
        base[c] = d;
    }
    for (c = 0; c < 11; c++) if (c != 3 && c != 5) sumf2 += (long)sz[c] * f(base[c]);
    {
        int y = sz[3], q = sz[5], E;
        long bestloc = -1; int bestEloc = 0;
        for (E = 0; E <= y * q; E++) {
            long s = 0;
            if (y > 0) { int a = E / y, b = E % y; s += (long)b * f(base[3] + a + 1) + (long)(y - b) * f(base[3] + a); }
            if (q > 0) { int a = E / q, b = E % q; s += (long)b * f(base[5] + a + 1) + (long)(q - b) * f(base[5] + a); }
            if (s > bestloc) { bestloc = s; bestEloc = E; }
        }
        sumf2 += bestloc;
        {
            long C3 = (long)n * (n - 1) * (n - 2) / 6;
            /* sum_v f(d_v) is even (= 2 * #non-monochromatic triangles) */
            long H = C3 - sumf2 / 2 - (long)sz[0] * sz[1] * sz[2];
            cnt++;
            if (H < best) {
                best = H; bestE = bestEloc;
                for (c = 0; c < 11; c++) bestsz[c] = sz[c];
            }
        }
    }
}

static void rec(int idx, int left) {
    if (idx == 10) { sz[10] = left; evaluate(); return; }
    for (int v = 0; v <= left; v++) { sz[idx] = v; rec(idx + 1, left - v); }
}

int main(int argc, char **argv) {
    int i;
    const char *names[11] = {"X1","X2","X3","Y1","P","Q","S","Y2","Z2","Y3","Z3"};
    n = atoi(argv[1]);
    /* inside */
    R[0][0] = R[1][1] = R[2][2] = 1; R[3][3] = R[5][5] = R[6][6] = R[7][7] = R[9][9] = 1;
    setred(0, 1); setred(0, 2); setred(1, 2);                 /* X clique */
    setred(0, 3); setred(1, 7); setred(2, 9);                 /* X_i Y_i */
    for (i = 4; i <= 6; i++) { setred(1, i); setred(2, i); }  /* (X - X1) Z1 */
    setred(0, 8); setred(2, 8);                               /* (X - X2) Z2 */
    setred(0, 10); setred(1, 10);                             /* (X - X3) Z3 */
    for (i = 4; i <= 6; i++) { setred(i, 7); setred(i, 8); setred(i, 9); setred(i, 10); } /* Z1 (W2+W3) */
    setred(4, 5); setred(4, 6);                               /* P(Q+S) */
    setred(7, 10); setred(8, 9); setred(7, 8); setred(9, 10); /* Y2Z3, Z2Y3, Y2Z2, Y3Z3 */
    rec(0, n);
    printf("n=%d vectors=%ld min|H|=%ld at", n, cnt, best);
    for (i = 0; i < 11; i++) printf(" %s=%d", names[i], bestsz[i]);
    printf(" E(Y1Q red pairs)=%d\n", bestE);
    return 0;
}
