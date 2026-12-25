/* rel.c -- Erdos #301 exact relation finder.
 * Given a set A of positive integers <= N (N <= 84), decide whether there are
 * distinct a, b_1..b_k in A (k >= 2) with 1/a = 1/b_1 + ... + 1/b_k.
 * Exact arithmetic: everything is scaled by L = lcm(1..N) (fits in 128 bits).
 *
 * Search for a fixed a: the candidates are the b in A with b > a.  They are
 * grouped by their largest prime factor P(b) and the groups are decided from
 * the largest prime down.  Every b divisible by p has P(b) >= p, so once all
 * groups with P >= p are decided, the remainder R = 1/a - (chosen sum) must
 * have p-adic valuation >= 0 (the later, p-free terms cannot cancel a power
 * of p).  In scaled form: p^e | (L*R) where p^e || L.  We also prune by size:
 * 0 <= R <= (sum of all remaining candidates).
 *
 * usage: rel N  < file   (file: integers of A, whitespace separated)
 * prints every a for which a relation exists, with one relation each.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef __int128 i128;
static int N;
static i128 L;
static int inA[200];
static int lpf[200];
static int primes[50], np;
static int pe[200];            /* p^e || L for prime p */

/* groups for current a */
static int gp[50];             /* prime of group g, decreasing */
static int gsz[50];
static int gel[50][40];
static int ng;
static i128 rest_sum[51];      /* sum of L/b over groups g..ng-1 */
static int chosen[100], nch;
static int found;

static void dfs(int g, i128 R) {
    if (found) return;
    if (R == 0) {
        if (nch >= 2) found = 1;
        return;
    }
    if (g == ng) return;
    if (R < 0 || R > rest_sum[g]) return;
    int p = gp[g];
    int m = gsz[g];
    /* enumerate subsets of group g */
    for (uint32_t mask = 0; mask < (1u << m) && !found; mask++) {
        i128 s = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) s += L / gel[g][i];
        i128 R2 = R - s;
        if (R2 < 0) continue;
        /* p-adic condition: p^e | R2 (all later terms are p-free) */
        if (R2 % pe[p] != 0) continue;
        int save = nch;
        for (int i = 0; i < m; i++) if (mask >> i & 1) chosen[nch++] = gel[g][i];
        dfs(g + 1, R2);
        if (!found) nch = save;
    }
}

static int relation_for(int a, int *out, int *kout) {
    if (L % a != 0) { ng = 0; return 0; }   /* a = 89 or 97 (N <= 100): in no relation, lemma 3 */
    /* build groups from candidates b > a in A */
    ng = 0;
    for (int pi = np - 1; pi >= 0; pi--) {
        int p = primes[pi];
        int c = 0;
        for (int b = a + 1; b <= N; b++) if (inA[b] && lpf[b] == p && L % b == 0) gel[ng][c++] = b;
        if (c) { gp[ng] = p; gsz[ng] = c; ng++; }
    }
    /* group of b = 1 is impossible (b > a >= 1) */
    rest_sum[ng] = 0;
    for (int g = ng - 1; g >= 0; g--) {
        i128 s = 0;
        for (int i = 0; i < gsz[g]; i++) s += L / gel[g][i];
        rest_sum[g] = rest_sum[g + 1] + s;
    }
    nch = 0; found = 0;
    dfs(0, L / a);
    if (found) { memcpy(out, chosen, sizeof(int) * nch); *kout = nch; }
    return found;
}

#ifndef REL_LIB
int main(int argc, char **argv) {
    N = atoi(argv[1]);
    if (N < 2 || N > 100) { fprintf(stderr, "N out of range\n"); return 1; }
    for (int i = 2; i <= N; i++) {
        int x = i, q = 2, l = 1;
        while (x > 1) { if (x % q == 0) { l = q; x /= q; } else q++; }
        lpf[i] = l;
        int isp = 1; for (int d = 2; d * d <= i; d++) if (i % d == 0) isp = 0;
        if (isp) primes[np++] = i;
    }
    lpf[1] = 1;
    L = 1;
    for (int i = 0; i < np; i++) { int p = primes[i]; if (p > 88) continue; /* p > 88 >= N/2: inert */ i128 q = 1; while (q * p <= N) q *= p; pe[p] = (int)q; L *= q; }
    int x;
    while (scanf("%d", &x) == 1) if (x >= 1 && x <= N) inA[x] = 1;
    int total = 0;
    for (int a = 1; a <= N; a++) if (inA[a]) {
        int rel[100], k;
        if (relation_for(a, rel, &k)) {
            total++;
            printf("RELATION 1/%d =", a);
            for (int i = 0; i < k; i++) printf(" 1/%d", rel[i]);
            printf("\n");
        }
    }
    {int c=0; for(int i=1;i<=N;i++) c+=inA[i]; printf("N=%d |A|=%d relations_found_for_%d_values_of_a\n", N, c, total);}
    return 0;
}
#endif
