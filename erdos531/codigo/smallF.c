/* smallF.c -- small-N checks of the definition (independent of the search code).
 * Hypergraph H(n,k): vertices 1..n, one edge FS(A) (distinct subset-sum values) for every
 * k-set A of distinct positive integers with sum(A) <= n.  A colouring is "proper" if
 * no edge is monochromatic.  F(k) = least n with no proper colouring.
 *   ./smallF naive k n   : loops over ALL 2^n colourings (colour of 1 not fixed) and all
 *                          edges, counts proper colourings (n <= 26).
 *   ./smallF dpll k n    : complete backtracking search (unit propagation on edges, colour
 *                          of 1 fixed to 0, values branched in order 1..n); counts proper
 *                          colourings with colour(1)=0 if "count" given, else stops at the
 *                          first and prints it.
 *   ./smallF dpll k n count
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXE 400000
#define MAXV 200
static int n, k;
static int ne, esz[MAXE], *ev[MAXE];
static int *inc[MAXV + 1], ninc[MAXV + 1];
static void gen_rec(int depth, int prev, int sum, int *a) {
  if (depth == k) {
    int vals[64], nv = 0;
    for (int m = 1; m < (1 << k); m++) {
      int s = 0;
      for (int i = 0; i < k; i++) if (m >> i & 1) s += a[i];
      int dup = 0;
      for (int t = 0; t < nv; t++) if (vals[t] == s) dup = 1;
      if (!dup) vals[nv++] = s;
    }
    if (ne >= MAXE) { fprintf(stderr, "too many edges\n"); exit(1); }
    ev[ne] = malloc(sizeof(int) * nv); memcpy(ev[ne], vals, sizeof(int) * nv); esz[ne] = nv; ne++;
    return;
  }
  for (int x = prev + 1;; x++) {
    int r = k - depth, need = 0;
    for (int i = 0; i < r; i++) need += x + i;
    if (sum + need > n) break;
    a[depth] = x; gen_rec(depth + 1, x, sum + x, a);
  }
}
static void build(void) {
  int a[8]; ne = 0; gen_rec(0, 0, 0, a);
  for (int v = 1; v <= n; v++) ninc[v] = 0;
  for (int e = 0; e < ne; e++) for (int t = 0; t < esz[e]; t++) ninc[ev[e][t]]++;
  for (int v = 1; v <= n; v++) { inc[v] = malloc(sizeof(int) * (ninc[v] + 1)); ninc[v] = 0; }
  for (int e = 0; e < ne; e++) for (int t = 0; t < esz[e]; t++) { int v = ev[e][t]; inc[v][ninc[v]++] = e; }
}
/* ---------- naive ---------- */
static long long naive(void) {
  long long good = 0;
  for (long long m = 0; m < (1LL << n); m++) {
    int ok = 1;
    for (int e = 0; e < ne && ok; e++) {
      int c0 = (m >> (ev[e][0] - 1)) & 1, same = 1;
      for (int t = 1; t < esz[e]; t++) if (((m >> (ev[e][t] - 1)) & 1) != c0) { same = 0; break; }
      if (same) ok = 0;
    }
    good += ok;
  }
  return good;
}
/* ---------- DPLL ---------- */
static int col[MAXV + 1];
static int n0[MAXE], n1[MAXE];
static int trail[MAXV + 1], tl;
static long long nodes, sols;
static int countmode;
static int assign(int v, int c) {  /* returns 0 on conflict; pushes to trail */
  col[v] = c; trail[tl++] = v;
  int bad = 0;
  for (int i = 0; i < ninc[v]; i++) {
    int e = inc[v][i];
    if (c) n1[e]++; else n0[e]++;
    if (n0[e] == esz[e] || n1[e] == esz[e]) bad = 1;
  }
  return !bad;
}
static void unassign_to(int mark) {
  while (tl > mark) {
    int v = trail[--tl], c = col[v];
    for (int i = 0; i < ninc[v]; i++) { int e = inc[v][i]; if (c) n1[e]--; else n0[e]--; }
    col[v] = -1;
  }
}
static int propagate(int from) { /* process trail entries from index 'from' */
  for (int q = from; q < tl; q++) {
    int v = trail[q];
    for (int i = 0; i < ninc[v]; i++) {
      int e = inc[v][i];
      int forced = -1;
      if (n0[e] == esz[e] - 1 && n1[e] == 0) forced = 1;
      else if (n1[e] == esz[e] - 1 && n0[e] == 0) forced = 0;
      if (forced < 0) continue;
      int u = -1;
      for (int t = 0; t < esz[e]; t++) if (col[ev[e][t]] < 0) { u = ev[e][t]; break; }
      if (u < 0) continue;
      if (!assign(u, forced)) return 0;
    }
  }
  return 1;
}
static int found;
static void dpll(void) {
  nodes++;
  int v = 1; while (v <= n && col[v] >= 0) v++;
  if (v > n) {
    sols++;
    if (!countmode && !found) { found = 1; printf("proper colouring of [%d]: ", n); for (int u = 1; u <= n; u++) putchar('0' + col[u]); putchar('\n'); }
    return;
  }
  for (int c = 0; c < 2; c++) {
    int mark = tl;
    if (assign(v, c) && propagate(mark)) dpll();
    unassign_to(mark);
    if (found && !countmode) return;
  }
}
int main(int argc, char **argv) {
  if (argc < 4) { fprintf(stderr, "usage\n"); return 1; }
  k = atoi(argv[2]); n = atoi(argv[3]);
  build();
  printf("k=%d n=%d edges=%d\n", k, n, ne);
  if (!strcmp(argv[1], "naive")) {
    printf("proper colourings (all 2^n): %lld\n", naive());
    return 0;
  }
  countmode = argc > 4;
  for (int v = 1; v <= n; v++) col[v] = -1;
  tl = 0;
  if (assign(1, 0) && propagate(0)) dpll();
  printf("dpll nodes=%lld solutions(with col1=0)=%lld%s\n", nodes, sols, countmode ? "" : (found ? " (stopped at first)" : " -> NONE: no proper colouring"));
  return 0;
}
