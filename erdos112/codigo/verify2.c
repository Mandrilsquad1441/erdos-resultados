// verify2.c : independent checker (no bitmasks, no symmetry).  Input file: "N A M" then arcs "u v".
// Independence number by DFS over increasing vertex sequences with a greedy colouring-free bound
// (remaining candidates count); transitive tournaments by DFS over ordered chains.
#include <stdio.h>
#include <stdlib.h>
#define MAXN 300
static int N,A,M; static unsigned char arc[MAXN][MAXN], nb[MAXN][MAXN];
static int best;
static void dfsI(int *cand,int nc,int size){ if(size>best) best=size;
  for(int i=0;i<nc;i++){ if(size+(nc-i)<=best) return; int v=cand[i]; int nxt[MAXN], nn=0;
    for(int j=i+1;j<nc;j++) if(!nb[v][cand[j]]) nxt[nn++]=cand[j];
    dfsI(nxt,nn,size+1); } }
static int bestT;
static void dfsT(int *cand,int nc,int size){ if(size>bestT) bestT=size;
  for(int i=0;i<nc;i++){ int v=cand[i]; int nxt[MAXN], nn=0;
    for(int j=0;j<nc;j++) if(arc[v][cand[j]]) nxt[nn++]=cand[j];
    dfsT(nxt,nn,size+1); } }
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"r"); if(!f) return 2;
  if(fscanf(f,"%d %d %d",&N,&A,&M)!=3||N>MAXN) return 2; int u,v; long arcs=0;
  while(fscanf(f,"%d %d",&u,&v)==2){ if(u<0||v<0||u>=N||v>=N||u==v){printf("bad arc\n");return 1;}
    if(arc[u][v]){printf("repeated arc\n");return 1;} if(arc[v][u]){printf("2-cycle\n");return 1;}
    arc[u][v]=1; nb[u][v]=nb[v][u]=1; arcs++; }
  int all[MAXN]; for(int i=0;i<N;i++) all[i]=i;
  best=0; dfsI(all,N,0); bestT=0; dfsT(all,N,0);
  int ok = best<=A-1 && bestT<=M-1;
  printf("%s: N=%d arcs=%ld alpha=%d (need <= %d) largest transitive tournament=%d (need <= %d) -> %s\n",argv[1],N,arcs,best,A-1,bestT,M-1,ok?"OK":"FAIL");
  return ok?0:1; }
