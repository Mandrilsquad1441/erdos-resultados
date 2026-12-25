/* Method C: vertex extension + literal K_{r,r} test in G = complement(H).
   Input (stdin): graph6 graphs H' on N-1 vertices.  For each H' and each
   d-subset T of V(H'), form H = H' + v with N(v) = T and test literally
   whether G = complement(H) contains K_{r,r}: search r-sets A with
   |common G-neighbourhood of A| >= r (DFS, cut when the common
   neighbourhood drops below r, since it only shrinks).
   Prints the H (graph6, own writer) whose complement is K_{r,r}-free.
   usage: ext714 r d          (N = (N-1)+1 read from input) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int N, R;
static uint32_t Gm[32];   /* G adjacency (complement of H) */
static int dfsG(int start, int chosen, uint32_t common){
  if (__builtin_popcount(common) < R) return 0;
  if (chosen == R) return 1;
  for (int v = start; v <= N - (R - chosen); v++){
    /* vertices of A must not be in the common neighbourhood of the B side;
       common &~bit(v) keeps A and B disjoint (no loops anyway) */
    if (dfsG(v+1, chosen+1, common & Gm[v] & ~(1u<<v))) return 1;
  }
  return 0;
}
static void write_g6(uint32_t *Hm, int n){
  char out[256]; int p = 0; out[p++] = 63 + n; int acc = 0, k = 0;
  for (int j = 1; j < n; j++) for (int i = 0; i < j; i++){
    acc = (acc << 1) | ((Hm[i] >> j) & 1); k++;
    if (k == 6){ out[p++] = 63 + acc; acc = 0; k = 0; }
  }
  if (k){ acc <<= (6-k); out[p++] = 63 + acc; }
  out[p] = 0; puts(out);
}
int main(int argc, char **argv){
  R = atoi(argv[1]); int d = atoi(argv[2]);
  static char line[1024]; unsigned long long ngraphs = 0, ncand = 0, ngood = 0;
  while (fgets(line, sizeof line, stdin)){
    int len = strlen(line); while (len && (line[len-1]=='\n' || line[len-1]=='\r')) line[--len] = 0;
    if (!len) continue;
    int n1 = line[0] - 63; N = n1 + 1;
    uint32_t Hm[32]; memset(Hm, 0, sizeof Hm);
    int bp = 0;
    for (int j = 1; j < n1; j++) for (int i = 0; i < j; i++){
      int byte = 1 + bp/6, off = 5 - bp%6;
      if (((line[byte]-63) >> off) & 1){ Hm[i] |= 1u<<j; Hm[j] |= 1u<<i; }
      bp++;
    }
    ngraphs++;
    /* all d-subsets T of {0..n1-1} */
    uint32_t T = (d == 0) ? 0 : ((1u<<d) - 1u), lim = (1u<<n1);
    for (;;){
      uint32_t H2[32]; memcpy(H2, Hm, sizeof H2);
      H2[n1] = T; for (int u = 0; u < n1; u++) if (T >> u & 1) H2[u] |= 1u<<n1;
      uint32_t full = (1u<<N) - 1u;
      for (int u = 0; u < N; u++) Gm[u] = full & ~H2[u] & ~(1u<<u);
      ncand++;
      if (!dfsG(0, 0, full)){ ngood++; write_g6(H2, N); }
      if (d == 0) break;
      uint32_t c = T & (0u - T), rr = T + c;
      T = (((rr ^ T) >> 2) / c) | rr;
      if (T >= lim) break;
    }
  }
  fprintf(stderr, "ext714 r=%d d=%d: input graphs %llu, candidates %llu, K_{r,r}-free complements %llu\n", R, d, ngraphs, ncand, ngood);
  return 0;
}
