/* Literal brute force (no complement theory, no geng, no degree bounds):
   for all labelled graphs H on N vertices with at most emax edges, test
   whether G = complement(H) contains K_{r,r}, literally: some r-set A whose
   common G-neighbourhood has >= r vertices (those are automatically outside A).
   Prints, for each e <= emax, the number of labelled H with e edges whose
   complement is K_{r,r}-free.  ex(N;K_{r,r}) = C(N,2) - (least e with count>0).
   usage: brute N r emax */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int N, R, EMAX, M;
static int eu[64], ev[64];
static uint32_t G[32];
static uint32_t rsets[200000]; static int nrs = 0;
static unsigned long long cnt[80];
static int krr_free(void){
  for (int s = 0; s < nrs; s++){
    uint32_t A = rsets[s], c = (1u<<N)-1u;
    uint32_t a = A;
    while (a){ int v = __builtin_ctz(a); a &= a-1; c &= G[v]; }
    if (__builtin_popcount(c) >= R) return 0;
  }
  return 1;
}
static void dfs(int start, int e){
  if (krr_free()) cnt[e]++;
  if (e == EMAX) return;
  for (int i = start; i < M; i++){
    G[eu[i]] &= ~(1u<<ev[i]); G[ev[i]] &= ~(1u<<eu[i]);
    dfs(i+1, e+1);
    G[eu[i]] |= (1u<<ev[i]); G[ev[i]] |= (1u<<eu[i]);
  }
}
int main(int argc, char **argv){
  N = atoi(argv[1]); R = atoi(argv[2]); EMAX = atoi(argv[3]);
  M = 0; for (int j = 1; j < N; j++) for (int i = 0; i < j; i++){ eu[M]=i; ev[M]=j; M++; }
  for (uint32_t s = 0; s < (1u<<N); s++) if (__builtin_popcount(s) == R) rsets[nrs++] = s;
  for (int v = 0; v < N; v++) G[v] = ((1u<<N)-1u) & ~(1u<<v);   /* G starts complete */
  dfs(0, 0);
  int first = -1;
  for (int e = 0; e <= EMAX; e++){ printf("N=%d r=%d e(H)=%d labelled_good=%llu\n", N, R, e, cnt[e]); if (first<0 && cnt[e]) first = e; }
  if (first >= 0) printf("BRUTE N=%d r=%d h=%d m=%d ex=%d\n", N, R, N-2*R, first, M-first);
  else printf("BRUTE N=%d r=%d none up to %d\n", N, R, EMAX);
  return 0;
}
