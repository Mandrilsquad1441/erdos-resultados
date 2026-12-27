// Coordinator's independent certificate checker for Erdos #19 (cyclic linear spaces on Z_n).
// Reads lines "n;B1 B2 ...;E:s1,..." or "n;...;G:colours" (format of efl_cyc.c) on stdin.
// For each certificate: builds all lines (translates of each block until it repeats), checks that
// every pair of points lies in exactly one line, that the 's' flag matches a short orbit, that colours
// are < n and no point sees a colour twice. It computes a canonical form of the space (minimum over
// units u of the sorted list of u*L for the lines L through 0, which determine a cyclic space) and the
// stabiliser size; at the end it checks that canonical forms are pairwise distinct and prints the
// sum over certificates of phi(n)/|stab| (= number of distinct cyclic spaces covered).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n; static u64 ALL;
static u64 shift(u64 m, int t) { t %= n; if (!t) return m; return ((m << t) | (m >> (n - t))) & ALL; }
static u64 mul(u64 m, int u) { u64 r = 0; while (m) { int x = __builtin_ctzll(m); m &= m - 1; r |= 1ULL << ((long)u * x % n); } return r; }
static int cmpu(const void *a, const void *b) { u64 x = *(const u64 *)a, y = *(const u64 *)b; return x < y ? -1 : x > y; }
typedef struct { u64 h1, h2; } H;
static int cmph(const void *a, const void *b) { const H *x = a, *y = b; if (x->h1 != y->h1) return x->h1 < y->h1 ? -1 : 1; if (x->h2 != y->h2) return x->h2 < y->h2 ? -1 : 1; return 0; }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
int main(int argc, char **argv) {
  n = atoi(argv[1]); ALL = (1ULL << n) - 1;
  int units[64], nu = 0; for (int u = 1; u < n; u++) if (gcd(u, n) == 1) units[nu++] = u;
  size_t cap = 1 << 20, nh = 0; H *hs = malloc(cap * sizeof(H));
  static char buf[1 << 20];
  long lines = 0, bad = 0, nE = 0, nG = 0; unsigned long long covered = 0;
  static u64 L[4096]; static int col[4096];
  while (fgets(buf, sizeof buf, stdin)) {
    size_t len = strlen(buf); while (len && (buf[len-1] == '\n' || buf[len-1] == '\r')) buf[--len] = 0;
    if (!len) continue; lines++;
    char *p1 = strchr(buf, ';'); char *p2 = p1 ? strchr(p1 + 1, ';') : 0;
    if (!p1 || !p2 || atoi(buf) != n) { printf("REJECT line %ld malformed\n", lines); bad++; continue; }
    *p2 = 0; char *cs = p2 + 1;
    // blocks
    int nl = 0, nb = 0, ok = 1; int bstart[512], blen[512]; u64 B[512];
    char *s = p1 + 1;
    while (*s && ok) {
      while (*s == ' ') s++; if (!*s) break;
      u64 m = 0; int cnt = 0, sh = 0;
      for (;;) { char *e; long x = strtol(s, &e, 10); if (e == s || x < 0 || x >= n) { ok = 0; break; }
        if (m >> x & 1) { ok = 0; break; } m |= 1ULL << x; cnt++; s = e;
        if (*s == ',') { s++; continue; } if (*s == 's') { sh = 1; s++; } break; }
      if (!ok) break;
      if (cnt < 2) { ok = 0; break; }
      int per = 0; for (int t = 1; t <= n; t++) if (shift(m, t) == m) { per = t; break; }
      if ((per < n) != sh) { ok = 0; break; }
      bstart[nb] = nl; blen[nb] = per; B[nb] = m; nb++;
      for (int t = 0; t < per; t++) { if (nl >= 4096) { ok = 0; break; } L[nl++] = shift(m, t); }
      if (*s && *s != ' ') { ok = 0; break; }
    }
    if (!ok) { printf("REJECT line %ld bad blocks\n", lines); bad++; continue; }
    // linear space: each pair exactly once
    u64 cov[64]; memset(cov, 0, sizeof cov);
    for (int i = 0; i < nl && ok; i++) { u64 T = L[i]; while (T) { int x = __builtin_ctzll(T); T &= T - 1;
        u64 o = L[i] & ~(1ULL << x); if (cov[x] & o) { ok = 0; break; } cov[x] |= o; } }
    for (int x = 0; x < n && ok; x++) if (cov[x] != (ALL & ~(1ULL << x))) ok = 0;
    if (!ok) { printf("REJECT line %ld not a linear space\n", lines); bad++; continue; }
    // colours
    if (cs[0] == 'E' && cs[1] == ':') { nE++; char *q = cs + 2;
      for (int b = 0; b < nb && ok; b++) { char *e; long sv = strtol(q, &e, 10); if (e == q) { ok = 0; break; } q = e; if (*q == ',') q++;
        for (int t = 0; t < blen[b]; t++) col[bstart[b] + t] = (int)((t + sv) % n); }
      if (*q) ok = 0;
    } else if (cs[0] == 'G' && cs[1] == ':') { nG++; char *q = cs + 2; if ((int)strlen(q) != nl) ok = 0;
      for (int i = 0; i < nl && ok; i++) col[i] = q[i] - 48;
    } else ok = 0;
    if (!ok) { printf("REJECT line %ld colour field\n", lines); bad++; continue; }
    u64 used[64]; memset(used, 0, sizeof used);
    for (int i = 0; i < nl && ok; i++) { if (col[i] < 0 || col[i] >= n) { ok = 0; break; }
      u64 T = L[i]; while (T) { int x = __builtin_ctzll(T); T &= T - 1; if (used[x] >> col[i] & 1) { ok = 0; break; } used[x] |= 1ULL << col[i]; } }
    if (!ok) { printf("REJECT line %ld colouring\n", lines); bad++; continue; }
    // canonical form from the star of 0
    u64 st[64], cur[64], best[64]; int ns = 0;
    for (int i = 0; i < nl; i++) if (L[i] & 1) st[ns++] = L[i];
    int stab = 0, first = 1;
    u64 id[64]; memcpy(id, st, ns * 8); qsort(id, ns, 8, cmpu);
    for (int k = 0; k < nu; k++) { for (int i = 0; i < ns; i++) cur[i] = mul(st[i], units[k]); qsort(cur, ns, 8, cmpu);
      if (!memcmp(cur, id, ns * 8)) stab++;
      if (first || memcmp(cur, best, ns * 8) < 0) { memcpy(best, cur, ns * 8); first = 0; } }
    if (nu % stab) { printf("REJECT line %ld stabiliser\n", lines); bad++; continue; }
    covered += nu / stab;
    u64 h1 = 1469598103934665603ULL, h2 = 0x6a09e667f3bcc909ULL;
    for (int i = 0; i < ns; i++) { h1 = (h1 ^ best[i]) * 1099511628211ULL; h1 ^= h1 >> 29; h2 = (h2 + best[i] * 0x9E3779B97F4A7C15ULL); h2 = (h2 << 17 | h2 >> 47) * 0xBF58476D1CE4E5B9ULL; }
    h2 ^= (u64)ns;
    if (nh == cap) { cap *= 2; hs = realloc(hs, cap * sizeof(H)); }
    hs[nh].h1 = h1; hs[nh].h2 = h2; nh++;
  }
  qsort(hs, nh, sizeof(H), cmph);
  long dup = 0; for (size_t i = 1; i < nh; i++) if (!cmph(&hs[i], &hs[i - 1])) dup++;
  printf("%s n=%d certs=%ld equivariant=%ld general=%ld rejects=%ld duplicate_classes=%ld spaces_covered=%llu\n",
         (bad || dup) ? "V19_FAIL" : "V19_OK", n, lines, nE, nG, bad, dup, covered);
  return 0;
}
