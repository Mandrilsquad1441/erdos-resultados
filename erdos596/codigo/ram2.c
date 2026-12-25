// ram2: second, independently written solver.  For each graph6 graph decides whether its edges can be
// coloured with r colours so that every colour class is P4-free (every component a star or a triangle).
// Differences from ram.c: edges in lexicographic order; no colour-symmetry breaking; the P4 test uses
// the degree criterion "every edge uv of a class has min(deg u, deg v) = 1, or deg u = deg v = 2 with
// the same third vertex", re-checked on the edges around the new edge.  Prints graphs with NO such colouring.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,ne,eu[512],ev[512],R; static int col[32][32]; static int dg[8][32]; static long nodes;
static int third(int c,int u,int v){ for(int w=0;w<n;w++) if(w!=v && col[u][w]==c) return w; return -1; }
static int edge_ok(int c,int u,int v){ int a=dg[c][u],b=dg[c][v]; if(a==1||b==1) return 1; if(a==2&&b==2&&third(c,u,v)==third(c,v,u)) return 1; return 0; }
static int around_ok(int c,int u,int v){ if(!edge_ok(c,u,v)) return 0;
  for(int w=0;w<n;w++){ if(w!=v&&col[u][w]==c&&!edge_ok(c,u,w)) return 0; if(w!=u&&col[v][w]==c&&!edge_ok(c,v,w)) return 0; }
  // edges at distance one more can change status only through degrees of u,v, already covered
  return 1; }
static int rec(int k){ if(k==ne) return 1; nodes++; int u=eu[k],v=ev[k];
  for(int c=1;c<=R;c++){ col[u][v]=col[v][u]=c; dg[c][u]++; dg[c][v]++; int good=around_ok(c,u,v);
    if(good&&rec(k+1)) return 1; dg[c][u]--; dg[c][v]--; col[u][v]=col[v][u]=0; }
  return 0; }
int main(int argc,char**argv){ R=atoi(argv[1]); char s[256]; long tot=0,ram=0;
  while(fgets(s,sizeof s,stdin)){ n=s[0]-63; int k=0; ne=0; memset(col,0,sizeof col); memset(dg,0,sizeof dg);
    static int A[32][32]; memset(A,0,sizeof A);
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int c=s[1+k/6]-63; if((c>>(5-k%6))&1){A[i][j]=A[j][i]=1;} k++; }
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(A[i][j]){eu[ne]=i;ev[ne]=j;ne++;}
    tot++; nodes=0; if(!rec(0)){ram++;fputs(s,stdout);} }
  fprintf(stderr,"ram2 r=%d graphs=%ld ramsey=%ld\n",R,tot,ram); return 0; }
