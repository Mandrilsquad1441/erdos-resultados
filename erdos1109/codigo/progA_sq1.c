/* sq1.c -- decide whether {1..N} contains a set A with |A| >= T such that
   every a+b (a,b in A, a=b allowed) is squarefree.
   Method: A lies in one class c mod 4 (a odd, a = b mod 4).  For p = 3, 5 a
   set A meets at most one class of each pair {r, -r} mod p^2 (r != 0), so A is
   contained in one of 2^4 * 2^12 "profiles" (one side of every pair mod 9 and
   mod 25).  In each profile: bit-parallel branch and bound for a clique of
   size >= T in the graph "a+b squarefree" (greedy colouring bound).
   Usage: sq1 N T [c]   (c = 1 or 3; default both).  Prints FOUND + witness
   or NONE, with node counts.  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXV 1024
#define W 16           /* words per bitset in subproblem (<= 1024 vertices) */
typedef uint64_t u64;

static int N, T;
static unsigned char *sqf;      /* sqf[x]=1 iff x squarefree, x <= 2N */
static int gv[MAXV], gn;        /* global vertex list for class c */
static u64 gadj[MAXV][MAXV/64]; /* global adjacency (a+b squarefree) */

/* subproblem */
static int sn, sw;              /* #vertices, #words */
static int sidx[MAXV];          /* subproblem vertex -> global index */
static u64 sadj[MAXV][W];
static long long nodes;
static int cur[MAXV], best[MAXV], found;

static inline int popc(u64 x){ return __builtin_popcountll(x); }

/* greedy colouring of P (bitset); outputs vertices in order and colour bounds */
static int colour(const u64 *P, int *order, int *col){
    u64 U[W], Q[W];
    int k = 0, c = 0, cnt = 0;
    for (int i = 0; i < sw; i++) U[i] = P[i];
    for (int i = 0; i < sw; i++) cnt += popc(U[i]);
    while (cnt > 0){
        c++;
        for (int i = 0; i < sw; i++) Q[i] = U[i];
        for (int i = 0; i < sw; i++){
            while (Q[i]){
                int b = __builtin_ctzll(Q[i]);
                int v = i*64 + b;
                /* remove v from U and its neighbours from Q */
                U[i] &= ~(1ULL << b);
                Q[i] &= ~(1ULL << b);
                for (int j = 0; j < sw; j++) Q[j] &= ~sadj[v][j];
                order[k] = v; col[k] = c; k++; cnt--;
            }
        }
    }
    return k;
}

static void expand(u64 *P, int size){
    nodes++;
    int order[MAXV], col[MAXV];
    int k = colour(P, order, col);
    for (int i = k - 1; i >= 0; i--){
        if (size + col[i] < T) return;
        int v = order[i];
        u64 NP[W]; int any = 0;
        for (int j = 0; j < sw; j++){ NP[j] = P[j] & sadj[v][j]; any |= (NP[j] != 0); }
        cur[size] = v;
        if (size + 1 >= T){ found = 1; memcpy(best, cur, sizeof(int)*(size+1)); return; }
        if (any){ expand(NP, size + 1); if (found) return; }
        P[v >> 6] &= ~(1ULL << (v & 63));
    }
}

int main(int argc, char **argv){
    if (argc < 3){ fprintf(stderr, "usage: sq1 N T [c]\n"); return 1; }
    N = atoi(argv[1]); T = atoi(argv[2]);
    int conly = argc > 3 ? atoi(argv[3]) : 0;
    sqf = malloc(2*N + 2);
    memset(sqf, 1, 2*N + 2);
    for (long p = 2; p*p <= 2L*N; p++)
        for (long m = p*p; m <= 2L*N; m += p*p) sqf[m] = 0;
    long long totnodes = 0; long long profiles = 0, runs = 0;
    int r9[4][2] = {{1,8},{2,7},{3,6},{4,5}};
    for (int c = 1; c <= 3; c += 2){
        if (conly && c != conly) continue;
        gn = 0;
        for (int a = c; a <= N; a += 4) if (sqf[2*a]) { if (gn >= MAXV){fprintf(stderr,"MAXV\n");return 1;} gv[gn++] = a; }
        memset(gadj, 0, sizeof gadj);
        for (int i = 0; i < gn; i++) for (int j = 0; j < gn; j++)
            if (i != j && sqf[gv[i] + gv[j]]) gadj[i][j >> 6] |= 1ULL << (j & 63);
        for (int m9 = 0; m9 < 16; m9++){
            unsigned char ok9[9] = {0};
            for (int t = 0; t < 4; t++) ok9[r9[t][(m9 >> t) & 1]] = 1;
            for (int m25 = 0; m25 < 4096; m25++){
                unsigned char ok25[25] = {0};
                for (int t = 0; t < 12; t++){ int r = t + 1; ok25[((m25 >> t) & 1) ? 25 - r : r] = 1; }
                profiles++;
                sn = 0;
                for (int i = 0; i < gn; i++){ int a = gv[i]; if (ok9[a % 9] && ok25[a % 25]) sidx[sn++] = i; }
                if (sn < T) continue;
                /* order: by degree within subproblem, descending (colouring uses index order) */
                static int deg[MAXV], perm[MAXV];
                for (int x = 0; x < sn; x++){
                    int d = 0;
                    for (int y = 0; y < sn; y++) if (gadj[sidx[x]][sidx[y] >> 6] >> (sidx[y] & 63) & 1) d++;
                    deg[x] = d; perm[x] = x;
                }
                /* insertion sort by degree desc */
                for (int x = 1; x < sn; x++){ int t = perm[x], y = x - 1; while (y >= 0 && deg[perm[y]] < deg[t]){ perm[y+1] = perm[y]; y--; } perm[y+1] = t; }
                static int sidx2[MAXV];
                for (int x = 0; x < sn; x++) sidx2[x] = sidx[perm[x]];
                memcpy(sidx, sidx2, sizeof(int)*sn);
                sw = (sn + 63) / 64;
                for (int x = 0; x < sn; x++){
                    for (int j = 0; j < sw; j++) sadj[x][j] = 0;
                    for (int y = 0; y < sn; y++)
                        if (gadj[sidx[x]][sidx[y] >> 6] >> (sidx[y] & 63) & 1) sadj[x][y >> 6] |= 1ULL << (y & 63);
                }
                u64 P[W]; for (int j = 0; j < sw; j++) P[j] = 0;
                for (int x = 0; x < sn; x++) P[x >> 6] |= 1ULL << (x & 63);
                nodes = 0; found = 0; runs++;
                expand(P, 0);
                totnodes += nodes;
                if (found){
                    printf("FOUND c=%d m9=%d m25=%d :", c, m9, m25);
                    int out[MAXV]; for (int i = 0; i < T; i++) out[i] = gv[sidx[best[i]]];
                    for (int i = 0; i < T; i++) for (int j = i+1; j < T; j++) if (out[j] < out[i]){int t=out[i];out[i]=out[j];out[j]=t;}
                    for (int i = 0; i < T; i++) printf(" %d", out[i]);
                    printf("\nnodes=%lld profiles=%lld runs=%lld\n", totnodes, profiles, runs);
                    return 0;
                }
            }
        }
        fprintf(stderr, "class %d done, nodes so far %lld\n", c, totnodes);
    }
    printf("NONE N=%d T=%d nodes=%lld profiles=%lld runs=%lld\n", N, T, totnodes, profiles, runs);
    return 0;
}
