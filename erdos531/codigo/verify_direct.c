/* verify_direct.c -- independent checker #1 (does not share code with the search).
 * Reads a 0/1 string (character i = colour of i, i = 1..N; whitespace ignored).
 * Enumerates EVERY set a1<a2<...<ak of positive integers with a1+...+ak <= N in
 * ascending lexicographic order (k nested levels), and for each one evaluates
 * all 2^k-1 nonempty subset sums explicitly by bitmask, testing whether they all
 * have the same colour.  Prints the number of eligible sets and of monochromatic ones.
 * Default: no pruning by colour, every eligible set is visited (counts are exact).
 * With a third argument "prune" (needed for k=5): after choosing a_j it tests the sums that
 * contain a_j (a_j + every subset sum of a_1..a_{j-1}, and a_j itself) against the colour of a_1
 * and abandons the prefix at the first mismatch.  This is sound: if FS(prefix) is not
 * monochromatic, no superset is.  In this mode 'tested' counts prefixes of full length k reached.
 * Compile: cc -O2 -o verify_direct verify_direct.c ; run: ./verify_direct k file [prune]
 */
#include <stdio.h>
#include <stdlib.h>
static int k, N;
static unsigned char c[1 << 16];
static int a[8];
static unsigned long long tested, mono;
static int prune;
static void rec(int depth, int prev, int sum) {
  if (depth == k) {
    tested++;
    int first = -1, ok = 1;
    for (int m = 1; m < (1 << k) && ok; m++) {
      int s = 0;
      for (int i = 0; i < k; i++) if (m & (1 << i)) s += a[i];
      if (s < 1 || s > N) { fprintf(stderr, "bad sum\n"); exit(3); }
      if (first < 0) first = c[s]; else if (c[s] != first) ok = 0;
    }
    if (ok) {
      mono++;
      if (mono <= 5) { printf("MONO:"); for (int i = 0; i < k; i++) printf(" %d", a[i]); printf("\n"); }
    }
    return;
  }
  /* remaining elements a[depth..k-1] are all > prev and distinct: the smallest
     possible completion is (prev+1)+(prev+2)+... ; loop while it fits */
  for (int x = prev + 1;; x++) {
    int r = k - depth, minrest = 0;
    for (int i = 0; i < r; i++) minrest += x + i;
    if (sum + minrest > N) break;
    a[depth] = x;
    if (prune) {
      /* sums containing a[depth]: x + (sum over a subset of a[0..depth-1]) */
      int bad = 0;
      for (int m = 0; m < (1 << depth) && !bad; m++) {
        int s = x;
        for (int i = 0; i < depth; i++) if (m & (1 << i)) s += a[i];
        if (c[s] != c[a[0]]) bad = 1;
      }
      if (bad) continue;
    }
    rec(depth + 1, x, sum + x);
  }
}
int main(int argc, char **argv) {
  if (argc != 3 && argc != 4) { fprintf(stderr, "usage: %s k file [prune]\n", argv[0]); return 1; }
  prune = (argc == 4);
  k = atoi(argv[1]);
  FILE *f = fopen(argv[2], "r");
  if (!f) { perror("open"); return 1; }
  int ch; N = 0;
  while ((ch = fgetc(f)) != EOF) {
    if (ch == '0' || ch == '1') c[++N] = (unsigned char)(ch - '0');
    else if (ch != '\n' && ch != '\r' && ch != ' ') { fprintf(stderr, "bad char %d\n", ch); return 1; }
  }
  fclose(f);
  rec(0, 0, 0);
  printf("k=%d N=%d %s=%llu mono=%llu\n", k, N, prune ? "reached" : "tested", tested, mono);
  return mono ? 2 : 0;
}
