// SA search: m lines (beta,delta) integer, distinct delta, points (j, beta+j*delta), j=0..c-1.
// minimise number of distinct points; success if points <= m-1.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXM 6000
#define OFF 20000
#define RANGE 40001
int c,m; long seed;
int B[MAXM],D[MAXM];
static short cnt[8][RANGE]; static char usedD[RANGE];
int npts;
static unsigned long long s0;
static inline unsigned rnd(){ s0^=s0<<13; s0^=s0>>7; s0^=s0<<17; return (unsigned)(s0>>11); }
static inline double urand(){ return (rnd()&0xFFFFFF)/16777216.0; }
static void addl(int b,int d){ for(int j=0;j<c;j++){ if(cnt[j][b+j*d+OFF]++==0) npts++; } usedD[d+OFF]=1; }
static void reml(int b,int d){ for(int j=0;j<c;j++){ if(--cnt[j][b+j*d+OFF]==0) npts--; } usedD[d+OFF]=0; }
int main(int argc,char**argv){
  c=atoi(argv[1]); m=atoi(argv[2]); int R=atoi(argv[3]); long iters=atol(argv[4]); seed=atol(argv[5]); double T0=argc>6?atof(argv[6]):1.0;
  s0=seed*2654435761ULL+12345; for(int i=0;i<10;i++)rnd();
  int DR=R; // delta in [-DR,DR], beta s.t. all points within [-R*c, R*c]
  for(int i=0;i<m;i++){ int b,d; do{ d=(int)(rnd()%(2*DR+1))-DR; }while(usedD[d+OFF]); b=(int)(rnd()%(R+1)); B[i]=b;D[i]=d; addl(b,d);} 
  int best=npts; 
  for(long it=0;it<iters;it++){
    double T=T0*(1.0-(double)it/iters)+0.02;
    int i=rnd()%m; int ob=B[i],od=D[i]; int before=npts;
    reml(ob,od);
    int nb,nd; int ok=0;
    for(int tries=0;tries<20&&!ok;tries++){
      int j1=rnd()%c,j2=rnd()%c; if(j1==j2)continue;
      int a=rnd()%m,b2=rnd()%m; if(a==i||b2==i)continue;
      int v1=B[a]+j1*D[a], v2=B[b2]+j2*D[b2];
      if((v2-v1)%(j2-j1))continue; nd=(v2-v1)/(j2-j1); if(nd<-DR||nd>DR)continue; if(usedD[nd+OFF])continue; nb=v1-j1*nd; 
      int good=1; for(int j=0;j<c;j++){int p=nb+j*nd; if(p<-OFF+10||p>OFF-10)good=0;} if(!good)continue; ok=1; }
    if(!ok){ addl(ob,od); continue; }
    addl(nb,nd);
    int dE=npts-before;
    if(dE<=0 || urand()<exp(-dE/T)){ B[i]=nb;D[i]=nd; if(npts<best){best=npts; if(npts<=m-1){ printf("FOUND c=%d m=%d pts=%d seed=%ld:",c,m,npts,seed); for(int q=0;q<m;q++)printf(" %d,%d",B[q],D[q]); printf("\n"); fflush(stdout); return 0; } } }
    else { reml(nb,nd); addl(ob,od); }
  }
  printf("c=%d m=%d best pts=%d seed=%ld\n",c,m,best,seed);
  return 0; }
