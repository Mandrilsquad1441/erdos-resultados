/* c563v2 (adds zero-slack counters and a degree look-ahead to c563.c; same answers expected).
   Independent exhaustive check for Erdos #563 cells, written by Claude Opus 5.5 without reading progA.c/progB.c.
   Cell (n,m,t): is there a red/blue colouring of K_n in which every m-set has >= t edges of each colour?
   Reduction: lo_m = t, lo_s = ceil(s*lo_{s-1}/(s-2)) for s > m (averaging), hi_s = C(s,2) - lo_s.
   E = number of red edges, WLOG E <= C(n,2)/2 (swap colours). Vertices sorted by degree (non-increasing).
   For X = V \ S:  e(X) = E - sum_{v in S} d(v) + e(S), so  sum d(S) - E + lo_{n-|S|} <= e(S) <= sum d(S) - E + hi_{n-|S|}
   for every S with 0 <= |S| <= n-m. |S| = 0, 1 fix the ranges of E and of the degrees; |S| >= 2 are checked in the search.
   Search: pairs in row order (0,1),(0,2),...; prune only on violated bounds, on degrees, and on this symmetry rule:
   for row k and positions k < p < q with equal degree and equal adjacency to rows 0..k-1, A[k][q] = 1 implies A[k][p] = 1.
   (Sound: reorder positions > k inside those classes, row by row; earlier rows keep their pattern.)
   Usage: c563 n m t [part parts]  -> prints SAT with a witness, or UNSAT, per E and in total. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 20
static int n, m, t, r, part = 0, parts = 1;
static int lo[MAXN + 1], hi[MAXN + 1];
static int nsets, *setsz, *upS, *loS; static unsigned *setmask;
static int npairs, pa[MAXN * MAXN], pb[MAXN * MAXN], *pstart, *plist;
static int D[MAXN], E, rem_[MAXN], undv[MAXN], A[MAXN][MAXN], prevSame[MAXN][MAXN];
static unsigned colbits[MAXN];
static int *setpairs_start, *setpairs, blk1[MAXN*MAXN], blk0[MAXN*MAXN], decided[MAXN*MAXN], pidx[MAXN][MAXN];
static int verbose, selE = -1, selFrom = 0, selStep = 1, selOff = 0;
static long long nodes, seqs, seqsSearched; static int found;
static int C2(int x) { return x * (x - 1) / 2; }

static void print_witness(void) {
  printf("WITNESS n=%d E=%d\n", n, E);
  for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) putchar(i == j ? '0' : (A[i][j] ? '1' : '0')); putchar('\n'); }
}
static int lookahead(void) {
  for (int v = 0; v < n; v++) {
    int can1 = 0, can0 = 0;
    for (int w = 0; w < n; w++) { if (w == v) continue; int q = pidx[v][w]; if (decided[q]) continue;
      if (!blk1[q] && rem_[w] > 0) can1++; if (!blk0[q]) can0++; }
    if (can1 < rem_[v] || can0 < undv[v] - rem_[v]) return 0;
  }
  return 1;
}
static void dfs(int p) {
  if (found) return;
  nodes++;
  if (p == npairs) { found = 1; print_witness(); return; }
  int a = pa[p], b = pb[p];
  if (b == a + 1) {  /* entering row a: classes by degree and adjacency to rows < a */
    for (int q = a + 1; q < n; q++) {
      prevSame[a][q] = -1;
      for (int s = q - 1; s > a; s--) if (D[s] == D[q] && colbits[s] == colbits[q]) { prevSame[a][q] = s; break; }
    }
  }
  for (int val = 1; val >= 0; val--) {
    if (val) { if (rem_[a] == 0 || rem_[b] == 0) continue; if (prevSame[a][b] >= 0 && !A[a][prevSame[a][b]]) continue; }
    else { if (rem_[a] > undv[a] - 1 || rem_[b] > undv[b] - 1) continue; }
    undv[a]--; undv[b]--; if (val) { rem_[a]--; rem_[b]--; colbits[b] |= 1u << a; }
    A[a][b] = A[b][a] = val;
    int ok = 1, i, *lst = plist + pstart[p], cnt = pstart[p + 1] - pstart[p];
    int *sl = val ? upS : loS; int *blk = val ? blk1 : blk0;
    decided[p] = 1;
    for (i = 0; i < cnt; i++) {
      int s = lst[i];
      if (--sl[s] < 0) { i++; ok = 0; break; }
      if (sl[s] == 0) for (int u = setpairs_start[s]; u < setpairs_start[s + 1]; u++) blk[setpairs[u]]++;
    }
    if (ok) ok = lookahead();
    if (ok) dfs(p + 1);
    for (int j = 0; j < i; j++) { int s = lst[j]; if (sl[s] == 0) for (int u = setpairs_start[s]; u < setpairs_start[s + 1]; u++) blk[setpairs[u]]--; sl[s]++; }
    decided[p] = 0;
    undv[a]++; undv[b]++; if (val) { rem_[a]++; rem_[b]++; colbits[b] &= ~(1u << a); }
    A[a][b] = A[b][a] = 0;
    if (found) return;
  }
}
static void run_seq(void) {
  seqs++;
  if ((seqs - 1) % parts != part) return;
  for (int s = 0; s < nsets; s++) {
    int sd = 0; for (int v = 0; v < n; v++) if (setmask[s] >> v & 1) sd += D[v];
    int k = setsz[s], Lb = sd - E + lo[n - k], Ub = sd - E + hi[n - k];
    upS[s] = Ub; loS[s] = C2(k) - Lb;
    if (upS[s] < 0 || loS[s] < 0) return;
  }
  seqsSearched++;
  if (selE >= 0 && (E != selE || seqsSearched < selFrom || (seqsSearched - selFrom) % selStep != selOff)) return;  /* SEQSEL=E:from:step:off (1-based index among sequences that pass the check) */
  memset(blk1, 0, sizeof blk1); memset(blk0, 0, sizeof blk0); memset(decided, 0, sizeof decided);
  for (int s = 0; s < nsets; s++) for (int u = setpairs_start[s]; u < setpairs_start[s + 1]; u++) { if (upS[s] == 0) blk1[setpairs[u]]++; if (loS[s] == 0) blk0[setpairs[u]]++; }
  for (int v = 0; v < n; v++) { rem_[v] = D[v]; undv[v] = n - 1; colbits[v] = 0; }
  memset(A, 0, sizeof A);
  long long before = nodes; dfs(0);
  if (verbose) { printf("  seq"); for (int v = 0; v < n; v++) printf(" %d", D[v]); printf(" nodes=%lld\n", nodes - before); fflush(stdout); }
}
static void gen(int i, int maxd, int dmin, int left) {
  if (found) return;
  if (i == n) { if (left == 0) run_seq(); return; }
  int slots = n - i;
  for (int d = maxd; d >= dmin; d--) {
    if (d * slots < left) break;            /* cannot reach the sum even with d everywhere */
    if (left - d < dmin * (slots - 1)) continue;
    D[i] = d; gen(i + 1, d, dmin, left - d);
  }
}
int main(int argc, char **argv) {
  if (argc < 4) { fprintf(stderr, "usage: c563 n m t [part parts]\n"); return 2; }
  n = atoi(argv[1]); m = atoi(argv[2]); t = atoi(argv[3]); if (argc >= 6) { part = atoi(argv[4]); parts = atoi(argv[5]); }
  r = n - m;
  lo[m] = t; for (int s = m + 1; s <= n; s++) lo[s] = (s * lo[s - 1] + (s - 3)) / (s - 2);
  for (int s = m; s <= n; s++) { hi[s] = C2(s) - lo[s]; if (lo[s] > hi[s]) { printf("CELL n=%d m=%d t=%d : UNSAT (bounds cross at s=%d)\n", n, m, t, s); return 0; } }
  printf("bounds:"); for (int s = m; s <= n; s++) printf(" s=%d:[%d,%d]", s, lo[s], hi[s]); printf("\n");
  /* sets S with 2 <= |S| <= r */
  nsets = 0; for (unsigned x = 0; x < (1u << n); x++) { int c = __builtin_popcount(x); if (c >= 2 && c <= r) nsets++; }
  setmask = malloc(nsets * sizeof(unsigned)); setsz = malloc(nsets * sizeof(int)); upS = malloc(nsets * sizeof(int)); loS = malloc(nsets * sizeof(int));
  nsets = 0; for (unsigned x = 0; x < (1u << n); x++) { int c = __builtin_popcount(x); if (c >= 2 && c <= r) { setmask[nsets] = x; setsz[nsets] = c; nsets++; } }
  npairs = 0; for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) { pa[npairs] = a; pb[npairs] = b; npairs++; }
  pstart = calloc(npairs + 1, sizeof(int));
  for (int p = 0; p < npairs; p++) for (int s = 0; s < nsets; s++) if ((setmask[s] >> pa[p] & 1) && (setmask[s] >> pb[p] & 1)) pstart[p + 1]++;
  for (int p = 0; p < npairs; p++) pstart[p + 1] += pstart[p];
  plist = malloc(pstart[npairs] * sizeof(int));
  { int *fill = calloc(npairs, sizeof(int));
    for (int p = 0; p < npairs; p++) for (int s = 0; s < nsets; s++) if ((setmask[s] >> pa[p] & 1) && (setmask[s] >> pb[p] & 1)) plist[pstart[p] + fill[p]++] = s; free(fill); }
  for (int p = 0; p < npairs; p++) pidx[pa[p]][pb[p]] = pidx[pb[p]][pa[p]] = p;
  setpairs_start = calloc(nsets + 1, sizeof(int));
  for (int s = 0; s < nsets; s++) setpairs_start[s + 1] = setpairs_start[s] + setsz[s] * (setsz[s] - 1) / 2;
  setpairs = malloc(setpairs_start[nsets] * sizeof(int));
  for (int s = 0; s < nsets; s++) { int k = setpairs_start[s];
    for (int a = 0; a < n; a++) if (setmask[s] >> a & 1) for (int b = a + 1; b < n; b++) if (setmask[s] >> b & 1) setpairs[k++] = pidx[a][b]; }
  verbose = getenv("VERBOSE") != NULL;
  if (getenv("SEQSEL")) sscanf(getenv("SEQSEL"), "%d:%d:%d:%d", &selE, &selFrom, &selStep, &selOff);
  int Emin = lo[n], Emax = hi[n] < C2(n) / 2 ? hi[n] : C2(n) / 2;
  long long totnodes = 0;
  for (E = Emin; E <= Emax && !found; E++) {
    int dmin = E - hi[n - 1], dmax = E - lo[n - 1];
    if (dmin < 0) dmin = 0; if (dmax > n - 1) dmax = n - 1;
    nodes = seqs = seqsSearched = 0;
    if (dmin <= dmax) gen(0, dmax, dmin, 2 * E);
    printf("E=%d degrees [%d,%d] sequences=%lld searched=%lld nodes=%lld %s\n", E, dmin, dmax, seqs, seqsSearched, nodes, found ? "SAT" : "UNSAT");
    fflush(stdout); totnodes += nodes;
  }
  printf("CELL n=%d m=%d t=%d part %d/%d : %s (E range %d..%d) total nodes=%lld\n", n, m, t, part, parts, found ? "SAT" : "UNSAT", Emin, Emax, totnodes);
  return 0;
}
