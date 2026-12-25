/* Coordinator's own check of a circulant witness for #112 (written without reading the lane's code).
   Input: N and a connection set S. Checks: (i) S subset of Z_N\{0}, S and -S disjoint (oriented graph: arc x->x+s);
   (ii) no transitive triangle: no s1,s2 in S with s1+s2 in S (mod N) [a->a+s1->a+s1+s2 and a->a+s1+s2];
   (iii) exact independence number of the underlying graph Cay(Z_N, S u -S): an independent set of size alpha is printed,
   and an exhaustive branch and bound (vertex 0 fixed, by vertex-transitivity; greedy-colouring bound) shows none of size alpha+1. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int N; static u128 adjC[128]; /* complement adjacency: non-neighbours (excluding self) */
static int best; static int cur[128], bestset[128], nc;
static int pc(u128 x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
static int ctz(u128 x){uint64_t l=(uint64_t)x; return l?__builtin_ctzll(l):64+__builtin_ctzll((uint64_t)(x>>64));}
static long long nodes;
/* max clique in complement graph restricted to P (== max independent set in G) */
static void expand(u128 P,int size){ nodes++;
  if(!P){ if(size>best){best=size; memcpy(bestset,cur,sizeof(int)*size);} return; }
  /* greedy colouring bound */
  int order[128],col[128],no=0; u128 U=P; int c=0;
  while(U){ c++; u128 Q=U; while(Q){ int v=ctz(Q); Q&=~(((u128)1)<<v); Q&=~adjC[v]; U&=~(((u128)1)<<v); order[no]=v; col[no]=c; no++; } }
  for(int i=no-1;i>=0;i--){ if(size+col[i]<=best) return; int v=order[i]; cur[size]=v; expand(P&adjC[v],size+1); P&=~(((u128)1)<<v); }
}
int main(int argc,char**argv){ N=atoi(argv[1]); int S[128],k=0; for(int i=2;i<argc;i++) S[k++]=((atoi(argv[i])%N)+N)%N;
  int inS[256]={0}; for(int i=0;i<k;i++) inS[S[i]]=1;
  int ok1=1; for(int i=0;i<k;i++){ if(S[i]==0) ok1=0; if(inS[(N-S[i])%N]) ok1=0; }
  int ok2=1; for(int i=0;i<k;i++) for(int j=0;j<k;j++) if(inS[(S[i]+S[j])%N]) ok2=0;
  /* literal transitive-triangle check over all vertex triples as a second route */
  int arc[128][128]; memset(arc,0,sizeof arc); for(int x=0;x<N;x++) for(int i=0;i<k;i++) arc[x][(x+S[i])%N]=1;
  long tt=0; for(int a=0;a<N;a++) for(int b=0;b<N;b++) if(arc[a][b]) for(int c=0;c<N;c++) if(arc[b][c]&&arc[a][c]) tt++;
  int both=0; for(int a=0;a<N;a++) for(int b=0;b<N;b++) if(arc[a][b]&&arc[b][a]) both++;
  for(int v=0;v<N;v++){ adjC[v]=0; for(int u=0;u<N;u++) if(u!=v && !arc[u][v] && !arc[v][u]) adjC[v]|=((u128)1)<<u; }
  best=0; cur[0]=0; expand(adjC[0],1);
  /* verify the printed independent set literally */
  int okI=1; for(int i=0;i<best;i++) for(int j=0;j<best;j++) if(i!=j && (arc[bestset[i]][bestset[j]])) okI=0;
  printf("N=%d |S|=%d arcs=%d oriented=%s (2-cycles %d) sum-free=%s transitive-triangles(literal)=%ld alpha=%d (B&B nodes %lld) indep-set-check=%s:",
    N,k,N*k,ok1?"yes":"NO",both,ok2?"yes":"NO",tt,best,nodes,okI?"ok":"FAIL");
  for(int i=0;i<best;i++) printf(" %d",bestset[i]); printf("\n"); return 0; }
