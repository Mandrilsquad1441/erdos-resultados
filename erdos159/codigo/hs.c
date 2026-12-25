/* Exact minimum hitting set (transversal) of a family of vertex sets, n<=256.
   usage: hs sets.txt maxr   (one set per line, vertex ids separated by spaces)
   Branch: pick the unhit set with the fewest... (first unhit); bound: greedy packing of pairwise disjoint unhit sets. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef struct { uint64_t w[W]; } bs;
static bs *sets; static int ns; static bs removed; static int bestr, bestD[256], curD[256]; static long long nodes; static int allsol=0; static long long nsol=0;
static void hs(int r){
  nodes++;
  int first=-1, lb=0; bs used; memset(&used,0,sizeof used);
  for(int s=0;s<ns;s++){ int hit=0; for(int j=0;j<W;j++) if(sets[s].w[j]&removed.w[j]){hit=1;break;}
    if(hit) continue; if(first<0) first=s;
    int inter=0; for(int j=0;j<W;j++) if(sets[s].w[j]&used.w[j]){inter=1;break;}
    if(!inter){ lb++; for(int j=0;j<W;j++) used.w[j]|=sets[s].w[j]; } }
  if(first<0){ if(allsol){ nsol++; if(nsol<=5){printf("sol:"); for(int i=0;i<r;i++) printf(" %d",curD[i]); printf("\n");} return;}
    if(r<bestr){bestr=r; memcpy(bestD,curD,sizeof(int)*r); printf("found r=%d nodes=%lld\n",r,nodes); fflush(stdout);} return; }
  if(allsol ? r+lb>bestr : r+lb>=bestr) return;
  bs S=sets[first];
  for(int j=0;j<W;j++) while(S.w[j]){ int v=j*64+__builtin_ctzll(S.w[j]); S.w[j]&=S.w[j]-1;
    removed.w[v>>6]|=1ull<<(v&63); curD[r]=v; hs(r+1); removed.w[v>>6]&=~(1ull<<(v&63));
    if(!allsol){ /* vertices already branched on are excluded later: mark them as 'kept' by removing from sets? (simple version) */ }
  }
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int maxr=atoi(argv[2]); if(argc>3) allsol=1;
  sets=malloc(sizeof(bs)*4000000); ns=0; char line[100000];
  while(fgets(line,sizeof line,f)){ bs S; memset(&S,0,sizeof S); char*p=line; int v,k; int any=0;
    while(sscanf(p,"%d%n",&v,&k)==1){ S.w[v>>6]|=1ull<<(v&63); p+=k; any=1;} if(any) sets[ns++]=S; }
  bestr=maxr+1; hs(0);
  if(allsol){ printf("solutions of size <= %d: %lld (with repetitions by order)\n",maxr,nsol); return 0;}
  if(bestr>maxr) printf("none with r<=%d (nodes %lld)\n",maxr,nodes); else { printf("min r=%d D:",bestr); for(int i=0;i<bestr;i++) printf(" %d",bestD[i]); printf("\nnodes %lld\n",nodes);} return 0; }
