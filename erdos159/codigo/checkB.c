/* Program B (C port of verify_py.py, a different algorithm from checkA.c):
   decides whether the graph has an independent set of size k by branching on a vertex of
   maximum degree (take it: drop its neighbours; or delete it), isolated vertices taken for free,
   pruning with alpha(G[P]) <= |P| - |M| for a greedy maximal matching M of G[P].
   Also re-checks C4-freeness (every pair has <= 1 common neighbour), written independently.
   usage: checkB witness.txt t   -> checks there is no independent (t+1)-set and that a t-set exists. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef struct { uint64_t w[W]; } S;
static int n; static S nb[256]; static long long nodes;
static int cnt(const S*a){int c=0;for(int i=0;i<W;i++)c+=__builtin_popcountll(a->w[i]);return c;}
static int lowbit(const S*a){for(int i=0;i<W;i++) if(a->w[i]) return i*64+__builtin_ctzll(a->w[i]); return -1;}
static void clr(S*a,int v){a->w[v>>6]&=~(1ull<<(v&63));}
static int matching_bound(S P){
  int sz=cnt(&P), m=0; S R=P;
  for(;;){ int v=lowbit(&R); if(v<0) break; clr(&R,v);
    S c; for(int i=0;i<W;i++) c.w[i]=nb[v].w[i]&R.w[i];
    int u=lowbit(&c); if(u>=0){ clr(&R,u); m++; } }
  return sz-m;
}
static int exists(S P,int k){
  nodes++;
  if(k<=0) return 1;
  if(cnt(&P)<k) return 0;
  if(matching_bound(P)<k) return 0;
  int best=-1,bd=-1; S Q=P;
  for(;;){ int v=lowbit(&Q); if(v<0) break; clr(&Q,v);
    S c; for(int i=0;i<W;i++) c.w[i]=nb[v].w[i]&P.w[i]; int d=cnt(&c);
    if(d==0){ S P2=P; clr(&P2,v); return exists(P2,k-1); }
    if(d>bd){bd=d;best=v;} }
  int v=best; S P1=P; clr(&P1,v); for(int i=0;i<W;i++) P1.w[i]&=~nb[v].w[i];
  if(exists(P1,k-1)) return 1;
  S P2=P; clr(&P2,v); return exists(P2,k);
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int M,t=atoi(argv[2]); if(fscanf(f,"%d %d",&n,&M)!=2||n>256) return 2;
  for(int e=0;e<M;e++){ int a,b; if(fscanf(f,"%d %d",&a,&b)!=2) return 2; nb[a].w[b>>6]|=1ull<<(b&63); nb[b].w[a>>6]|=1ull<<(a&63); }
  for(int u=0;u<n;u++) if((nb[u].w[u>>6]>>(u&63))&1){ printf("loop\n"); return 1; }
  for(int u=0;u<n;u++) for(int v=u+1;v<n;v++){ S c; for(int i=0;i<W;i++) c.w[i]=nb[u].w[i]&nb[v].w[i]; if(cnt(&c)>1){ printf("C4 through %d %d\n",u,v); return 1; } }
  S A; memset(&A,0,sizeof A); for(int v=0;v<n;v++) A.w[v>>6]|=1ull<<(v&63);
  int no = !exists(A,t+1); long long n1=nodes; nodes=0; int yes = exists(A,t);
  printf("B(C): N=%d M=%d C4-free=yes no independent %d-set: %s (nodes %lld) independent %d-set exists: %s\n",n,M,t+1,no?"True":"False",n1,t,yes?"True":"False");
  return (no&&yes)?0:1; }
