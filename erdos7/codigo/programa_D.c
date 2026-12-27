/* Program D: brute force in the original definition, no unit lemma.
   u(M) = min over residues r_d (one for EVERY divisor d>1 of M) of #{x mod M : x != r_d mod d for all d}.
   Only symmetry used: translation, which lets us fix r for the smallest divisor to 0.
   Branch and bound, divisors in increasing order, bound = uncovered - sum of max class gains.
   Usage: programa_D lo hi [nodecap]  -> "M u nodes" or "M CAP nodes" */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int M, nd, D[256];
static unsigned char cov[1<<16];
static int ncov, best; static long long nodes, cap; static int capped;
static void go(int k){
  nodes++; if(cap && nodes>cap){capped=1; return;}
  if(k==nd){ if(ncov>best) best=ncov; return; }
  if(best==M) return;
  /* bound: for each remaining divisor, max number of uncovered x in one class */
  int ub=ncov;
  int *h=calloc(M,sizeof(int));
  for(int j=k;j<nd;j++){ int d=D[j], mx=0; memset(h,0,sizeof(int)*d);
    for(int x=0;x<M;x++) if(!cov[x]){ int v=++h[x%d]; if(v>mx) mx=v; }
    ub+=mx; }
  free(h);
  if(ub<=best) return;
  int d=D[k]; int lim = (k==0)?1:d;
  for(int r=0;r<lim;r++){
    int add[1<<12]; int na=0; /* M/d <= 4096 */
    for(int x=r;x<M;x+=d) if(!cov[x]){ cov[x]=1; add[na++]=x; }
    ncov+=na; go(k+1); ncov-=na;
    for(int i=0;i<na;i++) cov[add[i]]=0;
    if(capped) return;
  }
}
int main(int argc,char**argv){
  int lo=atoi(argv[1]),hi=atoi(argv[2]); cap = argc>3? atoll(argv[3]) : 0;
  for(M=lo|1;M<=hi;M+=2){
    nd=0; for(int d=2;d<=M;d++) if(M%d==0) D[nd++]=d;
    memset(cov,0,M); ncov=0; best=0; nodes=0; capped=0;
    go(0);
    if(capped) printf("%d CAP\n",M); else printf("%d %d %lld\n",M,M-best,nodes);
    fflush(stdout);
  }
  return 0;
}
