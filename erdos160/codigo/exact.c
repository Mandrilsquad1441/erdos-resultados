/* Exhaustive DFS: longest N such that {1..N} has a K-colouring with every 4-AP
   (a,a+d,a+2d,a+3d), d>=1, receiving >= 3 distinct colours.  Colours are assigned left to
   right; a new colour may only be the smallest unused one (symmetry breaking by relabelling).
   When position x is coloured, every AP whose largest term is x is checked.
   Prints M(K) = deepest prefix length reached, and the number of valid colourings of that length
   (up to relabelling). Usage: exact K LIMIT */
#include <stdio.h>
#include <stdlib.h>
static int K, LIM, c[512], best = 0; static long long cnt[512];
static int ok(int x) { /* x 0-based just coloured */
  for (int d = 1; 3 * d <= x; d++) {
    int a = c[x - 3 * d], b = c[x - 2 * d], e = c[x - d], f = c[x];
    int eq = (a == b) + (a == e) + (a == f) + (b == e) + (b == f) + (e == f);
    if (eq >= 2) return 0;
  }
  return 1;
}
static void dfs(int x, int used) {
  if (x > best) best = x;
  cnt[x]++;
  if (x == LIM) return;
  int lim = used < K ? used + 1 : K;
  for (int col = 0; col < lim; col++) {
    c[x] = col;
    if (ok(x)) dfs(x + 1, col == used ? used + 1 : used);
  }
}
int main(int argc, char **argv) {
  K = atoi(argv[1]); LIM = atoi(argv[2]);
  dfs(0, 0);
  printf("K=%d: longest valid length M=%d (search limit %d); colourings of length M up to relabelling: %lld\n", K, best, LIM, cnt[best]);
  return 0;
}
