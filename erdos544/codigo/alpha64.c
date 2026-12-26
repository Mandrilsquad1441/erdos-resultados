/* alpha64: exact independence number and triangle check for graphs with <= 64 vertices.
   input: n, then n lines "deg v1 v2 ...". Output: "n=.. tri=0/1 alpha=..".
   Algorithm: branch on a vertex of maximum degree in the candidate set, with the
   simple bound |cand| + cur <= best pruning and degree<=1 reductions. */
#include <stdio.h>
#include <stdint.h>
typedef uint64_t u64;
static int n; static u64 adj[64]; static int best;
static void rec(u64 cand, int cur){
  if(!cand){ if(cur>best) best=cur; return; }
  if(cur+__builtin_popcountll(cand)<=best) return;
  /* pick vertex of max degree in cand; if a vertex has degree 0 or 1 take it */
  int bv=-1,bd=-1; u64 c=cand;
  while(c){ int v=__builtin_ctzll(c); c&=c-1; int d=__builtin_popcountll(adj[v]&cand);
    if(d<=1){ rec(cand&~adj[v]&~(1ULL<<v),cur+1); return; }
    if(d>bd){bd=d;bv=v;} }
  rec(cand&~adj[bv]&~(1ULL<<bv),cur+1);   /* take bv */
  rec(cand&~(1ULL<<bv),cur);              /* skip bv */
}
int main(){
  if(scanf("%d",&n)!=1) return 1;
  for(int i=0;i<n;i++){ int d; scanf("%d",&d); adj[i]=0; for(int j=0;j<d;j++){int v; scanf("%d",&v); adj[i]|=1ULL<<v;} }
  int tri=0;
  for(int i=0;i<n;i++){ if(adj[i]>>i&1) tri=2; for(int j=0;j<n;j++) if(adj[i]>>j&1){ if(!(adj[j]>>i&1)) tri=3; if(adj[i]&adj[j]) tri=1; } }
  best=0; rec(n==64?~0ULL:((1ULL<<n)-1),0);
  printf("n=%d tri=%d alpha=%d\n",n,tri,best);
  return 0;
}
