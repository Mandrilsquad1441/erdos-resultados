/* Coordinator's own exact check for #301 impossibility certificates (written without reading the lane's hs2.c / exact.c).
   Input: a file of relations (one set of integers per line, universe 1..N <= 127) and a budget B.
   Decides whether some H with |H| <= B meets every set. Branch and bound:
   - pick the unmet set with the fewest still-allowed elements; branch on each of its allowed elements e_1..e_r in turn,
     forbidding e_1..e_{i-1} in branch i (complete and duplicate-free);
   - prune when the number of pairwise disjoint unmet sets (restricted to allowed elements; greedy, smallest first) exceeds
     the remaining budget, or when an unmet set has no allowed element.
   Output: FOUND (with the set H, re-verified) or NONE, plus node count. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
#define MAXS 8000
static u128 S[MAXS]; static int ns, B; static long long nodes; static u128 bestH; static int found;
static int pc(u128 x){ return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64)); }
static int ctz(u128 x){ uint64_t lo=(uint64_t)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((uint64_t)(x>>64)); }
static int idx[MAXS], sz[MAXS];
static void rec(u128 H,u128 forb,int left){
  if(found) return; nodes++;
  int m=0, best=-1, bsz=1000;
  for(int i=0;i<ns;i++){ if(S[i]&H) continue; u128 a=S[i]&~forb; int c=pc(a); if(c==0) return; idx[m]=i; sz[m]=c; m++; if(c<bsz){bsz=c;best=i;} }
  if(m==0){ found=1; bestH=H; return; }
  if(left==0) return;
  /* disjoint packing bound: greedy by size 1,2,3,... */
  u128 used=0; int pack=0;
  for(int s=1;s<=bsz+64 && pack<=left;s++){ int any=0;
    for(int j=0;j<m;j++){ if(sz[j]!=s) continue; any=1; u128 a=S[idx[j]]&~forb; if(!(a&used)){ used|=a; pack++; if(pack>left) break; } }
    (void)any; }
  if(pack>left) return;
  u128 a=S[best]&~forb; u128 f2=forb;
  /* local arrays are overwritten by recursion; S[best] is stable */
  while(a){ int e=ctz(a); u128 bit=((u128)1)<<e; a&=~bit;
    rec(H|bit,f2,left-1); if(found) return; f2|=bit; }
}
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"r"); B=atoi(argv[2]); char line[4096]; int N=0;
  while(fgets(line,sizeof line,f)){ u128 m=0; int k=0; char*p=line; char*e; long v;
    while((v=strtol(p,&e,10)),e!=p){ if(v<1||v>127){fprintf(stderr,"bad %ld\n",v);return 1;} m|=((u128)1)<<v; if(v>N)N=v; k++; p=e; }
    if(k){ if(ns>=MAXS){fprintf(stderr,"too many\n");return 1;} S[ns++]=m; } }
  rec(0,0,B);
  if(found){ int ok=1; for(int i=0;i<ns;i++) if(!(S[i]&bestH)) ok=0;
    printf("%s: sets=%d budget=%d FOUND hitting set of size %d (re-verified %s):",argv[1],ns,B,pc(bestH),ok?"ok":"FAIL");
    for(int e=1;e<128;e++) if((bestH>>e)&1) printf(" %d",e); printf("  nodes=%lld\n",nodes); }
  else printf("%s: sets=%d budget=%d NONE (no hitting set of size <= budget)  nodes=%lld\n",argv[1],ns,B,nodes);
  return 0; }
