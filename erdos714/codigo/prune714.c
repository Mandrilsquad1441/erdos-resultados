/* PRUNE hook for nauty geng (Erdos #714, n = 2r+h).
   H (the complement of G) is "good" for (r,h) iff there is no partition
   V = A u B u S with |A|=|B|=r, |S|=h and no H-edge between A and B;
   equivalently G = complement(H) is K_{r,r}-free.
   Every induced subgraph H - T with |T| = t <= h is good for (r,h-t),
   so an intermediate graph on k >= 2r vertices may be pruned when it is
   not good for (r, k-2r).  Method A: enumerate S, components of H-S,
   subset sums of component orders. r is read from env R714. */
#include "gtools.h"
#include <stdint.h>
#include <stdlib.h>

static int RR = -1;
static unsigned long long ngood_final = 0;

static int getR(void){
  if (RR < 0){ char *s = getenv("R714"); if(!s){fprintf(stderr,"set R714\n"); exit(1);} RR = atoi(s);} 
  return RR;
}

/* adj: LSB-first masks, k vertices; returns 1 if good for (r, k-2r) */
static int good_comp(const uint32_t *adj, int k, int r){
  int hh = k - 2*r;
  uint32_t full = (k==32)?0xffffffffu:((1u<<k)-1u);
  if (hh < 0) return 1;
  uint32_t S;
  if (hh == 0) S = 0; else S = (1u<<hh)-1u;
  for(;;){
    uint32_t rem = full & ~S;
    uint64_t sums = 1;
    while(rem){
      uint32_t comp = rem & (0u - rem), fr = comp;
      while(fr){
        uint32_t nb = 0, f = fr;
        while(f){ int u = __builtin_ctz(f); f &= f-1; nb |= adj[u]; }
        nb &= rem & ~comp;
        comp |= nb; fr = nb;
      }
      rem &= ~comp;
      sums |= sums << __builtin_popcount(comp);
    }
    if ((sums >> r) & 1ull) return 0;
    if (hh == 0) break;
    /* next combination (Gosper) */
    uint32_t c = S & (0u - S), rr = S + c;
    if (rr == 0) break;
    S = (((rr ^ S) >> 2) / c) | rr;
    if (S & ~full) break;
  }
  return 1;
}

int prune714(graph *g, int n, int maxn){
  int r = getR();
  if (n < 2*r) return 0;
  uint32_t adj[32];
  for(int i=0;i<n;i++){
    setword w = g[i]; uint32_t a = 0;
    for(int j=0;j<n;j++) if (w & bit[j]) a |= 1u<<j;
    adj[i] = a;
  }
  int ok = good_comp(adj, n, r);
  if (ok && n == maxn) ngood_final++;
  return !ok;
}

void summ714(nauty_counter nout, double cpu){
  fprintf(stderr, ">S r=%d final good graphs (counted in PRUNE) = %llu, output = %llu, cpu=%.2f\n",
          RR, ngood_final, (unsigned long long)nout, cpu);
}
