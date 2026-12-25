/* Orbit local search: colourings of t-subsets of [n] invariant under a permutation group G
   (given by generators), such that every m-subset has between a and C(m,t)-a red t-subsets.
   Usage: ols n t m a seed maxflips gen1 gen2 ...   (each gen = comma-separated images of 0..n-1)
   Prints FOUND + red masks (all t-sets), or NOTFOUND best. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,t,m,a,lo,hi,csz,nv,nc,ng;
static int gens[16][16];
static unsigned long long rs;
static unsigned rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return (unsigned)(rs>>11); }
static long long binom(int N,int K){ if(K<0||K>N) return 0; long long r=1; for(int i=1;i<=K;i++) r=r*(N-K+i)/i; return r;}
static int app(int g,int s){ int r=0; for(int i=0;i<n;i++) if(s>>i&1) r|=1<<gens[g][i]; return r; }
static int *orbT; /* orbit id of each mask (t-sets) */
static int *orbM;
static int orbits(int k,int *orb){ /* label orbits of k-sets; returns number */
  int no=0; int *st=malloc(sizeof(int)*(1<<n));
  for(int s=0;s<(1<<n);s++){ if(__builtin_popcount(s)!=k || orb[s]>=0) continue;
    int sp=0; st[sp++]=s; orb[s]=no;
    while(sp){ int u=st[--sp]; for(int g=0;g<ng;g++){ int w=app(g,u); if(orb[w]<0){orb[w]=no; st[sp++]=w;} } }
    no++; }
  free(st); return no; }
static int viol(int v){ return v<lo? lo-v : (v>hi? v-hi:0); }
int main(int argc,char**argv){
  n=atoi(argv[1]);t=atoi(argv[2]);m=atoi(argv[3]);a=atoi(argv[4]); rs=strtoull(argv[5],0,10)*2654435761ULL+777; long long maxf=atoll(argv[6]);
  ng=argc-7; for(int g=0;g<ng;g++){ char *p=argv[7+g]; for(int i=0;i<n;i++){ gens[g][i]=strtol(p,&p,10); if(*p==',')p++; } }
  csz=(int)binom(m,t); lo=a; hi=csz-a;
  orbT=malloc(sizeof(int)*(1<<n)); orbM=malloc(sizeof(int)*(1<<n));
  for(int s=0;s<(1<<n);s++){orbT[s]=-1;orbM[s]=-1;}
  nv=orbits(t,orbT); nc=orbits(m,orbM);
  /* representative of each m-orbit and coefficient matrix */
  int *rep=malloc(nc*sizeof(int)); for(int c=0;c<nc;c++) rep[c]=-1;
  for(int s=0;s<(1<<n);s++) if(orbM[s]>=0 && rep[orbM[s]]<0) rep[orbM[s]]=s;
  int *coef=calloc((size_t)nc*nv,sizeof(int));
  for(int c=0;c<nc;c++){ int X=rep[c]; for(int sub=X;sub;sub=(sub-1)&X) if(__builtin_popcount(sub)==t) coef[(size_t)c*nv+orbT[sub]]++; }
  /* occurrence lists */
  int *x=calloc(nv,sizeof(int)), *cnt=calloc(nc,sizeof(int));
  for(int v=0;v<nv;v++) x[v]=rnd()&1;
  for(int c=0;c<nc;c++) for(int v=0;v<nv;v++) cnt[c]+=coef[(size_t)c*nv+v]*x[v];
  long long tot=0; for(int c=0;c<nc;c++) tot+=viol(cnt[c]);
  long long best=tot; fprintf(stderr,"orbits: %d t-set orbits, %d m-set orbits\n",nv,nc);
  int *bad=malloc(nc*sizeof(int)); int *tabu=calloc(nv,sizeof(int));
  for(long long f=0; f<maxf && tot>0; f++){
    int nb=0; for(int c=0;c<nc;c++) if(viol(cnt[c])) bad[nb++]=c;
    int c=bad[rnd()%nb]; int want = cnt[c]<lo ? 1:0;
    int bestv=-1; long long bd=1LL<<60; int nt=0;
    int noise = (rnd()%100)<8;
    for(int v=0;v<nv;v++){ if(!coef[(size_t)c*nv+v] || x[v]==want) continue;
      if(noise){ nt++; if(rnd()%nt==0) bestv=v; continue; }
      if(tabu[v]>f) continue;
      int del= want?1:-1; long long d=0;
      for(int cc=0;cc<nc;cc++){ int k=coef[(size_t)cc*nv+v]; if(k) d+=viol(cnt[cc]+del*k)-viol(cnt[cc]); }
      if(d<bd){bd=d;bestv=v;nt=1;} else if(d==bd){nt++; if(rnd()%nt==0) bestv=v;} }
    if(bestv<0) continue;
    int v=bestv; int del=x[v]?-1:1; x[v]^=1; tabu[v]=f+3;
    for(int cc=0;cc<nc;cc++){ int k=coef[(size_t)cc*nv+v]; if(k){ tot+=viol(cnt[cc]+del*k)-viol(cnt[cc]); cnt[cc]+=del*k; } }
    if(tot<best) best=tot;
  }
  if(tot==0){ printf("FOUND\nred:"); for(int s=0;s<(1<<n);s++) if(orbT[s]>=0 && x[orbT[s]]) printf(" %d",s); printf("\n"); }
  else printf("NOTFOUND best %lld\n",best);
  return 0;
}
