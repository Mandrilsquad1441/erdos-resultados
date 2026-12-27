/* rv_orbit.c -- Reviewer (Claude Opus 5.5), TEAM-712. Independent search for a 27-graph with an automorphism
 * sigma of odd prime order p with a orbits of size p and b fixed points other than v0 (a*p + b = 26).
 * WLOG deg(v0) = 12 (complementation preserves automorphisms and swaps 12 <-> 14).
 *
 * Vertices: orbit i, position t (0<=t<p) -> i*p + t ; fixed vertex k (k = 0 is v0) -> a*p + k.
 * sigma: (i,t) -> (i,t+1), fixed points fixed. A sigma-invariant graph is a union of pair-orbits ("items"):
 *   FO(k,i): fixed k joined to all of orbit i            (p pairs)
 *   FF(k,l): fixed pair                                   (1 pair)
 *   W(i,d):  inside orbit i, difference d in 1..(p-1)/2   (p pairs)
 *   B(i,j,d): orbits i<j, (i,t)~(j,t+d), d in Z_p         (p pairs)
 * Items are decided in the order FO, FF, W, B. Pruning:
 *   - degree: every vertex ends with degree 13 (v0: 12); partial degree <= target and
 *     partial + (max still addable) >= target;
 *   - induced C5: after deciding an item we check every 5-set containing one representative pair of the
 *     item whose 10 pairs are all decided (sigma maps C5s to C5s and the decided set is sigma-invariant);
 *   - symmetry: the rows FO(k,.) of the non-deviant fixed vertices (as bitmasks over orbits) are
 *     non-increasing in k (fixed non-deviant vertices are interchangeable before FF is decided).
 * Usage: rv_orbit p a [nodelimit] [N] [replayfile]   (b = N-1 - a*p; default N = 27). For N with D=(N-1)/2 even there is no
 * deviant (vertex 0 is then an ordinary fixed vertex). Prints solutions found and node count.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 27
static int p, a, b, nf, NV, NTOT = 27, DD = 13;
static unsigned adj[MAXV], dec[MAXV];   /* adjacency and "decided" bitmasks */
static int deg[MAXV], target[MAXV], maxadd[MAXV];
typedef struct { int type, x, y, d; } Item;
static Item items[2000];
static int nitems;
static unsigned long long nodes, sols, nodelimit;
static int fomask[MAXV];
static int forced = 0; static unsigned tadj[MAXV];   /* replay mode: follow a given sigma-invariant graph */

static int vid_orbit(int i, int t) { return i * p + ((t % p) + p) % p; }
static int vid_fixed(int k) { return a * p + k; }

/* list of pairs of an item */
static int item_pairs(const Item *it, int *u, int *v) {
    int n = 0, t;
    switch (it->type) {
    case 0: for (t = 0; t < p; t++) { u[n] = vid_fixed(it->x); v[n] = vid_orbit(it->y, t); n++; } break;
    case 1: u[0] = vid_fixed(it->x); v[0] = vid_fixed(it->y); n = 1; break;
    case 2: for (t = 0; t < (2 * it->d == p ? p / 2 : p); t++) { u[n] = vid_orbit(it->x, t); v[n] = vid_orbit(it->x, t + it->d); n++; } break;
    case 3: for (t = 0; t < p; t++) { u[n] = vid_orbit(it->x, t); v[n] = vid_orbit(it->y, t + it->d); n++; } break;
    }
    return n;
}

static int c5_with_pair(int u, int v) {
    /* any 5-set {u,v,x,y,z} fully decided and inducing C5 ? */
    unsigned full = dec[u] & dec[v];
    int x, y, z;
    for (x = 0; x < NV; x++) {
        if (!(full >> x & 1) || x == u || x == v) continue;
        for (y = x + 1; y < NV; y++) {
            if (!(full >> y & 1) || y == u || y == v || !(dec[x] >> y & 1)) continue;
            for (z = y + 1; z < NV; z++) {
                unsigned m;
                if (!(full >> z & 1) || z == u || z == v || !(dec[x] >> z & 1) || !(dec[y] >> z & 1)) continue;
                m = (1u << u) | (1u << v) | (1u << x) | (1u << y) | (1u << z);
                if (__builtin_popcount(adj[u] & m) == 2 && __builtin_popcount(adj[v] & m) == 2 &&
                    __builtin_popcount(adj[x] & m) == 2 && __builtin_popcount(adj[y] & m) == 2 &&
                    __builtin_popcount(adj[z] & m) == 2) return 1;
            }
        }
    }
    return 0;
}

static void dfs(int idx) {
    int U[32], V[32], n, k, choice;
    nodes++;
    if (nodelimit && nodes > nodelimit) return;
    if (idx == nitems) {
        for (k = 0; k < NV; k++) if (deg[k] != target[k]) return;
        sols++;
        printf("SOLUTION found:\n");
        for (k = 0; k < NV; k++) { int j; for (j = 0; j < NV; j++) printf("%d", adj[k] >> j & 1); printf("\n"); }
        fflush(stdout);
        return;
    }
    n = item_pairs(&items[idx], U, V);
    /* this item's pairs are no longer "addable" */
    for (k = 0; k < n; k++) { maxadd[U[k]]--; maxadd[V[k]]--; dec[U[k]] |= 1u << V[k]; dec[V[k]] |= 1u << U[k]; }
    for (choice = 1; choice >= 0; choice--) {
        int ok = 1;
        if (forced && choice != (int)(tadj[U[0]] >> V[0] & 1)) continue;
        if (choice) {
            for (k = 0; k < n; k++) { adj[U[k]] |= 1u << V[k]; adj[V[k]] |= 1u << U[k]; deg[U[k]]++; deg[V[k]]++; }
        }
        for (k = 0; k < n && ok; k++) {
            int w;
            for (w = 0; w < 2; w++) {
                int z = w ? V[k] : U[k];
                if (deg[z] > target[z] || deg[z] + maxadd[z] < target[z]) { ok = 0; break; }
            }
        }
        if (ok && items[idx].type == 0) {
            /* symmetry: when the last FO item of fixed vertex k>=2 is decided, mask(k) <= mask(k-1) */
            const Item *it = &items[idx];
            if (it->y == a - 1) {
                int kk = it->x, i, mk = 0;
                for (i = 0; i < a; i++) if (adj[vid_fixed(kk)] >> vid_orbit(i, 0) & 1) mk |= 1 << i;
                fomask[kk] = mk;
                if (kk >= 2 && fomask[kk] > fomask[kk - 1]) ok = 0;
            }
        }
        if (ok && c5_with_pair(U[0], V[0])) ok = 0;
        if (ok) dfs(idx + 1);
        if (choice) {
            for (k = 0; k < n; k++) { adj[U[k]] &= ~(1u << V[k]); adj[V[k]] &= ~(1u << U[k]); deg[U[k]]--; deg[V[k]]--; }
        }
    }
    for (k = 0; k < n; k++) { maxadd[U[k]]++; maxadd[V[k]]++; dec[U[k]] &= ~(1u << V[k]); dec[V[k]] &= ~(1u << U[k]); }
}

int main(int argc, char **argv) {
    int i, j, k, d, v;
    p = atoi(argv[1]); a = atoi(argv[2]); nodelimit = argc > 3 ? strtoull(argv[3], 0, 10) : 0;
    if (argc > 4) NTOT = atoi(argv[4]);
    if (argc > 5) {  /* replay file: NTOT rows of 0/1, already in this program's labelling */
        FILE *f = fopen(argv[5], "r"); char line[64]; int r = 0;
        while (r < NTOT && fscanf(f, "%63s", line) == 1) { int c; tadj[r] = 0; for (c = 0; c < NTOT; c++) if (line[c] == '1') tadj[r] |= 1u << c; r++; }
        fclose(f); forced = 1;
    }
    DD = (NTOT - 1) / 2;
    nf = NTOT - a * p; b = nf - 1; NV = NTOT;
    if (nf < 0 || (DD % 2 && nf < 1)) { fprintf(stderr, "bad p,a\n"); return 1; }
    for (v = 0; v < NV; v++) { adj[v] = 0; dec[v] = 0; deg[v] = 0; target[v] = DD; maxadd[v] = NV - 1; }
    if (DD % 2) target[vid_fixed(0)] = DD - 1;  /* deviant; for D even, no deviant and nf may be 0 */
    nitems = 0;
    for (k = 0; k < nf; k++) for (i = 0; i < a; i++) items[nitems++] = (Item){0, k, i, 0};
    for (k = 0; k < nf; k++) for (j = k + 1; j < nf; j++) items[nitems++] = (Item){1, k, j, 0};
    for (i = 0; i < a; i++) for (d = 1; d <= p / 2; d++) items[nitems++] = (Item){2, i, 0, d};  /* p even (control runs only): d = p/2 has p/2 pairs */
    for (i = 0; i < a; i++) for (j = i + 1; j < a; j++) for (d = 0; d < p; d++) items[nitems++] = (Item){3, i, j, d};
    dfs(0);
    printf("p=%d a=%d b=%d items=%d nodes=%llu%s solutions=%llu\n", p, a, b, nitems, nodes,
           (nodelimit && nodes > nodelimit) ? " (NODE LIMIT HIT: INCOMPLETE)" : "", sols);
    return 0;
}
