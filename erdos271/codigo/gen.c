/* gen.c - Stanley sequence S(0,n) generator, segmented forward marking.
   Usage: gen n K Wlog out.bin [in.bin]
   With in.bin (a certified prefix a_0..a_K0, same n), generation resumes after a_K0.
   Computes a_0=0, a_1=n, a_2,...,a_K (strictly increasing, greedy, no 3-term AP).
   Writes K+1 little-endian uint64 values.
   Method: integers are processed in windows [L, L+W). Every accepted term y keeps a
   pointer p[y] into the list of earlier terms; the forbidden endpoints 2y - x for
   x = T[p], T[p-1], ... are increasing, and are marked window by window. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

int main(int argc, char **argv) {
  if (argc < 5) { fprintf(stderr, "usage: gen n K Wlog out.bin\n"); return 1; }
  int64_t n = atoll(argv[1]);
  int64_t K = atoll(argv[2]);
  int Wlog = atoi(argv[3]);
  int64_t W = (int64_t)1 << Wlog;
  int64_t *T = malloc((K + 1) * sizeof(int64_t));
  int32_t *P = malloc((K + 1) * sizeof(int32_t));
  uint64_t *bm = malloc((W >> 6) * sizeof(uint64_t));
  if (!T || !P || !bm) { fprintf(stderr, "alloc fail\n"); return 1; }
  int64_t cnt = 0, lo = 0, L = 0;
  uint64_t marks = 0;
  clock_t t0 = clock();
  if (argc > 5) {               /* resume from a prefix */
    FILE *g = fopen(argv[5], "rb");
    if (!g) { perror("in"); return 1; }
    unsigned char b[8];
    while (cnt <= K && fread(b, 1, 8, g) == 8) { uint64_t v = 0; for (int k = 7; k >= 0; k--) v = (v << 8) | b[k]; T[cnt++] = (int64_t)v; }
    fclose(g);
    if (cnt < 3 || T[1] != n) { fprintf(stderr, "bad prefix\n"); return 1; }
    L = T[cnt - 1] + 1;         /* every integer <= a_K0 is decided; endpoints >= L remain */
    for (int64_t j = 0; j < cnt; j++) {
      int64_t v = 2 * T[j] - L; /* x must satisfy T[p] <= v, i.e. endpoint 2T[j]-T[p] >= L */
      int64_t lo2 = 0, hi2 = j;  /* count p in [0,j) with T[p] <= v */
      while (lo2 < hi2) { int64_t mid = (lo2 + hi2) / 2; if (T[mid] <= v) lo2 = mid + 1; else hi2 = mid; }
      P[j] = (int32_t)(lo2 - 1);
    }
    while (lo < cnt && P[lo] < 0) lo++;
    fprintf(stderr, "resumed with %lld terms, L=%lld, lo=%lld\n", (long long)cnt, (long long)L, (long long)lo);
  }
  while (cnt <= K) {
    int64_t LW = L + W;
    memset(bm, 0, (W >> 6) * sizeof(uint64_t));
    /* marks from terms accepted in previous windows */
    for (int64_t j = lo; j < cnt; j++) {
      int64_t y2 = 2 * T[j];
      int64_t p = P[j];
      int64_t thr = y2 - LW; /* need T[p] > thr  <=>  y2 - T[p] < LW */
      while (p >= 0 && T[p] > thr) {
        uint64_t pos = (uint64_t)(y2 - T[p] - L);
        bm[pos >> 6] |= 1ULL << (pos & 63);
        p--; marks++;
      }
      P[j] = (int32_t)p;
    }
    while (lo < cnt && P[lo] < 0) lo++;
    /* scan the window */
    int64_t c;
    if (L == 0) {
      /* seeds 0 and n (assumes n < W) */
      T[0] = 0; P[0] = -1; cnt = 1;
      T[1] = n; P[1] = 0; cnt = 2;
      { int64_t y2 = 2 * n; int64_t p = 0;
        while (p >= 0 && y2 - T[p] < LW) { uint64_t pos = y2 - T[p]; bm[pos>>6] |= 1ULL<<(pos&63); p--; marks++; }
        P[1] = (int32_t)p; }
      c = n + 1;
    } else c = L;
    while (c < LW && cnt <= K) {
      uint64_t off = (uint64_t)(c - L);
      uint64_t w = ~bm[off >> 6] & (~0ULL << (off & 63));
      if (!w) { c = L + (int64_t)(((off >> 6) + 1) << 6); continue; }
      c = L + (int64_t)((off & ~63ULL) + __builtin_ctzll(w));
      /* accept c */
      T[cnt] = c;
      int64_t y2 = 2 * c, p = cnt - 1, thr = y2 - LW;
      while (p >= 0 && T[p] > thr) {
        uint64_t pos = (uint64_t)(y2 - T[p] - L);
        bm[pos >> 6] |= 1ULL << (pos & 63);
        p--; marks++;
      }
      P[cnt] = (int32_t)p;
      cnt++;
      c++;
    }
    L = LW;
    if ((L / W) % 64 == 0) {
      fprintf(stderr, "L=%lld cnt=%lld lo=%lld marks=%llu t=%.1fs\n", (long long)L, (long long)cnt, (long long)lo,
              (unsigned long long)marks, (double)(clock() - t0) / CLOCKS_PER_SEC);
    }
  }
  FILE *f = fopen(argv[4], "wb");
  for (int64_t i = 0; i <= K; i++) { uint64_t v = (uint64_t)T[i]; unsigned char b[8]; for (int k = 0; k < 8; k++) b[k] = (v >> (8 * k)) & 255; fwrite(b, 1, 8, f); }
  fclose(f);
  fprintf(stderr, "done K=%lld a_K=%lld marks=%llu cpu=%.1fs\n", (long long)K, (long long)T[K], (unsigned long long)marks,
          (double)(clock() - t0) / CLOCKS_PER_SEC);
  printf("%lld\n", (long long)T[K]);
  return 0;
}
