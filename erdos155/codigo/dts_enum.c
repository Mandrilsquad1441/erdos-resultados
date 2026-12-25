/* dts_enum.c -- Program A (W7-09, Erdos #155).
   Enumerates ALL unordered pairs {P,Q} of Golomb rulers with D marks each
   (a (2,D-1) difference triangle set) whose 2*C(D,2) positive differences are
   pairwise distinct and whose scope max(len P, len Q) is <= S.
   Each ruler is stored normalised (first mark 0) and canonical (first gap <
   last gap; for D>=3 the two gaps are distinct differences so this picks one
   of the two mirror images).  P is the ruler of larger length; ties are
   output in both orders and removed later (we keep P >= Q lexicographically).
   For every pair it also computes the least span of an ORDERED placement:
   B,C chosen among the 4 orientation choices and the 2 roles, B starting at 0,
   C translated by the least t>=0 with b_i <= c_i for all i; span =
   max(len B, t + len C).
   Usage: dts_enum D S      prints every pair, then a summary line.          */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
static int D, S;
static int P[16], Q[16];
static long long npairs = 0, nP = 0;
static int bestspan = 1 << 30;
static int ogr[] = {0, 0, 1, 3, 6, 11, 17, 25, 34, 44, 55, 72, 85, 106, 127, 151, 177};
static void mirror(const int *r, int *m) { int L = r[D-1]; for (int i = 0; i < D; i++) m[i] = L - r[D-1-i]; }
static int ordspan(const int *B, const int *C) {
  int t = 0; for (int i = 0; i < D; i++) if (B[i] - C[i] > t) t = B[i] - C[i];
  int s = C[D-1] + t; if (B[D-1] > s) s = B[D-1]; return s;
}
static int lexcmp(const int *a, const int *b) { for (int i = 0; i < D; i++) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1; return 0; }
static void report(void) {
  if (P[D-1] == Q[D-1] && lexcmp(P, Q) < 0) return;      /* tie: keep one order */
  int Pm[16], Qm[16]; mirror(P, Pm); mirror(Q, Qm);
  const int *Ps[2] = {P, Pm}, *Qs[2] = {Q, Qm};
  int best = 1 << 30;
  for (int a = 0; a < 2; a++) for (int b = 0; b < 2; b++) {
    int s1 = ordspan(Ps[a], Qs[b]), s2 = ordspan(Qs[b], Ps[a]);
    if (s1 < best) best = s1; if (s2 < best) best = s2;
  }
  if (best < bestspan) bestspan = best;
  npairs++;
  printf("PAIR scope=%d ordspan=%d P=", P[D-1], best);
  for (int i = 0; i < D; i++) printf("%d%c", P[i], i < D-1 ? ',' : ' ');
  printf("Q=");
  for (int i = 0; i < D; i++) printf("%d%c", Q[i], i < D-1 ? ',' : '\n');
}
/* place marks of ruler Q: j = index of next mark, last = position of mark j-1 */
static void dfsQ(int j, int last, u128 left, u128 dist, int Lmax) {
  if (j == D) { if (Q[1] - Q[0] < Q[D-1] - Q[D-2]) report(); return; }
  int maxq = Lmax - ogr[D - j];          /* marks j..D-1 span >= ogr[D-j] */
  for (int q = last + 1; q <= maxq; q++) {
    u128 nd = left << (q - last);
    if (nd & dist) continue;
    Q[j] = q;
    dfsQ(j + 1, q, nd | 1, dist | nd, Lmax);
  }
}
static void dfsP(int j, int last, u128 left, u128 dist) {
  if (j == D) {
    if (P[1] - P[0] >= P[D-1] - P[D-2]) return;
    nP++;
    Q[0] = 0;
    dfsQ(1, 0, (u128)1, dist, P[D-1]);
    return;
  }
  int maxq = S - ogr[D - j];
  for (int q = last + 1; q <= maxq; q++) {
    u128 nd = left << (q - last);
    if (nd & dist) continue;
    P[j] = q;
    dfsP(j + 1, q, nd | 1, dist | nd);
  }
}
int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: %s D S\n", argv[0]); return 1; }
  D = atoi(argv[1]); S = atoi(argv[2]);
  if (D < 3 || D > 15 || S > 126) { fprintf(stderr, "range\n"); return 1; }
  P[0] = 0;
  dfsP(1, 0, (u128)1, (u128)0);
  printf("SUMMARY D=%d S=%d rulersP=%lld pairs=%lld min_ordered_span=%d\n", D, S, nP, npairs, npairs ? bestspan : -1);
  return 0;
}
