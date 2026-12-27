// Stronger novelty filter for Erdos #19 (coordinator): "piece by piece" colouring in the style of Colbourn & Colbourn
// (1982), with exact chromatic numbers. Also discounted, to be safe: classes with at most 2n lines (an exact case of the
// preprint in zxcipo753/cube-root-list-erdos-faber-lovasz needs m-n disjoint pairs among m lines, so m <= 2n).
// Piece by piece, with exact chromatic numbers. A class is counted as settled by that argument if
//   (number of short orbits) + sum over full orbits of chi(Cay(Z_n, B-B\{0}))  <=  n,
// since each short orbit (disjoint cosets) takes one colour and each full orbit can be coloured on its own palette.
// chi of each circulant is computed exactly with the colouring routines of v628.c (memoised by connection set).
#define main v628_main
#include "v628.c"
#undef main
static u64 ALLn;
static u64 rotn(u64 m, int t) { t %= n; if (!t) return m; return ((m << t) | (m >> (n - t))) & ALLn; }
static int gcd2(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static unsigned char *memo;
static int chi_of(unsigned long S) {
  if (memo[S]) return memo[S];
  build(S); for (int i = 0; i < n; i++) cadj[i] = ~adj[i] & FULL & ~(1ULL << i);
  int c = omega(FULL); while (!colorable(FULL, c)) c++;
  memo[S] = (unsigned char)c; return c;
}
static int inr(int n, int m) {
  static const int R[19][3][2] = { [13] = {{13,32},{55,78},{0,-1}}, [14] = {{14,28},{70,91},{0,-1}}, [15] = {{15,29},{84,105},{0,-1}},
    [16] = {{16,30},{99,99},{101,120}}, [17] = {{17,30},{117,136},{0,-1}}, [18] = {{18,31},{134,153},{0,-1}} };
  if (n < 13 || n > 18) return 0; for (int i = 0; i < 3; i++) if (m >= R[n][i][0] && m <= R[n][i][1]) return 1; return 0; }
int main(int argc, char **argv) {
  n = atoi(argv[1]); h = n / 2; FULL = ALLn = (1ULL << n) - 1;
  hk = malloc(sizeof(u64) << HB); hv = malloc(1 << HB); hg = calloc(1 << HB, sizeof(unsigned));
  memo = calloc(1UL << h, 1);
  static char buf[1 << 20]; long tot = 0, cU = 0, cP = 0, cS = 0, cK = 0, cany = 0, cPonly = 0, nchi = 0, cM = 0;
  while (fgets(buf, sizeof buf, stdin)) {
    char *p1 = strchr(buf, ';'); if (!p1) continue; char *p2 = strchr(p1 + 1, ';'); *p2 = 0; tot++;
    int ksz0 = -1, unif = 1, onlysub = 1, m = 0, colours = 0; char *s = p1 + 1;
    while (*s) { while (*s == ' ') s++; if (!*s) break;
      u64 B = 0; int k = 0, el[64];
      for (;;) { char *e; long x = strtol(s, &e, 10); B |= 1ULL << x; el[k++] = (int)x; s = e; if (*s == ',') { s++; continue; } if (*s == 's') s++; break; }
      int per = n; for (int t = 1; t < n; t++) if (rotn(B, t) == B) { per = t; break; }
      m += per;
      if (ksz0 < 0) ksz0 = k; else if (k != ksz0) unif = 0;
      if (per < n) { colours += 1; continue; }
      if (k >= 3) onlysub = 0;
      unsigned long S = 0;
      for (int i = 0; i < k; i++) for (int j = 0; j < k; j++) if (i != j) { int d = (el[i] - el[j] + n) % n; if (d <= h) S |= 1UL << (d - 1); }
      if (!memo[S]) nchi++;
      colours += chi_of(S);
    }
    int U = unif, P = colours <= n, Sf = onlysub, K = inr(n, m), Mf = m <= 2 * n;
    cU += U; cP += P; cS += Sf; cK += K; cany += (U || P || Sf || K || Mf); cM += Mf; cPonly += (P && !U && !Sf && !K);
  }
  printf("n=%d classes=%ld uniform=%ld piecewise=%ld piecewise_only=%ld subgroups_2lines=%ld kps=%ld at_most_2n_lines=%ld discounted=%ld remaining=%ld distinct_circulants=%ld\n",
         n, tot, cU, cP, cPonly, cS, cK, cM, cany, tot - cany, nchi);
  (void)gcd2;
}
