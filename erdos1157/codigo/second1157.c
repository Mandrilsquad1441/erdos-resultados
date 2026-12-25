/* second1157.c  (program B, written separately from gen1157.c; no nauty)
 *
 * Erdos #1157.  An r-graph on n points is "good" if every set of min(k,n) points
 * contains at most s-1 edges.  f_r(N;k,s) = max edges of a good r-graph on N points.
 *
 * Reduction: if H is good with m edges on n > r points, a point of minimum degree
 * has degree <= floor(r*m/n); removing it gives a good r-graph on n-1 points with
 * >= m - floor(r*m/n) edges, and m -> m - floor(r*m/n) is nondecreasing.
 * So with T(N)=M, T(n-1)=max(0,T(n)-floor(r*T(n)/n)), every good r-graph on n points
 * with >= T(n) edges is obtained from a good one on n-1 points with >= T(n-1) edges
 * by adding one point of minimum degree (checked directly at the end of each link).
 *
 * Isomorphism: own canonical form (colour refinement + individualisation, minimum
 * over all leaves of the search tree), duplicates removed by sorting.
 *
 * usage: second1157 r k s N M
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define ME 64           /* max edges */
typedef struct { uint8_t m; uint16_t e[ME]; } Sys;   /* edges sorted increasingly */

static int r_, k_, s_, N_, M_;

/* ------------------------------------------------------------------ canonical form */
static int cn, cm; static uint16_t ce[ME];
static uint16_t best[ME]; static int havebest;

static int cmp16(const void *a, const void *b) { uint16_t x = *(const uint16_t *)a, y = *(const uint16_t *)b; return (x > y) - (x < y); }

/* refine colouring col[0..cn-1] (values 0..), returns number of colours */
typedef struct { int v; int oc; int len; uint32_t sig[ME]; } Sg;
static Sg sgs[16];
static int cmpsg(const void *a, const void *b) {
  const Sg *x = a, *y = b;
  if (x->oc != y->oc) return x->oc - y->oc;
  if (x->len != y->len) return x->len - y->len;
  for (int i = 0; i < x->len; i++) if (x->sig[i] != y->sig[i]) return x->sig[i] < y->sig[i] ? -1 : 1;
  return 0;
}
static int cmpsg_nov(const Sg *x, const Sg *y) { return cmpsg(x, y); }
static int cmpu32(const void *a, const void *b) { uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return (x > y) - (x < y); }

static int refine(int *col) {
  int ncol = 0;
  for (int v = 0; v < cn; v++) if (col[v] + 1 > ncol) ncol = col[v] + 1;
  for (;;) {
    for (int v = 0; v < cn; v++) {
      Sg *g = &sgs[v]; g->v = v; g->oc = col[v]; g->len = 0;
      for (int j = 0; j < cm; j++) if (ce[j] >> v & 1) {
        /* sorted colours of the other vertices, packed */
        int t[8], q = 0;
        for (int u = 0; u < cn; u++) if (u != v && (ce[j] >> u & 1)) t[q++] = col[u];
        for (int a = 1; a < q; a++) { int x = t[a], b = a - 1; while (b >= 0 && t[b] > x) { t[b + 1] = t[b]; b--; } t[b + 1] = x; }
        uint32_t w = 0; for (int a = 0; a < q; a++) w = w * 17u + (uint32_t)(t[a] + 1);
        g->sig[g->len++] = w;
      }
      qsort(g->sig, g->len, sizeof(uint32_t), cmpu32);
    }
    Sg tmp[16]; memcpy(tmp, sgs, sizeof(Sg) * cn);
    qsort(tmp, cn, sizeof(Sg), cmpsg);
    int nc = 0;
    for (int i = 0; i < cn; i++) {
      if (i > 0 && cmpsg_nov(&tmp[i], &tmp[i - 1]) != 0) nc++;
      col[tmp[i].v] = nc;
    }
    nc++;
    if (nc == ncol) return nc;
    ncol = nc;
  }
}

static void leafform(const int *col) {
  /* col is discrete: vertex v gets label col[v] */
  uint16_t f[ME];
  for (int j = 0; j < cm; j++) { uint16_t x = 0; for (int v = 0; v < cn; v++) if (ce[j] >> v & 1) x |= (uint16_t)(1u << col[v]); f[j] = x; }
  qsort(f, cm, sizeof(uint16_t), cmp16);
  int less = !havebest;
  if (havebest) for (int j = 0; j < cm; j++) if (f[j] != best[j]) { less = f[j] < best[j]; break; }
  if (less) { memcpy(best, f, cm * sizeof(uint16_t)); havebest = 1; }
}

static void search(int *col, int ncol) {
  if (ncol == cn) { leafform(col); return; }
  /* first colour class (smallest colour) with >1 vertex */
  int cnt[16] = {0};
  for (int v = 0; v < cn; v++) cnt[col[v]]++;
  int c = 0; while (cnt[c] < 2) c++;
  for (int v = 0; v < cn; v++) if (col[v] == c) {
    int nc[16];
    /* individualise v: v keeps colour c, the rest of its class move just after it */
    for (int u = 0; u < cn; u++) nc[u] = col[u] > c ? col[u] + 1 : col[u];
    for (int u = 0; u < cn; u++) if (col[u] == c && u != v) nc[u] = c + 1;
    int k2 = refine(nc);
    search(nc, k2);
  }
}

static void canonical(int n, const uint16_t *e, int m, uint16_t *out) {
  cn = n; cm = m; memcpy(ce, e, m * sizeof(uint16_t));
  if (m == 0 || n == 0) { return; }
  int col[16];
  for (int v = 0; v < n; v++) col[v] = 0;
  int nc = refine(col);
  havebest = 0;
  search(col, nc);
  memcpy(out, best, m * sizeof(uint16_t));
}

/* ------------------------------------------------------------------ levels */
typedef struct { Sys *a; long n, cap; } Vec;
static int cmpsys(const void *a, const void *b);
static void dedupe(Vec *v) {
  qsort(v->a, v->n, sizeof(Sys), cmpsys);
  long u = 0;
  for (long i = 0; i < v->n; i++) if (u == 0 || cmpsys(&v->a[i], &v->a[u - 1]) != 0) v->a[u++] = v->a[i];
  v->n = u;
}
static long lastdedupe = 0;
static void push(Vec *v, const Sys *s) {
  if (v->n >= 2000000 && v->n >= 2 * lastdedupe) { dedupe(v); lastdedupe = v->n; }
  if (v->n == v->cap) { v->cap = v->cap ? v->cap * 2 : 1024; v->a = realloc(v->a, sizeof(Sys) * v->cap); if (!v->a) { fprintf(stderr, "out of memory\n"); exit(2); } }
  v->a[v->n++] = *s;
}
static int cmpsys(const void *a, const void *b) {
  const Sys *x = a, *y = b;
  if (x->m != y->m) return (int)x->m - (int)y->m;
  for (int i = 0; i < x->m; i++) if (x->e[i] != y->e[i]) return x->e[i] < y->e[i] ? -1 : 1;
  return 0;
}

/* data for extending one parent */
static int pn;                 /* number of old points */
static Sys par;
static uint16_t lk[2048]; static int nlk;          /* candidate link sets: (r-1)-subsets of old points */
static uint16_t big[20000]; static int nbig;       /* the (k-1)-subsets of old points, or all of them */
static int inbig[20000];                            /* edges of parent inside each */
static int addin[20000];                            /* link sets chosen inside each */
static int need;                                    /* minimum number of link sets */
static int pick[64], npick;
static Vec *outv;
static long nchild;

static void emit(void) {
  Sys c; c.m = (uint8_t)(par.m + npick);
  uint16_t raw[ME];
  for (int i = 0; i < par.m; i++) raw[i] = par.e[i];
  for (int i = 0; i < npick; i++) raw[par.m + i] = (uint16_t)(lk[pick[i]] | (1u << pn));
  canonical(pn + 1, raw, c.m, c.e);
  push(outv, &c); nchild++;
}

/* B requires the added point to have minimum degree (as in the reduction):
   exact link size dd; every old point must reach degree >= dd. */
static int dd, dego[16], degl[16];
static int *qs[2048], nqs[2048];          /* big sets containing link set i */
static int later[16][2049];               /* later[u][i]: link sets with index >= i through old point u */
static void ext(int from) {
  if (npick == dd) {
    for (int u = 0; u < pn; u++) if (dego[u] + degl[u] < dd) return;
    emit(); return;
  }
  /* each further link set raises at most r-1 old degrees by one */
  int miss = 0;
  for (int u = 0; u < pn; u++) if (dego[u] + degl[u] < dd) {
    int w = dd - dego[u] - degl[u];
    if (later[u][from] < w) return;        /* not enough link sets left through u */
    miss += w;
  }
  if (miss > (r_ - 1) * (dd - npick)) return;
  for (int i = from; i < nlk; i++) {
    if (npick + (nlk - i) < dd) return;
    uint16_t L = lk[i];
    int ok = 1;
    for (int t = 0; t < nqs[i]; t++) { int q = qs[i][t]; if (inbig[q] + addin[q] + 1 > s_ - 1) { ok = 0; break; } }
    if (!ok) continue;
    for (int t = 0; t < nqs[i]; t++) addin[qs[i][t]]++;
    for (int u = 0; u < pn; u++) if (L >> u & 1) degl[u]++;
    pick[npick++] = i;
    ext(i + 1);
    npick--;
    for (int u = 0; u < pn; u++) if (L >> u & 1) degl[u]--;
    for (int t = 0; t < nqs[i]; t++) addin[qs[i][t]]--;
  }
}

static int bits(unsigned x) { int c = 0; while (x) { c += x & 1; x >>= 1; } return c; }

int main(int argc, char **argv) {
  if (argc != 6) { fprintf(stderr, "usage: second1157 r k s N M\n"); return 1; }
  r_ = atoi(argv[1]); k_ = atoi(argv[2]); s_ = atoi(argv[3]); N_ = atoi(argv[4]); M_ = atoi(argv[5]);
  int T[40]; T[N_] = M_;
  for (int n = N_; n > 0; n--) { int t = T[n] - (r_ * T[n]) / n; T[n - 1] = t > 0 ? t : 0; }
  Vec cur = {0}; Sys empty; empty.m = 0; push(&cur, &empty);
  for (int n = 1; n <= N_; n++) {
    pn = n - 1;
    nlk = 0; for (unsigned x = 0; x < (1u << pn); x++) if (bits(x) == r_ - 1) lk[nlk++] = (uint16_t)x;
    nbig = 0;
    if (pn >= k_ - 1) { for (unsigned x = 0; x < (1u << pn); x++) if (bits(x) == k_ - 1) big[nbig++] = (uint16_t)x; }
    else big[nbig++] = (uint16_t)((1u << pn) - 1);
    for (int i = 0; i < nlk; i++) {
      nqs[i] = 0; qs[i] = malloc(sizeof(int) * (nbig + 1));
      for (int q = 0; q < nbig; q++) if ((lk[i] & big[q]) == lk[i]) qs[i][nqs[i]++] = q;
    }
    for (int u = 0; u < pn; u++) { later[u][nlk] = 0; for (int i = nlk - 1; i >= 0; i--) later[u][i] = later[u][i + 1] + ((lk[i] >> u) & 1); }
    Vec nxt = {0}; outv = &nxt; nchild = 0; lastdedupe = 0;
    for (long p = 0; p < cur.n; p++) {
      par = cur.a[p];
      for (int q = 0; q < nbig; q++) { int c = 0; for (int i = 0; i < par.m; i++) if ((par.e[i] & big[q]) == par.e[i]) c++; inbig[q] = c; addin[q] = 0; }
      need = T[n] - par.m; if (need < 0) need = 0;
      for (int u = 0; u < pn; u++) { dego[u] = 0; degl[u] = 0; for (int i = 0; i < par.m; i++) if (par.e[i] >> u & 1) dego[u]++; }
      int top = n > r_ ? (r_ * par.m) / (n - r_) : nlk;     /* d <= r(m+d)/n */
      if (top > nlk) top = nlk;
      if (top + par.m > ME) top = ME - par.m;
      for (dd = need; dd <= top; dd++) { npick = 0; ext(0); }
      /* the old vertex-sets of size k (not containing the new point) are fine since the parent is good */
    }
    for (int i = 0; i < nlk; i++) free(qs[i]);
    dedupe(&nxt); lastdedupe = 0;
    long by[ME + 1]; memset(by, 0, sizeof by); int mx = -1;
    for (long i = 0; i < nxt.n; i++) { by[nxt.a[i].m]++; if (nxt.a[i].m > mx) mx = nxt.a[i].m; }
    printf("n=%d >=%d: %ld classes (children %ld)", n, T[n], nxt.n, nchild);
    if (mx >= 0) { printf("  max=%d  by m:", mx); for (int m = 0; m <= mx; m++) if (by[m]) printf(" %d:%ld", m, by[m]); }
    printf("\n"); fflush(stdout);
    if (n == N_ && mx >= 0) {
      for (long i = 0; i < nxt.n; i++) if (nxt.a[i].m == mx) {
        printf("witness:");
        for (int j = 0; j < mx; j++) { printf(" "); for (int v = 0; v < N_; v++) if (nxt.a[i].e[j] >> v & 1) printf("%x", v); }
        printf("\n"); break; }
    }
    free(cur.a); cur = nxt;
    if (cur.n == 0) { for (int nn = n + 1; nn <= N_; nn++) printf("n=%d >=%d: 0 classes\n", nn, T[nn]); break; }
  }
  return 0;
}
