// ddd.c: anneal D in G=Z_a x|_r Z_b, |D|=k, minimizing #elements of G not in D D^{-1} D.  (t=4 bipartite Cayley-type graphs)
// usage: ddd a b r k seed iters T0 T1 restarts
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
static int a,b,r,k,v; static short *mul,*inv; static int D[32]; static uint64_t rs;
static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
#define M(g,h) mul[(g)*v+(h)]
static unsigned char seen[4096];
static int cost(void){ memset(seen,0,v); int c=0; for(int i=0;i<k;i++)for(int j=0;j<k;j++){ int y=M(inv[D[i]],D[j]); if(!seen[y]){seen[y]=1;c++;} } return v-c; }
int main(int argc,char**argv){ a=atoi(argv[1]);b=atoi(argv[2]);r=atoi(argv[3]);k=atoi(argv[4]); rs=strtoull(argv[5],0,10)*2654435761ULL+88172645463325252ULL;
  long iters=atol(argv[6]); double T0=atof(argv[7]),T1=atof(argv[8]); int restarts=atoi(argv[9]); v=a*b;
  int rp[4096]; rp[0]=1%a; for(int y=1;y<=b;y++) rp[y]=(rp[y-1]*r)%a; if(rp[b]!=1%a){ return 2; }
  mul=malloc(sizeof(short)*v*v); inv=malloc(sizeof(short)*v);
  for(int g=0;g<v;g++)for(int h=0;h<v;h++){ int x=g/b,y=g%b,x2=h/b,y2=h%b; M(g,h)=((x+rp[y]*x2)%a)*b+(y+y2)%b; }
  for(int g=0;g<v;g++)for(int h=0;h<v;h++) if(M(g,h)==0) inv[g]=h;
  int gbest=1<<30;
  for(int rr=0;rr<restarts;rr++){
    D[0]=0; for(int i=1;i<k;i++){ again: D[i]=1+rnd()%(v-1); for(int j=0;j<i;j++) if(D[j]==D[i]) goto again; }
    int c=cost(),best=c;
    for(long it=0;it<iters&&c>0;it++){ double T=T0*pow(T1/T0,(double)it/iters);
      int i=1+rnd()%(k-1); int old=D[i]; int g=1+rnd()%(v-1); int dupf=0; for(int j=0;j<k;j++) if(D[j]==g) dupf=1; if(dupf)continue;
      D[i]=g; int c2=cost(); if(c2<=c||exp((c-c2)/T)*18446744073709551615.0>(double)rnd()){ c=c2; if(c<best)best=c; } else D[i]=old; }
    if(best<gbest)gbest=best;
    if(c==0){ printf("FOUND G=Z%d x|_%d Z%d order %d k=%d D:",a,r,b,v,k); for(int i=0;i<k;i++)printf(" %d,%d",D[i]/b,D[i]%b); printf("\n"); return 0; }
  }
  printf("fail G=Z%d x|_%d Z%d order %d k=%d best_uncovered=%d\n",a,r,b,v,k,gbest); return 1; }
