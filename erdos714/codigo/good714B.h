/* Method B (independent of method A): H on k vertices is good for (r, h=k-2r)
   iff every r-set A satisfies |N[A]| >= r+h+1, where N[A] = A u N(A).
   (If |N[A]| <= r+h, then B can be chosen among the >= r vertices outside N[A]
   and S = the rest; conversely e(A,B)=0 means B is outside N[A].)
   Depth-first search over r-sets A in increasing vertex order, keeping
   C = N[A]; a branch is cut when |C| > r+h, because C only grows. 
   Adjacency: plain 0/1 matrix, built by the caller. */
#include <stdint.h>
typedef struct { int k, r, lim; uint64_t nb[64]; } ctxB;  /* nb[v] = closed nbhd as bitmask */
static int dfsB(const ctxB *c, int start, int chosen, uint64_t C){
  if (__builtin_popcountll(C) > c->lim) return 0;      /* cannot reach |N[A]| <= r+h */
  if (chosen == c->r) return 1;                          /* found bad A */
  for (int v = start; v <= c->k - (c->r - chosen); v++){
    if (dfsB(c, v+1, chosen+1, C | c->nb[v])) return 1;
  }
  return 0;
}
/* adjm: k x k 0/1 matrix (row-major, stride 64) */
static int goodB(const unsigned char adjm[][64], int k, int r){
  int h = k - 2*r;
  if (h < 0) return 1;
  ctxB c; c.k = k; c.r = r; c.lim = r + h;
  for (int v = 0; v < k; v++){
    uint64_t m = 1ull << v;
    for (int u = 0; u < k; u++) if (adjm[v][u]) m |= 1ull << u;
    c.nb[v] = m;
  }
  return !dfsB(&c, 0, 0, 0);
}
