/* Independent check (coordinator) of the #552 witnesses ER(q) - S and of the
 * field-extension lemma in one case.  Own code; shares nothing with the lane.
 *
 * Mode base:  v552b base p k file c0..c{k-1}
 *   q = p^k, t = 2*ceil(q/4)+2.  Builds GF(q) (elements = ints, base-p digit i
 *   = coefficient of x^i, modulus x^k + c_{k-1}x^{k-1} + ... + c0), checks it is
 *   a field, builds PG(2,q), deletes S (file: one point per line), and checks on
 *   the remaining graph (x~y iff x.y=0, x!=y): vertex count q^2-t-1, min degree
 *   >= q-1, no two vertices with 2 common neighbours (no C4), edge count.  For
 *   q = 1 mod 4 also checks the "base configuration" hypotheses, with exterior
 *   defined directly (polar line meets the conic in 2 points).
 * Mode ext29: v552b ext29 file      (base over GF(29) -> F = GF(841) = GF(29)[x]/(x^2-2))
 *   Builds S_F as in Theorem 2 and checks every surviving vertex loses at most
 *   1 (absolute) or 2 (other) neighbours, and |S_F| = (3q+11)/2.            */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int p, k, q;
static unsigned short *ADD, *MUL;
static int *INV;
#define A(a,b) ADD[(a)*q+(b)]
#define M(a,b) MUL[(a)*q+(b)]

static void build_field(const int *c) {
    ADD = malloc(sizeof(unsigned short)*q*q); MUL = malloc(sizeof(unsigned short)*q*q); INV = malloc(sizeof(int)*q);
    int da[8], db[8], r[16];
    for (int a = 0; a < q; a++) for (int b = 0; b < q; b++) {
        int x = a, y = b;
        for (int i = 0; i < k; i++) { da[i] = x % p; x /= p; db[i] = y % p; y /= p; }
        int s = 0, pw = 1;
        for (int i = 0; i < k; i++) { s += ((da[i] + db[i]) % p) * pw; pw *= p; }
        A(a,b) = s;
        memset(r, 0, sizeof r);
        for (int i = 0; i < k; i++) for (int j = 0; j < k; j++) r[i+j] = (r[i+j] + da[i]*db[j]) % p;
        for (int d = 2*k-2; d >= k; d--) { int co = r[d]; if (!co) continue; r[d] = 0;
            for (int j = 0; j < k; j++) r[d-k+j] = ((r[d-k+j] - co*c[j]) % p + p) % p; }
        s = 0; pw = 1;
        for (int i = 0; i < k; i++) { s += r[i]*pw; pw *= p; }
        M(a,b) = s;
    }
    /* field check: no zero divisors, inverses, 1 is identity, associativity spot */
    for (int a = 1; a < q; a++) { INV[a] = -1;
        for (int b = 1; b < q; b++) { if (M(a,b) == 0) { printf("FAIL zero divisor %d*%d\n", a, b); exit(1); } if (M(a,b) == 1) INV[a] = b; }
        if (INV[a] < 0 || M(a,1) != a) { printf("FAIL inverse/identity %d\n", a); exit(1); } }
    for (int a = 0; a < q; a += 7) for (int b = 0; b < q; b += 5) for (int d = 0; d < q; d += 3) {
        if (M(M(a,b),d) != M(a,M(b,d)) || M(a,A(b,d)) != A(M(a,b),M(a,d))) { printf("FAIL assoc/distrib\n"); exit(1); } }
}

typedef struct { int x[3]; } pt;
static pt *P; static int NP;
static int idx_of(int a, int b, int c) {
    if (a) { int i = INV[a]; return M(b,i)*q + M(c,i); }
    if (b) { int i = INV[b]; return q*q + M(c,i); }
    if (c) return q*q + q;
    return -1;
}
static void build_points(void) {
    NP = q*q + q + 1; P = malloc(sizeof(pt)*NP);
    for (int a = 0; a < q; a++) for (int b = 0; b < q; b++) { P[a*q+b].x[0] = 1; P[a*q+b].x[1] = a; P[a*q+b].x[2] = b; }
    for (int b = 0; b < q; b++) { P[q*q+b].x[0] = 0; P[q*q+b].x[1] = 1; P[q*q+b].x[2] = b; }
    P[q*q+q].x[0] = 0; P[q*q+q].x[1] = 0; P[q*q+q].x[2] = 1;
    for (int i = 0; i < NP; i++) if (idx_of(P[i].x[0], P[i].x[1], P[i].x[2]) != i) { printf("FAIL index\n"); exit(1); }
}
static inline int dot(int i, int j) { const int *a = P[i].x, *b = P[j].x; return A(A(M(a[0],b[0]), M(a[1],b[1])), M(a[2],b[2])); }

static int *ABS, NABS;   /* absolute points */
static void find_abs(void) { ABS = malloc(sizeof(int)*NP); NABS = 0; for (int i = 0; i < NP; i++) if (dot(i,i) == 0) ABS[NABS++] = i;
    if (NABS != q+1) { printf("FAIL conic has %d points\n", NABS); exit(1); } }
static int nabs_on_polar(int i) { int c = 0; for (int j = 0; j < NABS; j++) if (dot(i, ABS[j]) == 0) c++; return c; }
static int is_ext(int i) { return dot(i,i) != 0 && nabs_on_polar(i) == 2; }

static int read_set(const char *fn, char *del, int *first2) {
    FILE *f = fopen(fn, "r"); if (!f) { printf("FAIL open %s\n", fn); exit(1); }
    int a, b, c, n = 0;
    while (fscanf(f, "%d %d %d", &a, &b, &c) == 3) {
        if (a < 0 || b < 0 || c < 0 || a >= q || b >= q || c >= q) { printf("FAIL coord\n"); exit(1); }
        int i = idx_of(a, b, c); if (i < 0) { printf("FAIL zero point\n"); exit(1); }
        if (del[i]) { printf("FAIL repeated point\n"); exit(1); }
        del[i] = 1; if (n < 2) first2[n] = i; n++;
    }
    fclose(f); return n;
}

static int base_mode(const char *fn) {
    int t = 2*((q+3)/4) + 2;
    char *del = calloc(NP, 1); int f2[2];
    int ns = read_set(fn, del, f2);
    int N = 0; int *id = malloc(sizeof(int)*NP), *vs = malloc(sizeof(int)*NP);
    for (int i = 0; i < NP; i++) { id[i] = -1; if (!del[i]) { id[i] = N; vs[N++] = i; } }
    /* adjacency of the remaining graph, brute force over all pairs */
    int cap = q + 2; int *adj = malloc(sizeof(int)*(size_t)N*cap), *deg = calloc(N, sizeof(int));
    long edges = 0;
    for (int u = 0; u < N; u++) for (int w = u+1; w < N; w++) if (dot(vs[u], vs[w]) == 0) {
        if (deg[u] >= cap || deg[w] >= cap) { printf("FAIL degree overflow\n"); exit(1); }
        adj[(size_t)u*cap + deg[u]++] = w; adj[(size_t)w*cap + deg[w]++] = u; edges++; }
    int mind = 1 << 30, maxd = 0; for (int u = 0; u < N; u++) { if (deg[u] < mind) mind = deg[u]; if (deg[u] > maxd) maxd = deg[u]; }
    /* no C4: no vertex w reached twice from v by paths of length 2 */
    int *mark = calloc(N, sizeof(int)); long c4 = 0;
    for (int v = 0; v < N; v++) for (int a = 0; a < deg[v]; a++) { int u = adj[(size_t)v*cap+a];
        for (int b = 0; b < deg[u]; b++) { int w = adj[(size_t)u*cap+b]; if (w == v) continue;
            if (mark[w] == v+1) c4++; else mark[w] = v+1; } }
    int n = q*(q-1) - t, Mv = q*q - t;
    int ok = (ns == q+t+2) && (N == Mv-1) && (mind >= q-1) && (c4 == 0) && (t % 2 == 0);
    printf("q=%d t=%d n=%d M=%d |S|=%d N=%d edges=%ld mindeg=%d maxdeg=%d c4pairs=%ld complement_maxdeg=%d -> %s\n",
           q, t, n, Mv, ns, N, edges, mind, maxd, c4, N-1-mind, ok ? "WITNESS_OK" : "WITNESS_FAIL");
    if (q % 4 == 1) {   /* base-configuration hypotheses */
        int p1 = f2[0], p2 = f2[1]; int okb = 1;
        if (dot(p1,p2) == 0) { okb = 0; printf("  p1,p2 orthogonal\n"); }
        int z = -1; for (int i = 0; i < NP; i++) if (dot(i,p1) == 0 && dot(i,p2) == 0) z = i;
        int e1 = 0, e2 = 0, off = 0, nonext = 0;
        for (int i = 0; i < NP; i++) {
            int on1 = dot(i,p1) == 0, on2 = dot(i,p2) == 0;
            if (del[i] && !on1 && !on2 && i != p1 && i != p2) off++;
            if (!del[i] && (on1 || on2)) { if (on1) e1++; if (on2) e2++; if (!is_ext(i)) nonext++; }
        }
        if (off) { okb = 0; printf("  %d deleted points off the two lines\n", off); }
        if (!is_ext(p1) || !is_ext(p2) || !is_ext(z) || !del[z]) { okb = 0; printf("  p1/p2/z not exterior or z kept\n"); }
        if (nonext) { okb = 0; printf("  %d kept line points not exterior\n", nonext); }
        if (e1 + e2 != (q-5)/2) { okb = 0; printf("  |E1|+|E2|=%d\n", e1+e2); }
        printf("  base configuration: |E1|=%d |E2|=%d -> %s\n", e1, e2, okb ? "BASE_OK" : "BASE_FAIL");
        ok = ok && okb;
    }
    return ok ? 0 : 1;
}

/* ---- extension check: base over GF(29) read in the prime field, F = GF(841) ---- */
static int ext29_mode(const char *fn) {
    /* base field K = GF(29) */
    int q0 = 29;
    /* build F = GF(841) with x^2 - 2 (2 is a non-residue mod 29) */
    p = 29; k = 2; q = 841; int c[2] = {29-2, 0}; build_field(c); build_points(); find_abs();
    /* K-points: points all of whose (normalized) coordinates are < 29 */
    char *del0 = calloc(NP, 1); int f2[2];
    int ns0 = read_set(fn, del0, f2);   /* coordinates < 29 are K-elements in F's encoding */
    int p1 = f2[0], p2 = f2[1];
    int z = -1; for (int i = 0; i < NP; i++) if (dot(i,p1) == 0 && dot(i,p2) == 0) z = i;
    #define ISK(i) (P[i].x[0] < q0 && P[i].x[1] < q0 && P[i].x[2] < q0)
    /* K-exterior: non-absolute and polar meets the K-conic in 2 K-points */
    int *absK = malloc(sizeof(int)*NP), nK = 0; for (int j = 0; j < NABS; j++) if (ISK(ABS[j])) absK[nK++] = ABS[j];
    if (nK != q0+1) { printf("FAIL K-conic %d\n", nK); return 1; }
    char *SF = calloc(NP, 1); int nE1 = 0, ny0 = 0, nsf = 0;
    SF[p1] = SF[p2] = 1; SF[z] = 1;
    for (int i = 0; i < NP; i++) {
        int on1 = dot(i,p1) == 0, on2 = dot(i,p2) == 0;
        if (on1) { int inE1 = ISK(i) && !del0[i]; if (inE1) nE1++; else SF[i] = 1; }
        if (on2) {
            if (!is_ext(i)) SF[i] = 1;
            if (ISK(i) && del0[i] && i != z) { int ck = 0; for (int j = 0; j < nK; j++) if (dot(i, absK[j]) == 0) ck++;
                if (dot(i,i) != 0 && ck == 2) { SF[i] = 1; ny0++; } }
        }
    }
    for (int i = 0; i < NP; i++) nsf += SF[i];
    int *S = malloc(sizeof(int)*nsf), m = 0; for (int i = 0; i < NP; i++) if (SF[i]) S[m++] = i;
    long bad = 0, surv = 0;
    for (int x = 0; x < NP; x++) { if (SF[x]) continue; surv++;
        int lost = 0; for (int j = 0; j < m; j++) if (dot(x, S[j]) == 0) lost++;
        int allowed = dot(x,x) == 0 ? 1 : 2; if (lost > allowed) bad++; }
    int t = (q+7)/2; int ok = (nsf == (3*q+11)/2) && (surv == (long)q*q - t - 1) && bad == 0;
    printf("ext29: base |S0|=%d |E1|=%d |Y0|=%d; q=%d |S_F|=%d (want %d) survivors=%ld (want %d) bad=%ld -> %s\n",
           ns0, nE1, ny0, q, nsf, (3*q+11)/2, surv, q*q-t-1, bad, ok ? "EXT_OK" : "EXT_FAIL");
    printf("  gives f(%d)=%d\n", q*(q-1)-t, q*q-t);
    return ok ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc >= 3 && !strcmp(argv[1], "ext29")) return ext29_mode(argv[2]);
    if (argc < 5 || strcmp(argv[1], "base")) { fprintf(stderr, "usage\n"); return 2; }
    p = atoi(argv[2]); k = atoi(argv[3]); q = 1; for (int i = 0; i < k; i++) q *= p;
    int c[8] = {0}; if (k > 1) { if (argc < 5 + k) { fprintf(stderr, "need coeffs\n"); return 2; } for (int i = 0; i < k; i++) c[i] = atoi(argv[5+i]); }
    build_field(c); build_points(); find_abs();
    return base_mode(argv[4]);
}
