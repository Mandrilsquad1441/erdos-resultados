/* Heuristic minimum hitting set: randomized greedy (max coverage, random tie-breaks) + redundancy pruning,
   repeated for a number of restarts.  usage: hsg sets.txt restarts seed */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef struct { uint64_t w[W]; } bs;
static unsigned long long rs=88172645463325252ULL; static unsigned long long rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int R=atoi(argv[2]); rs^=atoll(argv[3])*0x9E3779B97F4A7C15ULL;
  bs*sets=malloc(sizeof(bs)*4000000); int ns=0; char line[100000];
  while(fgets(line,sizeof line,f)){ bs S; memset(&S,0,sizeof S); char*p=line; int v,k,any=0;
    while(sscanf(p,"%d%n",&v,&k)==1){ S.w[v>>6]|=1ull<<(v&63); p+=k; any=1;} if(any) sets[ns++]=S; }
  char*hit=malloc(ns); int best=1<<30; int bestD[256];
  for(int r=0;r<R;r++){
    memset(hit,0,ns); int left=ns, D[256], nd=0;
    while(left){ int cnt[256]; memset(cnt,0,sizeof cnt);
      for(int s=0;s<ns;s++) if(!hit[s]) for(int j=0;j<W;j++){ uint64_t x=sets[s].w[j]; while(x){ cnt[j*64+__builtin_ctzll(x)]++; x&=x-1; } }
      int bv=-1,bc=-1,nt=0; for(int v=0;v<256;v++){ int c=cnt[v]; if(c==0) continue;
        /* noisy greedy: accept near-best with small probability */
        if(c>bc){bc=c;bv=v;nt=1;} else if(c==bc){nt++; if(rnd()%nt==0) bv=v;} }
      if(r>0 && rnd()%4==0){ /* random perturbation: pick a random element of a random unhit set */
        int s; do s=rnd()%ns; while(hit[s]); int el[256],ne=0; for(int j=0;j<W;j++){uint64_t x=sets[s].w[j]; while(x){el[ne++]=j*64+__builtin_ctzll(x); x&=x-1;}} bv=el[rnd()%ne]; }
      D[nd++]=bv; for(int s=0;s<ns;s++) if(!hit[s] && (sets[s].w[bv>>6]>>(bv&63)&1)){hit[s]=1;left--;}
    }
    /* prune redundant */
    for(int i=nd-1;i>=0;i--){ bs Dm; memset(&Dm,0,sizeof Dm); for(int k=0;k<nd;k++) if(k!=i) Dm.w[D[k]>>6]|=1ull<<(D[k]&63);
      int ok=1; for(int s=0;s<ns&&ok;s++){ int h=0; for(int j=0;j<W;j++) if(sets[s].w[j]&Dm.w[j]){h=1;break;} if(!h) ok=0; }
      if(ok){ D[i]=D[nd-1]; nd--; } }
    if(nd<best){best=nd; memcpy(bestD,D,sizeof(int)*nd);}
  }
  printf("min r=%d D:",best); for(int i=0;i<best;i++) printf(" %d",bestD[i]); printf("\n"); return 0; }
