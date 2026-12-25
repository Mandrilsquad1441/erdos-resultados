/* Enumerate all independent sets of size exactly s (s>=alpha-? any s) of a graph, n<=256.
   usage: enumis edges.txt s [KEEP env]  -> prints one set per line (vertex lists). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef struct { uint64_t w[W]; } bs;
static int n,S; static bs adj[256], nadj[256]; static int cur[256]; static long long cnt;
static inline int isempty(const bs*a){for(int i=0;i<W;i++) if(a->w[i]) return 0; return 1;}
static void rec(int depth, bs P){
  if(depth==S){ cnt++; for(int i=0;i<S;i++) printf("%d%c",cur[i],i==S-1?'\n':' '); return; }
  int order[256], col[256], k=0, c=0; bs U=P;
  while(!isempty(&U)){ c++; bs Q=U;
    while(!isempty(&Q)){ int i=0; while(!Q.w[i]) i++; int v=i*64+__builtin_ctzll(Q.w[i]);
      U.w[v>>6]&=~(1ull<<(v&63)); Q.w[v>>6]&=~(1ull<<(v&63));
      for(int j=0;j<W;j++) Q.w[j]&=adj[v].w[j];
      order[k]=v; col[k]=c; k++; } }
  for(int t=k-1;t>=0;t--){
    if(depth+col[t]<S) return;
    int v=order[t]; cur[depth]=v;
    bs NP; for(int j=0;j<W;j++) NP.w[j]=P.w[j]&nadj[v].w[j];
    rec(depth+1,NP);
    P.w[v>>6]&=~(1ull<<(v&63));
  }
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int m; if(fscanf(f,"%d %d",&n,&m)!=2) return 1; S=atoi(argv[2]);
  for(int e=0;e<m;e++){int a,b; if(fscanf(f,"%d %d",&a,&b)!=2) return 1; adj[a].w[b>>6]|=1ull<<(b&63); adj[b].w[a>>6]|=1ull<<(a&63);}
  for(int v=0;v<n;v++){ for(int j=0;j<W;j++) nadj[v].w[j]=~adj[v].w[j]; nadj[v].w[v>>6]&=~(1ull<<(v&63)); }
  bs P; memset(&P,0,sizeof P); char*keep=getenv("KEEP");
  if(keep){ FILE*g=fopen(keep,"r"); int v; while(fscanf(g,"%d",&v)==1) P.w[v>>6]|=1ull<<(v&63); fclose(g);} else for(int v=0;v<n;v++) P.w[v>>6]|=1ull<<(v&63);
  rec(0,P); fprintf(stderr,"count %lld\n",cnt); return 0; }
