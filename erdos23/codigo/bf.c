// Program B (independent of prove_family.py): builds G_m explicitly on n = 5m+2 vertices,
// checks that it is triangle-free and computes D2(G_m) = min number of monochromatic edges
// over ALL 2^(n-1) two-colourings (vertex n-1 fixed), by a Gray-code walk. No twin reduction.
// usage: bf m [c5]   (with "c5": the pentagon blow-up with class sizes m,m+1,m,m+1,m instead)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static uint64_t adj[64]; static int n;
static void edge(int u,int v){ adj[u]|=1ULL<<v; adj[v]|=1ULL<<u; }
static void join(int a0,int a1,int b0,int b1){ for(int u=a0;u<a1;u++)for(int v=b0;v<b1;v++)edge(u,v); }
int main(int argc,char**argv){ int m=atoi(argv[1]); n=5*m+2; if(n>40){fprintf(stderr,"too large\n");return 1;}
  if(argc>2){ int sz[5]={m,m+1,m,m+1,m},st[6]; st[0]=0; for(int i=0;i<5;i++)st[i+1]=st[i]+sz[i];
    for(int i=0;i<5;i++){int j=(i+1)%5; join(st[i],st[i+1],st[j],st[j+1]);} }
  else { // layout: A0 [0,m) | A1 [m,2m) with a1 = m | A2 [2m,3m) | A3 [3m,4m) | A4 [4m,5m) with a4 = 4m | x = 5m | y = 5m+1
    int A0=0,A1=m,A2=2*m,A3=3*m,A4=4*m,x=5*m,y=5*m+1;
    join(A0,A1,A1,A2); join(A1,A2,A2,A3); join(A2,A3,A3,A4); join(A3,A4,A4,x); join(A4,x,A0,A1);
    edge(x,A1); edge(x,A4); edge(x,y); for(int u=A1+1;u<A2;u++)edge(y,u); for(int u=A4+1;u<x;u++)edge(y,u); }
  int e=0; for(int i=0;i<n;i++){ e+=__builtin_popcountll(adj[i]); if((adj[i]>>i)&1){printf("loop\n");return 1;} } e/=2;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(((adj[i]>>j)&1) && (adj[i]&adj[j])){printf("TRIANGLE\n");return 1;}
  uint64_t S=0, all=(n==64)?~0ULL:((1ULL<<n)-1); long mono=e, best=e; unsigned long long cnt=1, N=1ULL<<(n-1);
  for(unsigned long long g=1;g<N;g++){ int v=__builtin_ctzll(g); uint64_t side=((S>>v)&1)?S:(~S&all);
    int same=__builtin_popcountll(adj[v]&side), deg=__builtin_popcountll(adj[v]); mono+=deg-2*same; S^=1ULL<<v;
    if(mono<best){best=mono;cnt=1;} else if(mono==best)cnt++; }
  printf("%s m=%d n=%d edges=%d triangle-free=yes D2=%ld optimal_colourings(up to swap)=%llu  m^2+1=%d\n",argc>2?"C5-blowup":"G_m",m,n,e,best,cnt,m*m+1);
  return 0; }
