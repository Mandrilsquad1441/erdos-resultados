// For each nontrivial #628 certificate line, decide which published results already
// cover each pair (a,b), a<=b, a+b=k+1. Conservative: anything not ruled out exactly
// is counted as covered. Reuses the exact clique / colouring code of v628.c.
// Output per nontrivial line: n S k w deg alpha claw c4 | per a: a:mask   (+ dc mask for a=2)
// pair mask bits: 1 known pair (2,2)..(3,5); 2 omega>=b (Stiebitz 2.2(iii));
//   4 omega>=a and b<=a+2 (Longbrake-Tariq); 8 some a-clique in < b-1 (a+1)-cliques (Stiebitz 2.2(i));
//   16 budget exceeded in that search (counted as covered); 32 class-level: alpha<=2, claw-free or no induced C4
// dc mask (a=2 only, k>=6 needed otherwise bit 1): 1 k<=5; 2 deg<k+2; 4 deg>n-4; 8 chi(N(0))>k-3;
//   16 alpha(N(0))>deg-k+1; 32 G-N[0] bipartite
#define main v628_main
#include "v628.c"
#undef main
static long nodes; static int found, A_, B_; static const long BUD = 3000000;
static void cl(int r, u64 Cn, u64 P) {           // r = |R| (R contains 0), Cn = common nbhd of R
  if (found || nodes > BUD) return; nodes++;
  if (r == A_) { if (pc(Cn) < B_ - 1) found = 1; return; }
  if (pc(Cn) < B_ - 1) { if (maxclique(adj, Cn) >= A_ - r) found = 1; return; }
  while (P) { int v = lo(P); P &= P - 1; cl(r + 1, Cn & adj[v], P & adj[v]); if (found || nodes > BUD) return; }
}
int main(int argc, char **argv) {
  n = atoi(argv[1]); h = n / 2; FULL = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
  hk = malloc(sizeof(u64) << HB); hv = malloc(1 << HB); hg = calloc(1 << HB, sizeof(unsigned));
  static char buf[1 << 20];
  while (fgets(buf, sizeof buf, stdin)) {
    char *p = strtok(buf, " \t\r\n"); if (!p || atoi(p) != n) continue;
    unsigned long S = strtoul(strtok(NULL, " \t\r\n"), NULL, 10);
    int k = atoi(strtok(NULL, " \t\r\n")), w = atoi(strtok(NULL, " \t\r\n"));
    if (w >= k || k < 3) continue;
    build(S); for (int i = 0; i < n; i++) cadj[i] = ~adj[i] & FULL & ~(1ULL << i);
    u64 N0 = adj[0]; int deg = pc(N0), al = alpha(FULL), aN = alpha(N0), claw = aN <= 2;
    int nb[64], m = 0; u64 q = N0; while (q) { nb[m++] = lo(q); q &= q - 1; }
    int c4 = 0;
    for (int i = 0; i < m && !c4; i++) for (int j = i + 1; j < m; j++) {
      int x = nb[i], z = nb[j]; if ((adj[x] >> z) & 1) continue;
      if (adj[x] & adj[z] & ~N0 & ~1ULL) { c4 = 1; break; } }
    int cls = (al <= 2) || claw || !c4;
    printf("%d %lu %d %d %d %d %d %d |", n, S, k, w, deg, al, claw, c4);
    for (int a = 2; a <= (k + 1) / 2; a++) {
      int b = k + 1 - a, mk = 0;
      if ((a == 2 && b <= 4) || (a == 3 && b <= 5)) mk |= 1;
      if (w >= b) mk |= 2;
      if (w >= a && b <= a + 2) mk |= 4;
      if (w >= a) { A_ = a; B_ = b; found = 0; nodes = 0; cl(1, N0, N0); if (found) mk |= 8; else if (nodes > BUD) mk |= 16; }
      if (cls) mk |= 32;
      printf(" %d:%d", a, mk);
      if (a == 2) { int dm = 0;
        if (k <= 5) dm |= 1;
        if (deg < k + 2) dm |= 2;
        if (deg > n - 4) dm |= 4;
        if (!colorable(N0, k - 3)) dm |= 8;
        if (aN > deg - k + 1) dm |= 16;
        if (colorable(FULL & ~N0 & ~1ULL, 2)) dm |= 32;
        printf("/%d", dm); }
    }
    printf("\n");
  }
  return 0;
}
