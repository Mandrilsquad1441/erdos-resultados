/* Program A (C): checks a witness graph for R(C4,K_m) >= N+1.
   Reads "N M" + M edges; verifies simple graph, no C4 (every pair has <= 1 common neighbour),
   and computes the independence number exactly (bitset branch and bound, clique-cover bound).
   usage: checkA witness.txt m   -> OK iff C4-free and alpha <= m-1. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef struct { uint64_t w[W]; } bs;
static int n; static bs adj[256], nadj[256]; static int best; static long long nodes;
static inline int isempty(const bs*a){for(int i=0;i<W;i++) if(a->w[i]) return 0; return 1;}
static void expand(int depth, bs P){
  nodes++;
  int order[256], col[256], k=0, c=0; bs U=P;
  while(!isempty(&U)){ c++; bs Q=U;
    while(!isempty(&Q)){ int i=0; while(!Q.w[i]) i++; int v=i*64+__builtin_ctzll(Q.w[i]);
      U.w[v>>6]&=~(1ull<<(v&63)); Q.w[v>>6]&=~(1ull<<(v&63));
      for(int j=0;j<W;j++) Q.w[j]&=adj[v].w[j];
      order[k]=v; col[k]=c; k++; } }
  for(int t=k-1;t>=0;t--){
    if(depth+col[t]<=best) return;
    int v=order[t];
    bs NP; for(int j=0;j<W;j++) NP.w[j]=P.w[j]&nadj[v].w[j];
    if(isempty(&NP)){ if(depth+1>best) best=depth+1; }
    else expand(depth+1,NP);
    P.w[v>>6]&=~(1ull<<(v&63));
  }
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int m=atoi(argv[2]), M; if(fscanf(f,"%d %d",&n,&M)!=2||n>256) return 2;
  for(int e=0;e<M;e++){int a,b; if(fscanf(f,"%d %d",&a,&b)!=2) return 2;
    if(a==b||a<0||b<0||a>=n||b>=n||((adj[a].w[b>>6]>>(b&63))&1)){printf("BAD edge %d %d\n",a,b);return 1;}
    adj[a].w[b>>6]|=1ull<<(b&63); adj[b].w[a>>6]|=1ull<<(a&63);}
  long long maxcn=0;
  for(int u=0;u<n;u++) for(int v=u+1;v<n;v++){ int c=0; for(int j=0;j<W;j++) c+=__builtin_popcountll(adj[u].w[j]&adj[v].w[j]); if(c>maxcn) maxcn=c; }
  for(int v=0;v<n;v++){ for(int j=0;j<W;j++) nadj[v].w[j]=~adj[v].w[j]; nadj[v].w[v>>6]&=~(1ull<<(v&63)); }
  bs P; memset(&P,0,sizeof P); for(int v=0;v<n;v++) P.w[v>>6]|=1ull<<(v&63);
  best=0; expand(0,P);
  int ok = (maxcn<=1) && (best<=m-1);
  printf("%s N=%d M=%d max_common_neighbours=%lld C4free=%s alpha=%d (nodes %lld) => R(C4,K%d) >= %d%s\n", ok?"OK":"FAIL", n, M, maxcn, maxcn<=1?"yes":"no", best, nodes, m, n+1, ok?"":" NOT CERTIFIED");
  return ok?0:1; }
