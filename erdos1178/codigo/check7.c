/* check7.c -- literal checker for f_3(n,7,4) witnesses.
   Input (stdin): first integer n, then triples a b c (0-based points < n).
   Checks: points in range, triples are 3 distinct points, triples pairwise distinct,
   and, literally over ALL C(n,7) 7-subsets S of {0..n-1}, that S contains at most 3 triples.
   (For n < 7 it checks the whole point set.)  Prints a summary; exit code 0 iff free.
   Build: cc -O3 -o check7 check7.c */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static int n, m;
static uint64_t T[4096];
static long long nsets = 0, bad = 0;
static int maxin = 0;

static void rec(int start, int left, uint64_t S) {
    if (left == 0) {
        int c = 0;
        for (int i = 0; i < m; i++) if ((T[i] & ~S) == 0) c++;
        nsets++;
        if (c > maxin) maxin = c;
        if (c >= 4) bad++;
        return;
    }
    for (int v = start; v <= n - left; v++) rec(v + 1, left - 1, S | (1ULL << v));
}

int main(void) {
    if (scanf("%d", &n) != 1 || n < 3 || n > 63) { fprintf(stderr, "bad n\n"); return 2; }
    int a, b, c;
    m = 0;
    while (scanf("%d %d %d", &a, &b, &c) == 3) {
        if (a < 0 || b < 0 || c < 0 || a >= n || b >= n || c >= n || a == b || b == c || a == c) {
            fprintf(stderr, "invalid triple %d %d %d\n", a, b, c); return 2;
        }
        T[m++] = (1ULL << a) | (1ULL << b) | (1ULL << c);
    }
    for (int i = 0; i < m; i++) for (int j = 0; j < i; j++)
        if (T[i] == T[j]) { fprintf(stderr, "repeated triple\n"); return 2; }
    int k = n < 7 ? n : 7;
    rec(0, k, 0);
    /* linearity info (not required by the definition) */
    int maxcod = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < i; j++) {
        int s = __builtin_popcountll(T[i] & T[j]); if (s > maxcod) maxcod = s; }
    int deg[64] = {0};
    for (int i = 0; i < m; i++) for (int v = 0; v < n; v++) if (T[i] >> v & 1) deg[v]++;
    printf("n=%d triples=%d sevensets=%lld max_triples_in_a_7set=%d bad_7sets=%lld max_pair_intersection=%d degrees:",
           n, m, nsets, maxin, bad, maxcod);
    for (int v = 0; v < n; v++) printf(" %d", deg[v]);
    printf("\n%s\n", bad == 0 ? "FREE" : "NOT FREE");
    return bad == 0 ? 0 : 1;
}
