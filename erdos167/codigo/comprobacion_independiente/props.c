// Per-class properties used to decide which circulants are already covered by
// published theorems. Reuses the exact colouring / clique code of v628.c.
// Input: certificate lines (first two tokens n S, rest ignored), fixed n = argv[1].
// Output per line: n S deg omega alpha col4 mintri maxtri k33 clawfree indc4
#define main v628_main
#include "v628.c"
#undef main
int main(int argc, char **argv) {
  n = atoi(argv[1]); h = n / 2; FULL = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
  hk = malloc(sizeof(u64) << HB); hv = malloc(1 << HB); hg = calloc(1 << HB, sizeof(unsigned));
  static char buf[1 << 20];
  while (fgets(buf, sizeof buf, stdin)) {
    char *p = strtok(buf, " \t\r\n"); if (!p) continue; if (atoi(p) != n) continue;
    p = strtok(NULL, " \t\r\n"); unsigned long S = strtoul(p, NULL, 10);
    build(S);
    for (int i = 0; i < n; i++) cadj[i] = ~adj[i] & FULL & ~(1ULL << i);
    u64 N0 = adj[0]; int deg = pc(N0);
    int w = omega(FULL), al = alpha(FULL);
    int col4 = colorable(FULL, 4);
    int mint = 1 << 30, maxt = 0; u64 q = N0;
    while (q) { int v = lo(q); q &= q - 1; int t = pc(N0 & adj[v]); if (t < mint) mint = t; if (t > maxt) maxt = t; }
    if (deg == 0) mint = 0;
    // K_{3,3} subgraph: triple B in N(0) with >= 3 common neighbours (0 is one of them)
    int k33 = 0; int nb[64], m = 0; q = N0; while (q) { nb[m++] = lo(q); q &= q - 1; }
    for (int i = 0; i < m && !k33; i++) for (int j = i + 1; j < m && !k33; j++) {
      u64 c2 = adj[nb[i]] & adj[nb[j]]; if (pc(c2) < 3) continue;
      for (int l = j + 1; l < m; l++) if (pc(c2 & adj[nb[l]]) >= 3) { k33 = 1; break; } }
    // claw-free: alpha(G[N(0)]) <= 2
    int clawfree = alpha(N0) <= 2;
    // induced C4 through 0: x,z in N(0), x !~ z, y in N(x) & N(z) \ N[0]
    int c4 = 0;
    for (int i = 0; i < m && !c4; i++) for (int j = i + 1; j < m; j++) {
      int x = nb[i], z = nb[j]; if ((adj[x] >> z) & 1) continue;
      if (adj[x] & adj[z] & ~N0 & ~1ULL) { c4 = 1; break; } }
    printf("%d %lu %d %d %d %d %d %d %d %d %d\n", n, S, deg, w, al, col4, mint, maxt, k33, clawfree, c4);
  }
  return 0;
}
