/* ver159.c: rebuilds every witness for Erdos #159 from scratch and checks it.
   ER_q: points of PG(2,q) in the order (1,x,y) [index x*q+y], (0,1,y) [q*q+y], (0,0,1) [q*q+q];
   x ~ y iff x != y and x.y = 0.  GF(11) = Z/11Z.  GF(9) = GF(3)[t]/(t^2+1); element a+3b means a+b*t.
   Row: delete the listed points, renumber the rest in increasing order, add k disjoint triangles.
   Checks: no two vertices have 2 common neighbours (no C4), and alpha computed exactly
   (branch and bound, bound = greedy partition of the candidates into cliques).
   cc -O2 -o ver159 ver159.c && ./ver159 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#define MX 192
#define W 3
typedef struct { uint64_t w[W]; } S;
static int q, n, best; static S adj[MX];
static int fadd(int a, int b) { return q == 11 ? (a + b) % 11 : (a % 3 + b % 3) % 3 + 3 * ((a / 3 + b / 3) % 3); }
static int fmul(int a, int b) {
  if (q == 11) return a * b % 11;
  int a0 = a % 3, a1 = a / 3, b0 = b % 3, b1 = b / 3;      /* t^2 = -1 = 2 */
  return (a0 * b0 + 2 * a1 * b1) % 3 + 3 * ((a0 * b1 + a1 * b0) % 3);
}
static void put(S *s, int v) { s->w[v >> 6] |= 1ull << (v & 63); }
static void del(S *s, int v) { s->w[v >> 6] &= ~(1ull << (v & 63)); }
static int low(const S *s) { for (int i = 0; i < W; i++) if (s->w[i]) return 64 * i + __builtin_ctzll(s->w[i]); return -1; }
static int pc(const S *s) { int c = 0; for (int i = 0; i < W; i++) c += __builtin_popcountll(s->w[i]); return c; }
static void build(int qq, const int *dl, int nd, int k3) {
  q = qq; int N = q * q + q + 1, P[MX][3], id[MX], gone[MX] = {0};
  for (int x = 0; x < q; x++) for (int y = 0; y < q; y++) { P[x*q+y][0] = 1; P[x*q+y][1] = x; P[x*q+y][2] = y; }
  for (int y = 0; y < q; y++) { P[q*q+y][0] = 0; P[q*q+y][1] = 1; P[q*q+y][2] = y; }
  P[q*q+q][0] = 0; P[q*q+q][1] = 0; P[q*q+q][2] = 1;
  for (int i = 0; i < nd; i++) gone[dl[i]] = 1;
  n = 0; for (int i = 0; i < N; i++) id[i] = gone[i] ? -1 : n++;
  memset(adj, 0, sizeof adj);
  for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) if (id[i] >= 0 && id[j] >= 0) {
    int d = fadd(fadd(fmul(P[i][0], P[j][0]), fmul(P[i][1], P[j][1])), fmul(P[i][2], P[j][2]));
    if (d == 0) { put(&adj[id[i]], id[j]); put(&adj[id[j]], id[i]); } }
  for (int t = 0; t < k3; t++, n += 3) for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) if (a != b) put(&adj[n+a], n+b);
}
static void expand(S C, int sz) {
  int ord[MX], col[MX], k = 0, c = 0; S R = C;
  while (low(&R) >= 0) { c++; S Q = R; int v;
    while ((v = low(&Q)) >= 0) { del(&R, v); del(&Q, v); for (int i = 0; i < W; i++) Q.w[i] &= adj[v].w[i]; ord[k] = v; col[k++] = c; } }
  for (int i = k - 1; i >= 0; i--) {
    if (sz + col[i] <= best) return;
    int v = ord[i]; S C2 = C; del(&C2, v); for (int j = 0; j < W; j++) C2.w[j] &= ~adj[v].w[j];
    if (low(&C2) < 0) { if (sz + 1 > best) best = sz + 1; } else expand(C2, sz + 1);
    del(&C, v);
  }
}
static const int D19[] = {0,1,2,9,10,11,18,19,20,81,82,83,90};
static const int D20[] = {2,3,6,10,19,27,54,81,84};
static const int D21[] = {3,6,10};
static const int D24[] = {2,4,6,12,19,23,29,30,31,42,43,44,46,52,54,55,60,70,72,74,84,89,91,92,93,95,96,97,102,103,108,112,118,120,125,131};
static const int D25[] = {2,4,6,19,23,29,30,31,42,43,44,46,54,55,70,72,74,84,91,92,93,95,96,97,102,118,120,125,131};
static const int D26[] = {4,6,19,23,29,30,31,42,43,46,55,70,72,74,84,91,93,95,97,102,118,120};
static const int D27[] = {6,19,23,29,30,31,42,46,55,70,93,95,97,102,118,120};
static const int D28[] = {6,19,31,42,70,95,102,120};
static const int D29[] = {19};
static const int D22b[] = {3};
struct row { int m, q; const int *d; int nd, k3; } rows[] = {
  {19,9,D19,13,0}, {20,9,D20,9,0}, {21,9,D21,3,0}, {22,9,D21,3,1}, {23,9,D21,3,2},
  {24,11,D24,36,0}, {25,11,D25,29,0}, {26,11,D26,22,0}, {27,11,D27,16,0}, {28,11,D28,8,0},
  {29,11,D29,1,0}, {30,11,D29,1,1}, {22,9,D22b,1,0}, {23,9,D21,0,0}, {30,11,D29,0,0} };
int main(void) {
  int bad = 0;
  for (unsigned r = 0; r < sizeof rows / sizeof rows[0]; r++) {
    build(rows[r].q, rows[r].d, rows[r].nd, rows[r].k3);
    int c4 = 0, e = 0;
    for (int u = 0; u < n; u++) { e += pc(&adj[u]);
      for (int v = u + 1; v < n; v++) { S x; for (int i = 0; i < W; i++) x.w[i] = adj[u].w[i] & adj[v].w[i]; if (pc(&x) > 1) c4 = 1; } }
    S A; memset(&A, 0, sizeof A); for (int v = 0; v < n; v++) put(&A, v);
    best = 0; expand(A, 0);
    int ok = !c4 && best == rows[r].m - 1; bad += !ok;
    printf("m=%d ER_%d minus %d points + %d triangle(s): N=%d edges=%d C4-free=%s alpha=%d -> R(C4,K%d) >= %d %s\n",
      rows[r].m, rows[r].q, rows[r].nd, rows[r].k3, n, e / 2, c4 ? "NO" : "yes", best, rows[r].m, n + 1, ok ? "OK" : "FAIL");
  }
  return bad != 0;
}
