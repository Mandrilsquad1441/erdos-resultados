// own exact check: is there one residue class per prime <= P covering fewer than T positions of [0,L)?
#include <stdio.h>
#include <stdlib.h>
static int PR[]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
static int u,L,T,cov[1100],c; static long nodes;
static int go(int d){ nodes++; if(d==u) return 1;
  int p=PR[d],g[100],o[100]; for(int r=0;r<p;r++){int x=0; for(int n=r;n<L;n+=p) x+=!cov[n]; g[r]=x; o[r]=r;}
  for(int i=1;i<p;i++){int k=o[i],j=i; while(j>0&&g[o[j-1]]>g[k]){o[j]=o[j-1];j--;} o[j]=k;}
  for(int i=0;i<p;i++){ int r=o[i]; if(c+g[r]>=T) break; for(int n=r;n<L;n+=p) cov[n]++; c+=g[r];
    int f=go(d+1); c-=g[r]; for(int n=r;n<L;n+=p) cov[n]--; if(f) return 1; }
  return 0; }
int main(int a,char**v){ u=atoi(v[1]); L=atoi(v[2]); T=atoi(v[3]); int f=go(0); printf("u=%d L=%d T=%d %s nodes=%ld\n",u,L,T,f?"FOUND":"none",nodes); }
