/* verify.c - independent certificate check for a Stanley sequence S(0,n) prefix.
   Usage: verify file.bin [Wlog] [S]
   With S > 0, conditions (1),(2) are checked only for integers c in [S, a_K] (all pairs are used);
   two runs with S = 0 on a prefix ending at a_K0 and S = a_K0 + 1 on the full file cover [0, a_K].
   Reads a_0..a_K (little-endian uint64). Checks:
     (0) a_0 = 0 < a_1 = n < a_2 < ... < a_K;
     (1) no a_m (m>=2) equals 2a_j - a_i with i < j   (no 3-term AP inside the prefix);
     (2) every integer c with n < c <= a_K that is not a term equals 2a_j - a_i for some i < j.
   (1)+(2) imply, by induction on c, that the file is exactly the greedy prefix.
   Loop order differs from the generator: the OUTER loop runs over the smaller element x = a_i,
   with a per-x pointer to the next larger element y; endpoints 2y - x are marked in a
   32-bit-word bitmap, window by window. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

int main(int argc, char **argv) {
  if (argc < 2) { fprintf(stderr, "usage: verify file.bin [Wlog]\n"); return 2; }
  int Wlog = argc > 2 ? atoi(argv[2]) : 24;
  uint64_t S0 = argc > 3 ? strtoull(argv[3], 0, 10) : 0;
  FILE *f = fopen(argv[1], "rb");
  if (!f) { perror("open"); return 2; }
  fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
  long N = sz / 8;            /* number of terms = K+1 */
  uint64_t *A = malloc(N * sizeof(uint64_t));
  unsigned char buf[8];
  for (long i = 0; i < N; i++) {
    if (fread(buf, 1, 8, f) != 8) { fprintf(stderr, "short read\n"); return 2; }
    uint64_t v = 0; for (int k = 7; k >= 0; k--) v = (v << 8) | buf[k];
    A[i] = v;
  }
  fclose(f);
  if (N < 2 || A[0] != 0 || A[1] == 0) { printf("FAIL seeds\n"); return 1; }
  for (long i = 1; i < N; i++) if (A[i] <= A[i - 1]) { printf("FAIL not increasing at %ld\n", i); return 1; }
  uint64_t n = A[1], M = A[N - 1];
  uint64_t W = 1ULL << Wlog;
  uint32_t *cov = malloc((W / 32) * sizeof(uint32_t));
  uint32_t *tb = malloc((W / 32) * sizeof(uint32_t));
  long *nxt = malloc(N * sizeof(long));     /* for x = A[i]: index of next y to use */
  long *act = malloc(N * sizeof(long));     /* active x indices */
  long nact = 0, nextin = 0;                /* x indices < nextin have been put in act */
  for (long i = 0; i < N; i++) {
    nxt[i] = i + 1;
    if (S0 > 0) {  /* first y with 2y - x >= S0, i.e. y >= ceil((S0 + x)/2) */
      uint64_t need = (S0 + A[i] + 1) / 2; long lo2 = i + 1, hi2 = N;
      while (lo2 < hi2) { long mid = (lo2 + hi2) / 2; if (A[mid] < need) lo2 = mid + 1; else hi2 = mid; }
      nxt[i] = lo2;
    }
  }
  uint64_t pairs = 0, bad1 = 0, bad2 = 0, terms_seen = 0;
  long tpos = 0;  /* pointer into A for membership scan */
  while (tpos < N && A[tpos] < S0) tpos++;
  long tstart = tpos;
  clock_t t0 = clock();
  for (uint64_t L = S0; L <= M; L += W) {
    uint64_t R = L + W;  /* window [L, R) */
    memset(cov, 0, (W / 32) * sizeof(uint32_t));
    /* admit new x's: every x < R can have endpoints in this or later windows */
    while (nextin < N - 1 && A[nextin] < R) act[nact++] = nextin++;
    long w2 = 0;
    for (long t = 0; t < nact; t++) {
      long i = act[t];
      uint64_t x = A[i];
      long q = nxt[i];
      int done = 0;
      while (q < N) {
        uint64_t e = 2 * A[q] - x;     /* endpoint, increasing in q */
        if (e >= R) break;
        if (e > M) { done = 1; break; }
        uint64_t o = e - L;
        cov[o >> 5] |= 1u << (o & 31);
        pairs++; q++;
      }
      if (q >= N) done = 1;
      else if (2 * A[q] - x > M) done = 1;
      nxt[i] = q;
      if (!done) act[w2++] = i;
    }
    nact = w2;
    /* compare window with the term list, 32 bits at a time */
    uint64_t top = R - 1 < M ? R - 1 : M;      /* last integer of this window that is checked */
    memset(tb, 0, (W / 32) * sizeof(uint32_t));
    while (tpos < N && A[tpos] <= top) { uint64_t o = A[tpos] - L; tb[o >> 5] |= 1u << (o & 31); tpos++; terms_seen++; }
    uint64_t nw = ((top - L) >> 5) + 1;
    for (uint64_t k = 0; k < nw; k++) {
      uint32_t valid = ~0u;                       /* integers c with n < c <= M */
      uint64_t c0 = L + 32 * k;
      if (c0 + 31 > top) valid &= (uint32_t)((1ULL << (top - c0 + 1)) - 1);
      if (c0 <= n) { uint64_t s = n + 1 - c0; valid &= (s >= 32) ? 0u : (~0u << s); }
      uint32_t t1 = tb[k] & cov[k];               /* covered terms */
      uint32_t t2 = ~tb[k] & ~cov[k] & valid;     /* uncovered non-terms above n */
      if (t1) { bad1 += __builtin_popcount(t1); if (bad1 < 5) printf("covered term near %llu\n", (unsigned long long)c0); }
      if (t2) { bad2 += __builtin_popcount(t2); if (bad2 < 5) printf("uncovered non-term near %llu\n", (unsigned long long)c0); }
    }
  }
  printf("K=%ld n=%llu a_K=%llu terms_seen=%llu pairs_marked=%llu bad1=%llu bad2=%llu cpu=%.1fs\n",
         N - 1, (unsigned long long)n, (unsigned long long)M, (unsigned long long)terms_seen,
         (unsigned long long)pairs, (unsigned long long)bad1, (unsigned long long)bad2,
         (double)(clock() - t0) / CLOCKS_PER_SEC);
  printf("checked integers c in [%llu, %llu]\n", (unsigned long long)S0, (unsigned long long)M);
  if (terms_seen == (uint64_t)(N - tstart) && bad1 == 0 && bad2 == 0) { printf("PASS\n"); return 0; }
  printf("FAIL\n"); return 1;
}
