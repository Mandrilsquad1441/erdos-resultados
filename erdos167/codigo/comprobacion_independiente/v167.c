// Independent verifier for the Erdos #167 (Tuza) circulant certificates.
// Written by the coordinator, without reading circ1.c or verif3.c.
// Input on stdin: lines "n S P k a,b,c ... C j u,v ..." for one fixed n (argv[1]).
// Checks every certificate from the definition of Circ(n,S), checks coverage of
// all nonempty S up to multiplication by units, and for |C| = 2|P| > 0 checks
// that the triangle components are edge-disjoint K4 / K5 blocks.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef uint64_t u64;
static int n, h;
static u64 adj[64];
static int eid[64][64];

static int cd(int x) { x %= n; if (x < 0) x += n; return x < n - x ? x : n - x; }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

static void build(unsigned long S) {
  memset(adj, 0, sizeof adj);
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
      if (i == j) continue;
      int d = cd(i - j);
      if (d >= 1 && d <= h && ((S >> (d - 1)) & 1)) adj[i] |= 1ULL << j;
    }
}
static int isadj(int u, int v) { return u >= 0 && v >= 0 && u < n && v < n && u != v && ((adj[u] >> v) & 1); }

static unsigned long mulS(unsigned long S, int u) {
  unsigned long T = 0;
  for (int d = 1; d <= h; d++) if ((S >> (d - 1)) & 1) { int e = cd((long)u * d % n); T |= 1UL << (e - 1); }
  return T;
}

// union-find over vertices of the "triangle-edge graph" is not enough: we need
// components of triangles under edge sharing. Union-find over edge ids.
static int par[2100];
static int fnd(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
static void uni(int a, int b) { a = fnd(a); b = fnd(b); if (a != b) par[a] = b; }

static int reject(const char *why, unsigned long S, long line) {
  printf("REJECT n=%d S=%lu line=%ld: %s\n", n, S, line, why);
  return 1;
}

int main(int argc, char **argv) {
  n = atoi(argv[1]); h = n / 2;
  if (n < 3 || n > 63) { printf("bad n\n"); return 2; }
  unsigned long NS = 1UL << h;
  unsigned char *seen = calloc(NS, 1), *cov = calloc(NS, 1);
  int units[64], nu = 0;
  for (int u = 1; u < n; u++) if (gcd(u, n) == 1) units[nu++] = u;
  // edge ids
  int m = 0;
  for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { eid[i][j] = eid[j][i] = m++; }

  static char buf[1 << 20];
  long line = 0, ncert = 0, trifree = 0, strict = 0, equal = 0, bad = 0;
  long sumP = 0, sumC = 0;
  while (fgets(buf, sizeof buf, stdin)) {
    line++;
    char *tok[40000]; int nt = 0;
    for (char *p = strtok(buf, " \t\r\n"); p && nt < 40000; p = strtok(NULL, " \t\r\n")) tok[nt++] = p;
    if (nt == 0) continue;
    if (nt < 5 || atoi(tok[0]) != n) { bad += reject("malformed or wrong n", 0, line); continue; }
    unsigned long S = strtoul(tok[1], NULL, 10);
    if (S == 0 || S >= NS) { bad += reject("S out of range", S, line); continue; }
    if (seen[S]) { bad += reject("duplicate S", S, line); continue; }
    seen[S] = 1;
    if (strcmp(tok[2], "P") != 0) { bad += reject("no P (FAIL line?)", S, line); continue; }
    int k = atoi(tok[3]);
    if (4 + k >= nt || strcmp(tok[4 + k], "C") != 0) { bad += reject("bad P count", S, line); continue; }
    int j = atoi(tok[5 + k]);
    if (6 + k + j != nt) { bad += reject("bad C count", S, line); continue; }
    build(S);
    static unsigned char used[2100], inC[2100];
    memset(used, 0, sizeof used); memset(inC, 0, sizeof inC);
    int ok = 1; static int T[3000][3];
    for (int t = 0; t < k && ok; t++) {
      int a, b, c;
      if (sscanf(tok[4 + t], "%d,%d,%d", &a, &b, &c) != 3) { ok = 0; break; }
      if (!isadj(a, b) || !isadj(a, c) || !isadj(b, c)) { ok = 0; break; }
      int e1 = eid[a][b], e2 = eid[a][c], e3 = eid[b][c];
      if (used[e1] || used[e2] || used[e3]) { ok = 0; break; }
      used[e1] = used[e2] = used[e3] = 1;
      T[t][0] = a; T[t][1] = b; T[t][2] = c;
    }
    if (!ok) { bad += reject("packing invalid", S, line); continue; }
    u64 rem[64]; memcpy(rem, adj, sizeof rem);
    for (int t = 0; t < j && ok; t++) {
      int u, v;
      if (sscanf(tok[6 + k + t], "%d,%d", &u, &v) != 2 || !isadj(u, v)) { ok = 0; break; }
      int e = eid[u][v];
      if (inC[e]) { ok = 0; break; }
      inC[e] = 1; rem[u] &= ~(1ULL << v); rem[v] &= ~(1ULL << u);
    }
    if (!ok) { bad += reject("cover has a non-edge or repeat", S, line); continue; }
    // G - C triangle-free?
    for (int u = 0; u < n && ok; u++) { u64 r = rem[u] & ~((2ULL << u) - 1);
      while (r) { int v = __builtin_ctzll(r); r &= r - 1; if (rem[u] & rem[v]) { ok = 0; break; } } }
    if (!ok) { bad += reject("G - C still has a triangle", S, line); continue; }
    if (j > 2 * k) { bad += reject("|C| > 2|P|", S, line); continue; }
    ncert++; sumP += k; sumC += j;
    // does G have any triangle?
    int hastri = 0;
    for (int u = 0; u < n && !hastri; u++) { u64 r = adj[u] & ~((2ULL << u) - 1);
      while (r) { int v = __builtin_ctzll(r); r &= r - 1; if (adj[u] & adj[v]) { hastri = 1; break; } } }
    if (!hastri) { if (k != 0) { bad += reject("triangle-free but P nonempty", S, line); continue; } trifree++; }
    else if (k == 0) { bad += reject("has triangles but empty P", S, line); continue; }
    else if (j < 2 * k) strict++;
    else {
      // equality certificate: check K4/K5 block structure of ALL triangles of G
      for (int e = 0; e < m; e++) par[e] = e;
      static unsigned char intri[2100]; memset(intri, 0, sizeof intri);
      for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (isadj(a, b))
        for (int c = b + 1; c < n; c++) if (isadj(a, c) && isadj(b, c)) {
          uni(eid[a][b], eid[a][c]); uni(eid[a][b], eid[b][c]);
          intri[eid[a][b]] = intri[eid[a][c]] = intri[eid[b][c]] = 1; }
      // per component: vertex set, edge count, triangle count
      static u64 cv[2100]; static int ce[2100], ctr[2100];
      memset(cv, 0, sizeof cv); memset(ce, 0, sizeof ce); memset(ctr, 0, sizeof ctr);
      for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (isadj(a, b) && intri[eid[a][b]]) {
        int r = fnd(eid[a][b]); cv[r] |= (1ULL << a) | (1ULL << b); ce[r]++; }
      for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (isadj(a, b))
        for (int c = b + 1; c < n; c++) if (isadj(a, c) && isadj(b, c)) ctr[fnd(eid[a][b])]++;
      int q4 = 0, q5 = 0, good = 1;
      for (int e = 0; e < m; e++) if (intri[e] && fnd(e) == e) {
        int nv = __builtin_popcountll(cv[e]);
        if (nv == 4 && ce[e] == 6 && ctr[e] == 4) q4++;
        else if (nv == 5 && ce[e] == 10 && ctr[e] == 10) q5++;
        else good = 0;
      }
      if (!good || q4 + 2 * q5 != k) { bad += reject("equality certificate but blocks are not K4/K5", S, line); continue; }
      equal++;
      printf("EQ n=%d S=%lu nu=%d tau=%d K4=%d K5=%d\n", n, S, k, 2 * k, q4, q5);
    }
    for (int i = 0; i < nu; i++) cov[mulS(S, units[i])] = 1;
  }
  long missing = 0, classes = 0;
  for (unsigned long S = 1; S < NS; S++) {
    if (!cov[S]) missing++;
    unsigned long mn = S; for (int i = 0; i < nu; i++) { unsigned long T = mulS(S, units[i]); if (T < mn) mn = T; }
    if (mn == S) classes++;
  }
  printf("%s n=%d lines=%ld certs=%ld classes=%ld trifree=%ld strict=%ld equal=%ld sumP=%ld sumC=%ld missing=%ld rejects=%ld\n",
         (bad == 0 && missing == 0 && ncert == classes) ? "MINE_OK" : "MINE_FAIL", n, line, ncert, classes, trifree, strict, equal, sumP, sumC, missing, bad);
  return 0;
}
