/* gen1157.c  (program A)
 * Erdos #1157: f_r(N;k,s) = max number of r-edges on N points such that
 * every k points span at most s-1 edges.
 *
 * Lists, up to isomorphism, all admissible r-graphs with >= M edges on N points,
 * level by level: a system on n points is obtained from one on n-1 points by
 * adding a point of minimum degree.  If H has m edges on n points, a point of
 * minimum degree has degree <= floor(r m / n), so deleting it leaves
 * >= m - floor(r m/n) edges; m - floor(rm/n) is nondecreasing in m (n > r).
 * Thresholds: L(N)=M, L(n-1)=L(n)-floor(r L(n)/n) (clamped at 0).
 * "Admissible" on n points: every set of min(k,n) points spans <= s-1 edges.
 * Isomorphism rejection: nauty canonical labelling of the point/edge incidence graph.
 *
 * usage: gen1157 r k s N M        prints classes per level, by number of edges
 */
#define MAXN 64
#define WORDSIZE 64
#include "nauty.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <signal.h>
#include <unistd.h>
static void onalarm(int sig) { (void)sig; printf("TIMEOUT\n"); fflush(stdout); _exit(3); }

typedef uint16_t u16;
#define MAXE 60

static int R, K, S, N, M;
static int Lth[32];

/* storage of one level */
typedef struct { u16 *edges; int *off; unsigned char *cnt; long n, cap, ecap, eused; uint32_t *ht; long hcap; } Level;

static uint64_t hashlist(const u16 *e, int m) {
  uint64_t h = 1469598103934665603ULL ^ (uint64_t)m;
  for (int i = 0; i < m; i++) { h ^= e[i]; h *= 1099511628211ULL; h ^= h >> 29; }
  return h;
}

static void level_init(Level *L) {
  L->n = 0; L->cap = 1 << 16; L->ecap = 1 << 20; L->eused = 0;
  L->edges = malloc(sizeof(u16) * L->ecap); L->off = malloc(sizeof(int) * L->cap); L->cnt = malloc(L->cap);
  L->hcap = 1 << 18; L->ht = calloc(L->hcap, sizeof(uint32_t));
}
static void level_free(Level *L) { free(L->edges); free(L->off); free(L->cnt); free(L->ht); }

static void rehash(Level *L) {
  long nc = L->hcap * 2; uint32_t *nt = calloc(nc, sizeof(uint32_t));
  for (long i = 0; i < L->n; i++) {
    uint64_t h = hashlist(L->edges + L->off[i], L->cnt[i]); long p = h & (nc - 1);
    while (nt[p]) p = (p + 1) & (nc - 1);
    nt[p] = (uint32_t)(i + 1);
  }
  free(L->ht); L->ht = nt; L->hcap = nc;
}

/* insert canonical list; returns 1 if new */
static int level_insert(Level *L, const u16 *e, int m) {
  uint64_t h = hashlist(e, m); long p = h & (L->hcap - 1);
  while (L->ht[p]) {
    long i = L->ht[p] - 1;
    if (L->cnt[i] == m && memcmp(L->edges + L->off[i], e, m * sizeof(u16)) == 0) return 0;
    p = (p + 1) & (L->hcap - 1);
  }
  if (L->n == L->cap) { L->cap *= 2; L->off = realloc(L->off, sizeof(int) * L->cap); L->cnt = realloc(L->cnt, L->cap); }
  if (L->eused + m > L->ecap) { L->ecap *= 2; L->edges = realloc(L->edges, sizeof(u16) * L->ecap); }
  memcpy(L->edges + L->eused, e, m * sizeof(u16));
  L->off[L->n] = (int)L->eused; L->cnt[L->n] = (unsigned char)m; L->eused += m; L->n++;
  L->ht[p] = (uint32_t)L->n;
  if (L->n * 2 > L->hcap) rehash(L);
  return 1;
}

static int cmpu16(const void *a, const void *b) { return (int)*(const u16 *)a - (int)*(const u16 *)b; }

/* canonical form via nauty */
static void canon(int n, const u16 *e, int m, u16 *out) {
  graph g[MAXN * 1], cg[MAXN * 1];
  int lab[MAXN], ptn[MAXN], orbits[MAXN];
  static DEFAULTOPTIONS_GRAPH(options);
  statsblk stats;
  int nv = n + m;
  if (m == 0 || n == 0) { for (int i = 0; i < m; i++) out[i] = e[i]; qsort(out, m, sizeof(u16), cmpu16); return; }
  options.getcanon = TRUE; options.defaultptn = FALSE;
  EMPTYGRAPH(g, 1, nv);
  for (int j = 0; j < m; j++)
    for (int v = 0; v < n; v++)
      if (e[j] >> v & 1) { ADDONEEDGE(g, v, n + j, 1); }
  for (int i = 0; i < nv; i++) { lab[i] = i; ptn[i] = 1; }
  ptn[n - 1] = 0; ptn[nv - 1] = 0;
  densenauty(g, lab, ptn, orbits, &options, &stats, 1, nv, cg);
  int newl[MAXN];
  for (int i = 0; i < n; i++) newl[lab[i]] = i;
  for (int j = 0; j < m; j++) {
    u16 x = 0;
    for (int v = 0; v < n; v++) if (e[j] >> v & 1) x |= (u16)(1u << newl[v]);
    out[j] = x;
  }
  qsort(out, m, sizeof(u16), cmpu16);
}

/* ---- link enumeration for adding point n-1 to a parent on n-1 points ---- */
static int nold;               /* n-1 */
static int ncand;              /* number of (r-1)-subsets of old points */
static u16 cand[1024];
static int nQ;                 /* number of (k-1)-subsets (or 1: all old points) */
static int *Qof[1024];         /* for each candidate, list of Q indices containing it */
static int Qcnt[1024];
static int slack[20000];
static int degold[32], degL[32];
static u16 pe[MAXE]; static int pm;
static int dmin, dcap;
static int chosen[64], nch;
static Level *outL;
static long nleaves;
static u16 Qmask[20000];

static void leaf(void) {
  int d = nch, n = nold + 1;   /* d == dtarget */
  if (pm + d < Lth[n]) return;
  for (int u = 0; u < nold; u++) if (degold[u] + degL[u] < d) return;   /* new point has minimum degree */
  u16 ce[MAXE], cf[MAXE];
  int m = 0;
  for (int i = 0; i < pm; i++) ce[m++] = pe[i];
  for (int i = 0; i < d; i++) ce[m++] = (u16)(cand[chosen[i]] | (1u << nold));
  if (m > MAXE) { fprintf(stderr, "MAXE exceeded\n"); exit(1); }
  canon(n, ce, m, cf);
  nleaves++;
  level_insert(outL, cf, m);
}

static int dtarget;
static int sufcnt[32][1025];   /* sufcnt[u][i] = number of candidates j >= i containing u */

static void rec(int i) {
  if (nch == dtarget) { leaf(); return; }
  /* every old point must end with degree >= dtarget (new point has minimum degree) */
  int def = 0;
  for (int u = 0; u < nold; u++) {
    int x = dtarget - degold[u] - degL[u];
    if (x > 0) { if (sufcnt[u][i] < x) return; def += x; }
  }
  if (def > (R - 1) * (dtarget - nch)) return;
  for (; i < ncand; i++) {
    if (nch + (ncand - i) < dtarget) return;
    int ok = 1, j;
    for (j = 0; j < Qcnt[i]; j++) if (slack[Qof[i][j]] == 0) { ok = 0; break; }
    if (!ok) continue;
    for (j = 0; j < Qcnt[i]; j++) slack[Qof[i][j]]--;
    for (int v = 0; v < nold; v++) if (cand[i] >> v & 1) degL[v]++;
    chosen[nch++] = i;
    rec(i + 1);
    nch--;
    for (int v = 0; v < nold; v++) if (cand[i] >> v & 1) degL[v]--;
    for (j = 0; j < Qcnt[i]; j++) slack[Qof[i][j]]++;
  }
}

static int popc(unsigned x) { return __builtin_popcount(x); }

int main(int argc, char **argv) {
  if (argc < 6) { fprintf(stderr, "usage: %s r k s N M\n", argv[0]); return 1; }
  if (argc > 6) { signal(SIGALRM, onalarm); alarm((unsigned)atoi(argv[6])); }
  R = atoi(argv[1]); K = atoi(argv[2]); S = atoi(argv[3]); N = atoi(argv[4]); M = atoi(argv[5]);
  if (N > 16) { fprintf(stderr, "N<=16\n"); return 1; }
  Lth[N] = M;
  for (int n = N; n >= 1; n--) { int t = Lth[n] - (R * Lth[n]) / n; Lth[n - 1] = t < 0 ? 0 : t; }
  nauty_check(WORDSIZE, 1, MAXN, NAUTYVERSIONID);
  Level cur, nxt; level_init(&cur);
  u16 dummy[1]; level_insert(&cur, dummy, 0);   /* empty system on 0 points */
  for (int n = 1; n <= N; n++) {
    nold = n - 1;
    /* candidates: (r-1)-subsets of old points */
    ncand = 0;
    for (unsigned x = 0; x < (1u << nold); x++) if (popc(x) == R - 1) cand[ncand++] = (u16)x;
    /* Q sets */
    nQ = 0;
    if (nold >= K - 1) { for (unsigned x = 0; x < (1u << nold); x++) if (popc(x) == K - 1) Qmask[nQ++] = (u16)x; }
    else { Qmask[nQ++] = (u16)((1u << nold) - 1); }
    for (int i = 0; i < ncand; i++) {
      int c = 0; for (int q = 0; q < nQ; q++) if ((cand[i] & Qmask[q]) == cand[i]) c++;
      Qof[i] = malloc(sizeof(int) * (c + 1)); Qcnt[i] = 0;
      for (int q = 0; q < nQ; q++) if ((cand[i] & Qmask[q]) == cand[i]) Qof[i][Qcnt[i]++] = q;
    }
    for (int u = 0; u < nold; u++) { sufcnt[u][ncand] = 0; for (int i = ncand - 1; i >= 0; i--) sufcnt[u][i] = sufcnt[u][i + 1] + ((cand[i] >> u) & 1); }
    level_init(&nxt); outL = &nxt; nleaves = 0;
    for (long p = 0; p < cur.n; p++) {
      pm = cur.cnt[p]; memcpy(pe, cur.edges + cur.off[p], pm * sizeof(u16));
      for (int u = 0; u < nold; u++) { degold[u] = 0; degL[u] = 0; }
      for (int i = 0; i < pm; i++) for (int u = 0; u < nold; u++) if (pe[i] >> u & 1) degold[u]++;
      for (int q = 0; q < nQ; q++) { int c = 0; for (int i = 0; i < pm; i++) if ((pe[i] & Qmask[q]) == pe[i]) c++; slack[q] = (S - 1) - c; if (slack[q] < 0) { fprintf(stderr, "bad parent\n"); exit(1); } }
      dmin = Lth[n] - pm; if (dmin < 0) dmin = 0;
      if (n > R) dcap = (R * pm) / (n - R); else dcap = ncand;
      if (dcap > ncand) dcap = ncand;
      if (dcap > 63) dcap = 63;
      if (dmin > dcap) continue;
      for (dtarget = dmin; dtarget <= dcap; dtarget++) { nch = 0; rec(0); }
    }
    for (int i = 0; i < ncand; i++) free(Qof[i]);
    /* report */
    long byE[256]; memset(byE, 0, sizeof byE); int mx = -1;
    for (long i = 0; i < nxt.n; i++) { byE[nxt.cnt[i]]++; if (nxt.cnt[i] > mx) mx = nxt.cnt[i]; }
    printf("n=%d >=%d: %ld classes (leaves %ld)", n, Lth[n], nxt.n, nleaves);
    if (mx >= 0) { printf("  max=%d  by m:", mx); for (int m = 0; m <= mx; m++) if (byE[m]) printf(" %d:%ld", m, byE[m]); }
    printf("\n"); fflush(stdout);
    if (n == N && mx >= 0) {
      int all = getenv("PRINTALL") != NULL;
      for (long i = 0; i < nxt.n; i++) if (nxt.cnt[i] == mx) {
        printf("witness:"); for (int j = 0; j < mx; j++) { printf(" "); for (int v = 0; v < N; v++) if (nxt.edges[nxt.off[i] + j] >> v & 1) printf("%c", v < 10 ? '0' + v : 'a' + v - 10); }
        printf("\n"); if (!all) break; }
    }
    level_free(&cur); cur = nxt;
    if (cur.n == 0) { for (int nn = n + 1; nn <= N; nn++) printf("n=%d >=%d: 0 classes\n", nn, Lth[nn]); break; }
  }
  return 0;
}
