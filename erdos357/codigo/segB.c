/* Erdos #357 / OEIS A364132 -- engine B (reference implementation, plain tables, no bitsets).
   Written separately from engine Q, from the statement of the rules.  Golomb-ruler form:
   marks M_0=0 < M_1 < ... < M_j (prefix sums of the sequence), used[d]=1 iff d = M_b - M_a for some a<b.
   A node is a prefix of length j with all differences distinct; r = n-j terms are missing; last = s_j.

   free(v)    : last < v <= N and not used[v]
   L[v]       : longest path v = c_1 < c_2 < ... of free values with used[c_i + c_{i+1}] = 0
                (with -DLASTN: only paths that end at N are counted)
   adm(z)     : used[M_j - M_a + z] = 0 for all a = 0..j       (z = x, x+v, x+v+w ...)
   RULE LEVEL (argument "rules"):
     1 : R1  child x  <=>  free(x), adm(x), and (r=1 or exists v>x free with adm(x+v), L[v] >= r-1)
     2 : R1 and R2:  for r>=3 the v above must moreover have some w>v free with used[v+w]=0,
         adm(x+v+w), L[w] >= r-2
     3 : R1, R2 and R3 (forced runs), see below.
   Children are visited in DECREASING order (engine Q uses increasing order).
   Usage: segB n N rules first|count|list [mod k]      (tasks = depth-2 prefixes; only tasks with index%mod==k)
   Output: one line per task "task s1 s2 nodes sols verdict", then a RESULT line.
   Build: cc -O2 -o segB segB.c        (-DLASTN: last term must be N)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 48
#define MAXV 130
#define MAXS 8192
static int n, N, RULES, countmode;
static unsigned char used[MAXS];
static int M[MAXN+2], s[MAXN+2];
static unsigned long long nodes, sols;
static int found, wit[MAXN+2], stopnow;
static int collect, ntask, taskbuf[MAXV*MAXV][2];
static unsigned char seen[MAXS];

static int adm(int j, int z) {
    for (int a = 0; a <= j; a++) if (used[M[j] - M[a] + z]) return 0;
    return 1;
}
static void go(int j);
static void descend(int j, int x) {
    s[j] = x; M[j+1] = M[j] + x;
    for (int a = 0; a <= j; a++) used[M[j+1] - M[a]] = 1;
    go(j+1);
    for (int a = 0; a <= j; a++) used[M[j+1] - M[a]] = 0;
}
static void go(int j) {
    nodes++;
    if (j == n) { sols++; if (!found) { found = 1; memcpy(wit, s, sizeof(int)*n); } if (!countmode) stopnow = 1; return; }
    int r = n - j, last = j ? s[j-1] : 0;
    int L[MAXV+2]; unsigned char fr[MAXV+2], kid[MAXV+2];
    int nfree = 0;
    for (int v = last+1; v <= N; v++) { fr[v] = !used[v]; nfree += fr[v]; kid[v] = 0; }
    if (r == 1) {
        for (int x = last+1; x <= N; x++) if (fr[x] && adm(j, x)) kid[x] = 1;
#ifdef LASTN
        for (int x = last+1; x < N; x++) kid[x] = 0;
#endif
    } else {
        for (int v = N; v > last; v--) {
            L[v] = 0;
            if (!fr[v]) continue;
            int best = 0;
            for (int w = v+1; w <= N; w++) if (fr[w] && L[w] > best && !used[v+w]) best = L[w];
#ifdef LASTN
            if (best == 0 && v != N) { L[v] = 0; continue; }
#endif
            L[v] = best + 1;
        }
        int nk = 0, allr = 1;
        for (int x = last+1; x <= N; x++) {
            if (!fr[x] || !adm(j, x)) continue;
            int ok = 0;
            for (int v = x+1; v <= N && !ok; v++) {
                if (!fr[v] || L[v] < r-1 || !adm(j, x+v)) continue;
                if (RULES >= 2 && r >= 3) {
                    for (int w = v+1; w <= N; w++)
                        if (fr[w] && L[w] >= r-2 && !used[v+w] && adm(j, x+v+w)) { ok = 1; break; }
                } else ok = 1;
            }
            if (ok) { kid[x] = 1; nk++; if (L[x] != r) allr = 0; }
        }
        /* R3: if every child x has L[x] = r, then in every solution below this node the i-th new term t_i
           has L[t_i] = r-i+1 and lies in Q_i (Q_1 = children; Q_2: L = r-1 and adm(x+v) for some child x<v;
           Q_{i+1}: L = r-i and used[u+w]=0 for some u<w in Q_i).  Singleton Q_i = forced term.  Sums of runs
           of consecutive forced terms, and for a run starting at position 1 also the sums M_j-M_a+f_1+..+f_v
           (a<j), are sums of distinct segments not inside the prefix: they must be unused, pairwise distinct
           and different from the forced terms.  Otherwise there is no solution below the node. */
        if (RULES >= 3 && r >= 3 && nk > 0 && allr) {
            unsigned char Q[MAXV+2], Q2[MAXV+2]; int forced[MAXN+2];
            for (int v = last+1; v <= N; v++) Q[v] = kid[v];
            for (int i = 1; i <= r; i++) {
                int cnt = 0, val = 0;
                for (int v = last+1; v <= N; v++) if (Q[v]) { cnt++; val = v; }
                forced[i] = (cnt == 1) ? val : 0;
                if (i == r) break;
                for (int w = last+1; w <= N; w++) {
                    Q2[w] = 0;
                    if (!fr[w] || L[w] != r-i) continue;
                    for (int u = last+1; u < w; u++) if (Q[u] && (i == 1 ? adm(j, u+w) : !used[u+w])) { Q2[w] = 1; break; }
                }
                memcpy(Q + last + 1, Q2 + last + 1, N - last);
            }
            int list[MAXN*MAXN+2*MAXN], nl = 0, dead = 0, nforced = 0;
            for (int i = 1; i <= r; i++) if (forced[i]) { nforced++; seen[forced[i]] = 1; list[nl++] = forced[i]; }
            if (nforced >= 2) {
                for (int a = 1; a <= r && !dead; a++) {
                    if (!forced[a]) continue;
                    int t = forced[a];
                    for (int b = a+1; b <= r && forced[b] && !dead; b++) {
                        t += forced[b];
                        if (used[t] || seen[t]) dead = 1; else { seen[t] = 1; list[nl++] = t; }
                    }
                }
                if (forced[1] && !dead) {
                    int t0 = 0;
                    for (int b = 1; b <= r && forced[b] && !dead; b++) {
                        t0 += forced[b];
                        for (int a = 0; a < j && !dead; a++) {
                            int t = M[j] - M[a] + t0;
                            if (used[t] || seen[t]) dead = 1; else { seen[t] = 1; list[nl++] = t; }
                        }
                    }
                }
            }
            for (int i = 0; i < nl; i++) seen[list[i]] = 0;
            if (dead) return;
        }
    }
    for (int x = N; x > last; x--) {
        if (!kid[x]) continue;
        if (collect && j == 1) { taskbuf[ntask][0] = s[0]; taskbuf[ntask][1] = x; ntask++; continue; }
        descend(j, x);
        if (stopnow) return;
    }
}
int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: segB n N rules first|count [mod k]\n"); return 2; }
    n = atoi(argv[1]); N = atoi(argv[2]); RULES = atoi(argv[3]); countmode = !strcmp(argv[4], "count");
    int mod = 1, k = 0; if (argc > 6) { mod = atoi(argv[5]); k = atoi(argv[6]); }
    if (n < 3 || n > MAXN-2 || N < n || N > 126 || (long long)n*N >= MAXS) { fprintf(stderr, "parameters out of range\n"); return 2; }
    collect = 1; go(0); collect = 0;
    unsigned long long top = nodes, tot = nodes, totsols = 0; int any = 0;
    printf("segB n=%d N=%d rules=%d tasks=%d top_nodes=%llu mod=%d k=%d\n", n, N, RULES, ntask, top, mod, k);
    if (!strcmp(argv[4], "list")) { for (int t = 0; t < ntask; t++) printf("pair %d %d\n", taskbuf[t][0], taskbuf[t][1]); return 0; }
    for (int t = 0; t < ntask && !any; t++) {
        if (t % mod != k) continue;
        nodes = 0; sols = 0; found = 0; stopnow = 0;
        s[0] = taskbuf[t][0]; M[0] = 0; M[1] = s[0]; used[s[0]] = 1;
        descend(1, taskbuf[t][1]);
        used[s[0]] = 0;
        printf("task %d %d %llu %llu %s", taskbuf[t][0], taskbuf[t][1], nodes, sols, found ? "FOUND" : "none");
        if (found && !countmode) { printf(" :"); for (int i = 0; i < n; i++) printf(" %d", wit[i]); any = 1; }
        printf("\n"); fflush(stdout);
        tot += nodes; totsols += sols;
    }
    if (any) { printf("RESULT found %d %d nodes>=%llu :", n, N, tot); for (int i = 0; i < n; i++) printf(" %d", wit[i]); printf("\n"); }
    else printf("RESULT %s %d %d nodes=%llu sols=%llu%s\n", totsols ? "count" : "none", n, N, tot, totsols, mod > 1 ? " (PARTIAL: one residue class of tasks)" : "");
    return 0;
}
