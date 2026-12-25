/* sq2a.c (program B) -- second, independently written decision program for
   Erdos #1109.  Question: is there A in {1..N}, |A| = T, with every a+b
   (a <= b in A, a = b allowed) squarefree?
   - squarefree test by trial division (no sieve);
   - A lies in one class mod 4 (all elements odd, a+b = 2 mod 4);
   - anchor the largest element v of A; the other T-1 elements are neighbours
     of v below v;
   - each element's residue mod 9 (resp. 25) is nonzero and A meets at most one
     class of each pair {r,-r}; the pair containing v mod 9 (resp. v mod 25) is
     fixed by v, the other 3 (resp. 11) pairs are enumerated (2^14 pieces per v);
   - in each piece: count bound, pair bounds mod 49 and mod 121 (at most one
     class of each pair {r,-r}), then a Tomita-style MCQ search (array
     candidate lists, greedy numbering bound) for a clique of size T-1.
   Optional third argument amin: only anchors v >= amin are tried.  This is
   exhaustive whenever amin <= a(T-1)+4, because the T-1 smallest elements of
   A form a (T-1)-set inside [1, max A - 4].
   Usage: sq2a N T [amin]  -> prints FOUND <set> or NONE.  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef uint64_t u64;
#define MAXN 2048
#define MW (MAXN/64)

static int is_sqfree(long x){
    for (long p = 2; p*p <= x; p++) if (x % (p*p) == 0) return 0;
    return 1;
}

static int n, nw, T;
static long val[MAXN];
static u64 adj[MAXN][MW];
static u64 c9[9][MW], c25[25][MW], c49[49][MW], c121[121][MW];
static long long nodes;
static int stackv[MAXN], found;

static inline int has(const u64 *b, int i){ return (b[i >> 6] >> (i & 63)) & 1; }

/* MCQ: R = candidate list (vertex ids), m = its length, size = current clique size,
   need = target clique size */
static void mcq(int *R, int m, int size, int need){
    nodes++;
    /* greedy numbering: each vertex (in list order) gets the smallest colour
       class containing none of its neighbours; classes kept as linked lists */
    int ord[m], num[m], head[m + 1], nxt[m], NR[m];
    int ncls = 0;
    for (int k = 0; k <= m; k++) head[k] = -1;
    for (int i = 0; i < m; i++){
        int v = R[i], k = 0;
        for (;;){
            int clash = 0;
            for (int q = head[k]; q != -1; q = nxt[q]) if (has(adj[v], R[q])){ clash = 1; break; }
            if (!clash) break;
            k++;
        }
        nxt[i] = head[k]; head[k] = i;
        if (k + 1 > ncls) ncls = k + 1;
    }
    /* vertices sorted by colour, ascending */
    int t = 0;
    for (int k = 0; k < ncls; k++)
        for (int q = head[k]; q != -1; q = nxt[q]){ ord[t] = R[q]; num[t] = k + 1; t++; }
    for (int i = m - 1; i >= 0 && !found; i--){
        if (size + num[i] < need) break;
        int v = ord[i];
        stackv[size] = v;
        if (size + 1 == need){ found = 1; break; }
        int nm = 0;
        for (int j = 0; j < i; j++) if (has(adj[v], ord[j])) NR[nm++] = ord[j];
        if (size + 1 + nm >= need) mcq(NR, nm, size + 1, need);
    }
}

int main(int argc, char **argv){
    if (argc < 3){ fprintf(stderr, "usage: sq2a N T [amin]\n"); return 1; }
    long N = atol(argv[1]); T = atoi(argv[2]);
    long amin = argc > 3 ? atol(argv[3]) : 0;  /* optional: only anchors (largest elements) >= amin */
    long long pieces = 0, searched = 0, pruned7 = 0, pruned11 = 0;
    nodes = 0;
    static const int P9[4][2] = {{1,8},{2,7},{3,6},{4,5}};
    for (int c = 1; c <= 3; c += 2){
        n = 0;
        for (long a = c; a <= N; a += 4) if (is_sqfree(2*a)){ if (n >= MAXN){ fprintf(stderr,"MAXN\n"); return 1; } val[n++] = a; }
        nw = (n + 63) / 64;
        memset(adj, 0, sizeof adj); memset(c9, 0, sizeof c9); memset(c25, 0, sizeof c25); memset(c49, 0, sizeof c49); memset(c121, 0, sizeof c121);
        for (int i = 0; i < n; i++){
            c9[val[i] % 9][i >> 6] |= 1ULL << (i & 63);
            c25[val[i] % 25][i >> 6] |= 1ULL << (i & 63);
            c49[val[i] % 49][i >> 6] |= 1ULL << (i & 63);
            c121[val[i] % 121][i >> 6] |= 1ULL << (i & 63);
            for (int j = 0; j < n; j++) if (j != i && is_sqfree(val[i] + val[j])) adj[i][j >> 6] |= 1ULL << (j & 63);
        }
        for (int t = 0; t < n; t++){
            long v = val[t];
            if (v < amin) continue;
            u64 B[MW]; int cnt = 0;
            for (int w = 0; w < nw; w++) B[w] = 0;
            for (int j = 0; j < t; j++) if (has(adj[t], j)) B[j >> 6] |= 1ULL << (j & 63);
            for (int w = 0; w < nw; w++) cnt += __builtin_popcountll(B[w]);
            if (cnt < T - 1) continue;
            int r9 = (int)(v % 9), r25 = (int)(v % 25);
            /* free pairs */
            int free9[4], nf9 = 0, free25[12], nf25 = 0;
            for (int q = 0; q < 4; q++) if (P9[q][0] != r9 && P9[q][1] != r9) free9[nf9++] = q;
            for (int r = 1; r <= 12; r++) if (r != r25 && 25 - r != r25) free25[nf25++] = r;
            for (int m9 = 0; m9 < (1 << nf9); m9++){
                u64 A9[MW];
                for (int w = 0; w < nw; w++) A9[w] = c9[r9][w];
                for (int q = 0; q < nf9; q++){ int r = P9[free9[q]][(m9 >> q) & 1]; for (int w = 0; w < nw; w++) A9[w] |= c9[r][w]; }
                for (int m25 = 0; m25 < (1 << nf25); m25++){
                    pieces++;
                    u64 S[MW]; int sc = 0;
                    u64 A25[MW];
                    for (int w = 0; w < nw; w++) A25[w] = c25[r25][w];
                    for (int q = 0; q < nf25; q++){ int r = free25[q]; int rr = ((m25 >> q) & 1) ? 25 - r : r; for (int w = 0; w < nw; w++) A25[w] |= c25[rr][w]; }
                    for (int w = 0; w < nw; w++){ S[w] = B[w] & A9[w] & A25[w]; sc += __builtin_popcountll(S[w]); }
                    if (sc < T - 1) continue;
                    /* pair bounds mod 49 and mod 121: a clique meets at most one class of each pair {r,-r} */
                    { int b7 = 0, b11 = 0;
                      for (int r = 1; r <= 24; r++){ int x = 0, y = 0; for (int w = 0; w < nw; w++){ x += __builtin_popcountll(S[w] & c49[r][w]); y += __builtin_popcountll(S[w] & c49[49-r][w]); } b7 += x > y ? x : y; }
                      for (int w = 0; w < nw; w++) b7 += __builtin_popcountll(S[w] & c49[0][w]);
                      if (b7 < T - 1){ pruned7++; continue; }
                      for (int r = 1; r <= 60; r++){ int x = 0, y = 0; for (int w = 0; w < nw; w++){ x += __builtin_popcountll(S[w] & c121[r][w]); y += __builtin_popcountll(S[w] & c121[121-r][w]); } b11 += x > y ? x : y; }
                      for (int w = 0; w < nw; w++) b11 += __builtin_popcountll(S[w] & c121[0][w]);
                      if (b11 < T - 1){ pruned11++; continue; }
                    }
                    /* candidate list sorted by degree inside S, descending */
                    int *R = malloc(sizeof(int) * sc), *dg = malloc(sizeof(int) * sc), m = 0;
                    for (int j = 0; j < t; j++) if (has(S, j)) R[m++] = j;
                    for (int x = 0; x < m; x++){ int d = 0; for (int w = 0; w < nw; w++) d += __builtin_popcountll(adj[R[x]][w] & S[w]); dg[x] = d; }
                    for (int x = 1; x < m; x++){ int a = R[x], da = dg[x], y = x - 1; while (y >= 0 && dg[y] < da){ R[y+1] = R[y]; dg[y+1] = dg[y]; y--; } R[y+1] = a; dg[y+1] = da; }
                    searched++;
                    found = 0;
                    if (T - 1 == 0) found = 1; else mcq(R, m, 0, T - 1);
                    free(R); free(dg);
                    if (found){
                        long out[MAXN]; int k = 0;
                        for (int i = 0; i < T - 1; i++) out[k++] = val[stackv[i]];
                        out[k++] = v;
                        for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) if (out[j] < out[i]){ long z = out[i]; out[i] = out[j]; out[j] = z; }
                        /* self-check of the witness by trial division */
                        int bad = 0;
                        for (int i = 0; i < k; i++) for (int j = i; j < k; j++) if (!is_sqfree(out[i] + out[j])) bad++;
                        printf("FOUND class=%d anchor=%ld bad=%d :", c, v, bad);
                        for (int i = 0; i < k; i++) printf(" %ld", out[i]);
                        printf("\npieces=%lld searched=%lld nodes=%lld\n", pieces, searched, nodes);
                        return 0;
                    }
                }
            }
        }
        fprintf(stderr, "class %d done: pieces=%lld searched=%lld nodes=%lld\n", c, pieces, searched, nodes);
    }
    printf("NONE N=%ld T=%d amin=%ld pieces=%lld pruned7=%lld pruned11=%lld searched=%lld nodes=%lld\n", N, T, amin, pieces, pruned7, pruned11, searched, nodes);
    return 0;
}
