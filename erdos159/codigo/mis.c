/* Exact independence number of a graph (n<=256) by bitset branch and bound
   (max clique in the complement, greedy clique-cover bound, MCQ/BBMC style).
   usage: mis edges.txt [mode]   mode 0: alpha; mode 1: alpha and count of maximum independent sets
   Input: "n m" then m lines "i j" (0-based). Optional vertex mask via env KEEP=file (list of kept vertices). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef struct { uint64_t w[W]; } bs;
static int n; static bs adj[256], nadj[256]; /* nadj: non-neighbours (complement), excluding self */
static int best; static long long nodes, cnt; static int mode; static int bestset[256], cur[256];
static inline int pc(const bs*a){int c=0;for(int i=0;i<W;i++)c+=__builtin_popcountll(a->w[i]);return c;}
static inline int empty(const bs*a){for(int i=0;i<W;i++) if(a->w[i]) return 0; return 1;}
static void expand(int depth, bs P){
  nodes++;
  /* greedy colouring of P in the complement graph = partition into cliques of G */
  int order[256], col[256], k=0, c=0; bs U=P;
  while(!empty(&U)){ c++; bs Q=U;
    while(!empty(&Q)){ int i=0; while(!Q.w[i]) i++; int v=i*64+__builtin_ctzll(Q.w[i]);
      U.w[v>>6]&=~(1ull<<(v&63)); Q.w[v>>6]&=~(1ull<<(v&63));
      /* next vertex in same class must be adjacent in G to all of class: keep Q ∩ adj[v] */
      for(int j=0;j<W;j++) Q.w[j]&=adj[v].w[j];
      order[k]=v; col[k]=c; k++; } }
  for(int t=k-1;t>=0;t--){
    int bound = depth+col[t];
    if(mode==0 ? bound<=best : bound<best) return;
    int v=order[t]; cur[depth]=v;
    bs NP; for(int j=0;j<W;j++) NP.w[j]=P.w[j]&nadj[v].w[j];
    if(empty(&NP)){ int s=depth+1;
      if(s>best){best=s;cnt=1;memcpy(bestset,cur,sizeof(int)*s);}
      else if(s==best) cnt++; }
    else expand(depth+1,NP);
    P.w[v>>6]&=~(1ull<<(v&63));
  }
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int m; if(fscanf(f,"%d %d",&n,&m)!=2) return 1;
  mode = argc>2? atoi(argv[2]):0;
  for(int e=0;e<m;e++){int a,b; if(fscanf(f,"%d %d",&a,&b)!=2) return 1; adj[a].w[b>>6]|=1ull<<(b&63); adj[b].w[a>>6]|=1ull<<(a&63);}
  fclose(f);
  bs P; memset(&P,0,sizeof P);
  char*keep=getenv("KEEP");
  if(keep){ FILE*g=fopen(keep,"r"); int v; while(fscanf(g,"%d",&v)==1) P.w[v>>6]|=1ull<<(v&63); fclose(g);} else for(int v=0;v<n;v++) P.w[v>>6]|=1ull<<(v&63);
  for(int v=0;v<n;v++){ for(int j=0;j<W;j++) nadj[v].w[j]=~adj[v].w[j]; nadj[v].w[v>>6]&=~(1ull<<(v&63)); }
  best=0; cnt=0; expand(0,P);
  printf("kept %d alpha %d count %lld nodes %lld\nset:",pc(&P),best,cnt,nodes); for(int i=0;i<best;i++) printf(" %d",bestset[i]); printf("\n");
  return 0; }
