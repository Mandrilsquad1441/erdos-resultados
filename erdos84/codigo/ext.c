/* ext.c -- generate graphs on N vertices by adding one vertex z to base graphs
   on N-1 vertices, using the exact identity
     cyc(B+z) = cyc(B) U  U_{u<v in N(z)} ( P_B(u,v) + 2 )
   where P_B(u,v) is the set of lengths (in edges) of simple u-v paths in B.
   Masks: bit l set <=> a simple cycle of length l exists.
   Usage: ext N mode zmaxdeg delvariants known_file[,known2,...] base_file out_file
     mode A: bases are graphs on <= N-1 vertices (padded)
     mode B: bases on <= N-2 vertices; intermediate y added with 2..ymax nbrs (ymax=zmaxdeg)
     mode C: bases on N vertices; each vertex x removed in turn (relabelled), then z re-added
   Output lines: mask N u-v u-v ...  (only masks not in known files and not seen before)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXN 22
static int N;
static uint8_t *seen;            /* indexed by mask >> 3 */
static long long npaths, pathcap = 20000000LL;
static int aborted;
static uint32_t P[MAXN][MAXN];
static uint32_t adjB[MAXN];
static int nB;
static FILE *fout;
static long long nnew = 0, nproc = 0, nskip = 0;

static void dfs(int s, int x, uint32_t vis, int len) {
    if (aborted) return;
    if (++npaths > pathcap) { aborted = 1; return; }
    P[s][x] |= 1u << len;
    uint32_t c = adjB[x] & ~vis;
    while (c) { int y = __builtin_ctz(c); c &= c - 1; dfs(s, y, vis | (1u << y), len + 1); }
}

/* compute P for current adjB on nB vertices; return 0 if aborted */
static int compute_P(void) {
    npaths = 0; aborted = 0;
    for (int s = 0; s < nB; s++) { for (int v = 0; v < nB; v++) P[s][v] = 0; }
    for (int s = 0; s < nB; s++) { dfs(s, s, 1u << s, 0); if (aborted) return 0; }
    return 1;
}

static uint32_t base_mask(void) {
    uint32_t m = 0;
    for (int u = 0; u < nB; u++) {
        uint32_t c = adjB[u] & ~((2u << u) - 1);
        while (c) { int v = __builtin_ctz(c); c &= c - 1; m |= (P[u][v] & ~3u) << 1; }
    }
    return m;
}

static void emit(uint32_t mask, const uint32_t *adj, int nv, uint32_t zn) {
    fprintf(fout, "%u %d", mask, N);
    for (int u = 0; u < nv; u++) {
        uint32_t c = adj[u] & ~((2u << u) - 1);
        while (c) { int v = __builtin_ctz(c); c &= c - 1; fprintf(fout, " %d-%d", u, v); }
    }
    uint32_t c = zn;
    while (c) { int v = __builtin_ctz(c); c &= c - 1; fprintf(fout, " %d-%d", v, N - 1); }
    fputc('\n', fout);
    nnew++;
}

static inline int test_set(uint32_t mask) {
    uint32_t i = mask >> 3;
    if (seen[i]) return 0;
    seen[i] = 1; return 1;
}

static int zmax;
/* process adjB (nB = N-1 vertices): add z with 2..zmax neighbours */
static void process(void) {
    nproc++;
    if (!compute_P()) { nskip++; return; }
    uint32_t m0 = base_mask();
    int n1 = nB;
    static uint32_t Q[MAXN][MAXN];
    for (int u = 0; u < n1; u++) for (int v = 0; v < n1; v++) Q[u][v] = P[u][v] << 2;
    for (int a = 0; a < n1; a++)
        for (int b = a + 1; b < n1; b++) {
            uint32_t mab = m0 | Q[a][b];
            if (test_set(mab)) emit(mab, adjB, n1, (1u << a) | (1u << b));
            if (zmax >= 3)
                for (int c = b + 1; c < n1; c++) {
                    uint32_t mabc = mab | Q[a][c] | Q[b][c];
                    if (test_set(mabc)) emit(mabc, adjB, n1, (1u << a) | (1u << b) | (1u << c));
                    if (zmax >= 4)
                        for (int d = c + 1; d < n1; d++) {
                            uint32_t m4 = mabc | Q[a][d] | Q[b][d] | Q[c][d];
                            if (test_set(m4)) emit(m4, adjB, n1, (1u << a) | (1u << b) | (1u << c) | (1u << d));
                        }
                }
        }
}

static int delvar;
static void process_with_variants(void) {
    process();
    if (!delvar) return;
    uint32_t save[MAXN]; memcpy(save, adjB, sizeof(save));
    for (int u = 0; u < nB; u++) {
        uint32_t c = save[u] & ~((2u << u) - 1);
        while (c) {
            int v = __builtin_ctz(c); c &= c - 1;
            memcpy(adjB, save, sizeof(save));
            adjB[u] &= ~(1u << v); adjB[v] &= ~(1u << u);
            process();
        }
    }
    memcpy(adjB, save, sizeof(save));
}

static int parse_line(char *line, uint32_t *mask, int *nv, uint32_t *adj) {
    char *p = line; char *end;
    memset(adj, 0, sizeof(uint32_t) * MAXN);
    unsigned long m = strtoul(p, &end, 10); if (end == p) return 0; p = end;
    long n = strtol(p, &end, 10); if (end == p) return 0; p = end;
    *mask = (uint32_t)m; *nv = (int)n;
    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\n' || *p == 0) break;
        long u = strtol(p, &end, 10); p = end; if (*p != '-') return 0; p++;
        long v = strtol(p, &end, 10); p = end;
        if (u < 0 || v < 0 || u >= MAXN || v >= MAXN || u == v) return 0;
        adj[u] |= 1u << v; adj[v] |= 1u << u;
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 8) { fprintf(stderr, "usage\n"); return 1; }
    N = atoi(argv[1]); char mode = argv[2][0]; zmax = atoi(argv[3]); delvar = atoi(argv[4]);
    seen = calloc((size_t)1 << (N + 1 - 3 + 1), 1);
    char *kn = strdup(argv[5]); char *tok = strtok(kn, ",");
    static char line[1 << 16];
    long nk = 0;
    while (tok) {
        FILE *f = fopen(tok, "r"); if (!f) { perror(tok); return 1; }
        while (fgets(line, sizeof line, f)) { uint32_t m; int nv; uint32_t a[MAXN]; if (parse_line(line, &m, &nv, a)) { seen[m >> 3] = 1; nk++; } }
        fclose(f); tok = strtok(NULL, ",");
    }
    fprintf(stderr, "known masks loaded: %ld\n", nk);
    FILE *fb = fopen(argv[6], "r"); if (!fb) { perror(argv[6]); return 1; }
    fout = fopen(argv[7], "w");
    long nb = 0;
    while (fgets(line, sizeof line, fb)) {
        uint32_t m; int nv; uint32_t a[MAXN];
        if (!parse_line(line, &m, &nv, a)) continue;
        nb++;
        if (mode == 'A') {
            nB = N - 1; memcpy(adjB, a, sizeof(adjB));
            for (int i = nB; i < MAXN; i++) adjB[i] = 0;
            process_with_variants();
        } else if (mode == 'B') {
            /* base on <= N-2 vertices; y = N-2 */
            int y = N - 2; nB = N - 1;
            for (int s = 0; s < y; s++) for (int t = s + 1; t < y; t++) {
                for (int w = t; w < y; w++) {   /* w==t means degree 2 */
                    if (w > t && zmax < 3) break;
                    memcpy(adjB, a, sizeof(adjB));
                    for (int i = y; i < MAXN; i++) adjB[i] = 0;
                    uint32_t yn = (1u << s) | (1u << t) | (w > t ? (1u << w) : 0);
                    adjB[y] = yn;
                    uint32_t c = yn; while (c) { int v = __builtin_ctz(c); c &= c - 1; adjB[v] |= 1u << y; }
                    process();
                }
            }
        } else if (mode == 'C') {
            for (int x = 0; x < N; x++) {
                /* remove x, relabel vertices > x down by one; result on N-1 vertices */
                uint32_t b[MAXN]; memset(b, 0, sizeof b);
                for (int u = 0; u < N; u++) {
                    if (u == x) continue;
                    int uu = u < x ? u : u - 1;
                    uint32_t c = a[u] & ~(1u << x);
                    while (c) { int v = __builtin_ctz(c); c &= c - 1; int vv = v < x ? v : v - 1; b[uu] |= 1u << vv; }
                }
                nB = N - 1; memcpy(adjB, b, sizeof(adjB));
                process_with_variants();
            }
        }
    }
    fclose(fout);
    fprintf(stderr, "bases %ld processed %lld skipped(cap) %lld new %lld\n", nb, nproc, nskip, nnew);
    return 0;
}
