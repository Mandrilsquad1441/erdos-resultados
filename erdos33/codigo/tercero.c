/* independent exact check for #33: can k offsets D in [0,M] cover {0..M} by d + s^2 ?
   branch on the uncovered target with fewest allowed candidate offsets; siblings forbid earlier choices;
   bound: sum of the k' largest marginal coverages of allowed offsets must reach |uncovered|. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define W 4
typedef struct { uint64_t w[W]; } B;
static int M, K; static B cov[300]; static long nodes;
static int pc(const B*a){ int c=0; for(int i=0;i<W;i++) c+=__builtin_popcountll(a->w[i]); return c; }
static int pcand(const B*a,const B*b){ int c=0; for(int i=0;i<W;i++) c+=__builtin_popcountll(a->w[i]&b->w[i]); return c; }
static int has(const B*a,int x){ return a->w[x>>6]>>(x&63)&1; }
static int cmp(const void*a,const void*b){ return *(int*)b-*(int*)a; }
static int dfs(B U, char *forb, int left){
  nodes++; int u=pc(&U); if(!u) return 1; if(!left) return 0;
  int c[300], nc=0; for(int d=0; d<=M; d++) if(!forb[d]){ int v=pcand(&cov[d],&U); if(v) c[nc++]=v; }
  if(nc<left){ int s=0; for(int i=0;i<nc;i++) s+=c[i]; if(s<u) return 0; }
  else { qsort(c,nc,sizeof(int),cmp); int s=0; for(int i=0;i<left;i++) s+=c[i]; if(s<u) return 0; }
  int bx=-1, bn=1<<30, cand[40], bc[40];
  for(int x=0;x<=M;x++) if(has(&U,x)){ int n=0; for(int s=0;s*s<=x;s++){ int d=x-s*s; if(!forb[d]) cand[n++]=d; }
    if(n<bn){ bn=n; bx=x; memcpy(bc,cand,n*sizeof(int)); if(n<=1) break; } }
  if(bn==0) return 0;
  char f2[300]; memcpy(f2,forb,M+1);
  for(int i=0;i<bn;i++){ int d=bc[i]; B V; for(int j=0;j<W;j++) V.w[j]=U.w[j]&~cov[d].w[j];
    f2[d]=1; if(dfs(V,f2,left-1)) return 1; }
  return 0; }
int main(int argc,char**argv){ M=atoi(argv[1]); K=atoi(argv[2]);
  for(int d=0; d<=M; d++){ memset(&cov[d],0,sizeof(B)); for(int s=0; d+s*s<=M; s++){ int x=d+s*s; cov[d].w[x>>6]|=1ULL<<(x&63);} }
  B U; memset(&U,0,sizeof U); for(int x=0;x<=M;x++) U.w[x>>6]|=1ULL<<(x&63);
  char forb[300]={0}; int r=dfs(U,forb,K);
  printf("M=%d k=%d -> %s (nodes=%ld)\n",M,K,r?"COVERABLE":"NOT coverable",nodes); return 0; }
