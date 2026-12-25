/* Independent checker 2: enumerates 4-APs by their first two terms p<q (0-based),
   and tests "at most one equal pair among the 6 pairs" (equivalent to >= 3 distinct colours).
   Reads colours as base-36 digits or whitespace-separated integers from a file. */
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
int main(int argc, char **argv) {
  for (int f = 1; f < argc; f++) {
    FILE *fp = fopen(argv[f], "r"); if (!fp) { printf("cannot open %s\n", argv[f]); return 1; }
    static int c[100000]; int n = 0, ch, sep = 0; static char buf[1 << 20]; int L = fread(buf, 1, sizeof buf - 1, fp); buf[L] = 0; fclose(fp);
    for (int i = 0; i < L; i++) if (buf[i] == ' ' || buf[i] == ',') sep = 1;
    if (sep) { char *p = buf, *e; for (;;) { long v = strtol(p, &e, 10); if (e == p) { if (!*p) break; p++; continue; } c[n++] = (int)v; p = e; } }
    else for (int i = 0; i < L; i++) { ch = buf[i]; if (isdigit(ch)) c[n++] = ch - '0'; else if (islower(ch)) c[n++] = ch - 'a' + 10; }
    long aps = 0, bad = 0; int maxc = -1;
    for (int i = 0; i < n; i++) if (c[i] > maxc) maxc = c[i];
    int used[64] = {0}; int nu = 0; for (int i = 0; i < n; i++) if (!used[c[i]]) { used[c[i]] = 1; nu++; }
    for (int p = 0; p < n; p++) for (int q = p + 1; q < n; q++) {
      int d = q - p; int r = q + d, s = q + 2 * d; if (s >= n) break;
      int x[4] = {c[p], c[q], c[r], c[s]}, eq = 0;
      for (int u = 0; u < 4; u++) for (int v = u + 1; v < 4; v++) eq += (x[u] == x[v]);
      aps++; if (eq >= 2) { if (bad < 3) printf("  bad AP start=%d d=%d (1-based start %d)\n", p, d, p + 1); bad++; }
    }
    printf("%s: N=%d colours=%d APs=%ld violations=%ld %s\n", argv[f], n, nu, aps, bad, bad ? "FAIL" : "OK");
  }
  return 0;
}
