/* m864.c -- independent check for Erdos #864 (written separately from the lane's programs).
 *
 * A finite set A of integers is "admissible" if at most one integer n has two or more
 * representations n = a + b with a <= b in A (a = b allowed).
 *
 * usage: m864 m L r T
 *   Enumerates all admissible sets of m integers with diameter <= L whose core
 *   R = A ∩ (sigma - A) (sigma = the repeated sum) has exactly r elements and,
 *   after translating so that min R = 0, has max R = T (so sigma = T).
 *   Prints one line "r=.. T=.. cores=.. sols=.." and every solution (shifted to min 0).
 *
 * Core: R = B ∪ (T - B) [∪ {T/2} if r is odd], with B ⊂ [0, T/2), 0 ∈ B, |B| = floor(r/2).
 *   Valid iff every sum of two elements of R (a <= b) other than T occurs once.
 * Satellites: the m - r elements of A \ R; each lies in [T-L, L], every sum involving one
 *   is different from T and from every other sum.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int M, L, R, T, Q, MID, BMAX, NSAT;
static int A[64], na;
static unsigned char used[2048];   /* sums != T already present, index s + OFF */
static unsigned char inA[1024];    /* membership, index v + VOFF */
static int OFF, VOFF;
static long long ncores, nsols;
/* optimal Golomb ruler lengths with k marks (OEIS A003022), k = 0..14 */
static const int G[] = {0, 0, 1, 3, 6, 11, 17, 25, 34, 44, 55, 72, 85, 106, 127};

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

/* check a full set by the definition, independent of all bookkeeping */
static int admissible(const int *x, int n) {
    static int cnt[4096];
    int lo = x[0], hi = x[0];
    for (int i = 1; i < n; i++) { if (x[i] < lo) lo = x[i]; if (x[i] > hi) hi = x[i]; }
    int span = 2 * (hi - lo);
    memset(cnt, 0, sizeof(int) * (span + 1));
    int rep = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            int s = x[i] + x[j] - 2 * lo;
            if (++cnt[s] == 2) rep++;
        }
    return rep <= 1;
}

static void solution(void) {
    int x[64];
    memcpy(x, A, sizeof(int) * na);
    qsort(x, na, sizeof(int), cmp);
    int lo = x[0];
    for (int i = 0; i < na; i++) x[i] -= lo;
    if (x[na - 1] > L || !admissible(x, na)) { fprintf(stderr, "BAD SOLUTION\n"); exit(2); }
    nsols++;
    printf("SOL r=%d T=%d diam=%d :", R, T, x[na - 1]);
    for (int i = 0; i < na; i++) printf(" %d", x[i]);
    printf("\n");
}

/* add satellites in increasing order; mn/mx = current min/max of A */
static void sat(int start, int left, int mn, int mx) {
    if (left == 0) { solution(); return; }
    for (int z = start; z <= L; z++) {
        if (z > mx && z - mn > L) break;
        if (z < mn && mx - z > L) continue;
        if (inA[z + VOFF]) continue;
        int s2 = 2 * z;
        if (s2 == T || used[s2 + OFF]) continue;
        int ok = 1;
        for (int i = 0; i < na; i++) {
            int s = z + A[i];
            if (s == T || used[s + OFF]) { ok = 0; break; }
        }
        if (!ok) continue;
        /* all new sums z + a are distinct from each other and from 2z, so just mark them */
        for (int i = 0; i < na; i++) used[z + A[i] + OFF] = 1;
        used[s2 + OFF] = 1;
        A[na++] = z; inA[z + VOFF] = 1;
        sat(z + 1, left - 1, z < mn ? z : mn, z > mx ? z : mx);
        na--; inA[z + VOFF] = 0;
        used[s2 + OFF] = 0;
        for (int i = 0; i < na; i++) used[z + A[i] + OFF] = 0;
    }
}

/* place the k-th element of B (k = number placed so far), all > last */
static void core(int last, int k) {
    if (k == Q) {
        ncores++;
        if (NSAT == 0) solution();
        else sat(T - L, NSAT, 0, T);
        return;
    }
    int rem = Q - k;                     /* still to place, b is the first of them */
    for (int b = last + 1; b <= BMAX - G[rem]; b++) {
        int u = b, v = T - b;
        int undo[160], nu = 0, ok = 1;
        for (int i = 0; i < na && ok; i++) {
            int s1 = u + A[i], s2 = v + A[i];
            if (s1 != T) { if (used[s1 + OFF]) ok = 0; else { used[s1 + OFF] = 1; undo[nu++] = s1; } }
            if (ok && s2 != T) { if (used[s2 + OFF]) ok = 0; else { used[s2 + OFF] = 1; undo[nu++] = s2; } }
        }
        if (ok) {
            int t[2] = {2 * u, 2 * v};
            for (int j = 0; j < 2 && ok; j++) {
                if (t[j] == T) continue;
                if (used[t[j] + OFF]) ok = 0; else { used[t[j] + OFF] = 1; undo[nu++] = t[j]; }
            }
        }
        if (ok) {
            A[na++] = u; A[na++] = v; inA[u + VOFF] = 1; inA[v + VOFF] = 1;
            core(b, k + 1);
            na -= 2; inA[u + VOFF] = 0; inA[v + VOFF] = 0;
        }
        for (int i = 0; i < nu; i++) used[undo[i] + OFF] = 0;
    }
}

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: m864 m L r T\n"); return 1; }
    M = atoi(argv[1]); L = atoi(argv[2]); R = atoi(argv[3]); T = atoi(argv[4]);
    if (L > 250 || M > 40 || R > M || R < 2) { fprintf(stderr, "out of range\n"); return 1; }
    MID = R & 1; Q = R / 2; NSAT = M - R;   /* |B| = floor(r/2) */
    if (Q > 14) { fprintf(stderr, "Q too big\n"); return 1; }
    OFF = 2 * L + 4; VOFF = L + 4;
    if (MID && (T & 1)) { printf("r=%d T=%d cores=0 sols=0\n", R, T); return 0; }
    BMAX = (T - 1) / 2;                  /* largest integer < T/2 */
    memset(used, 0, sizeof used); memset(inA, 0, sizeof inA);
    na = 0;
    A[na++] = 0; A[na++] = T; inA[0 + VOFF] = 1; inA[T + VOFF] = 1;
    used[0 + OFF] = 1; used[2 * T + OFF] = 1;
    if (MID) {
        int h = T / 2;
        A[na++] = h; inA[h + VOFF] = 1;
        used[h + OFF] = 1; used[3 * h + OFF] = 1;   /* 0+h, T+h; h+h = T */
    }
    /* 0 is the first element of B; place the remaining Q-1 */
    if (BMAX - 0 >= G[Q]) core(0, 1);
    printf("r=%d T=%d cores=%lld sols=%lld\n", R, T, ncores, nsols);
    return 0;
}
