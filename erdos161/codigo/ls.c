/* Local search for 2-colourings of the t-subsets of [n] in which every m-subset
   has between a and C(m,t)-a red t-subsets. Min-conflicts with noise.
   Usage: ls n t m a seed maxflips   -> prints FOUND + red masks, or NOTFOUND best */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,t,m,a,lo,hi,csz,nv,nc;
static int *vmask,*cmask,**cvars,**occ,*nocc,*cnt,*x;
static int vindex[1<<16];
static unsigned long long rs;
static unsigned rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return (unsigned)(rs>>11); }
static long long binom(int N,int K){ if(K<0||K>N) return 0; long long r=1; for(int i=1;i<=K;i++) r=r*(N-K+i)/i; return r;}
static int viol(int c,int v){ return v<lo? lo-v : (v>hi? v-hi:0); }
int main(int argc,char**argv){
  n=atoi(argv[1]);t=atoi(argv[2]);m=atoi(argv[3]);a=atoi(argv[4]); rs=strtoull(argv[5],0,10)*2654435761ULL+12345; long long maxf=atoll(argv[6]);
  csz=(int)binom(m,t); lo=a; hi=csz-a; nv=(int)binom(n,t); nc=(int)binom(n,m);
  vmask=malloc(nv*sizeof(int)); cmask=malloc(nc*sizeof(int)); int i=0,j=0;
  for(int s=0;s<(1<<n);s++){ int p=__builtin_popcount(s); if(p==t){vindex[s]=i; vmask[i++]=s;} if(p==m) cmask[j++]=s; }
  cvars=malloc(nc*sizeof(int*)); nocc=calloc(nv,sizeof(int)); occ=malloc(nv*sizeof(int*)); int per=(int)binom(n-t,m-t);
  for(int v=0;v<nv;v++) occ[v]=malloc(per*sizeof(int));
  for(int c=0;c<nc;c++){ cvars[c]=malloc(csz*sizeof(int)); int k=0; int X=cmask[c];
    for(int sub=X;sub;sub=(sub-1)&X) if(__builtin_popcount(sub)==t){ int v=vindex[sub]; cvars[c][k++]=v; occ[v][nocc[v]++]=c; } }
  x=calloc(nv,sizeof(int)); cnt=calloc(nc,sizeof(int));
  for(int v=0;v<nv;v++) x[v]=rnd()&1;
  for(int c=0;c<nc;c++){ for(int k=0;k<csz;k++) cnt[c]+=x[cvars[c][k]]; }
  long long tot=0; for(int c=0;c<nc;c++) tot+=viol(c,cnt[c]);
  long long best=tot; int *bad=malloc(nc*sizeof(int));
  for(long long f=0; f<maxf && tot>0; f++){
    int nb=0; for(int c=0;c<nc;c++) if(viol(c,cnt[c])) bad[nb++]=c;
    int c=bad[rnd()%nb];
    /* candidate vars in c whose flip moves cnt[c] toward range */
    int dir = cnt[c]<lo ? 1 : 0; /* want to set var to dir */
    int bestv=-1; long long bd=1LL<<60; int nties=0;
    if(rnd()%100<10){ int cand[4096],nn=0; for(int k=0;k<csz;k++){int v=cvars[c][k]; if(x[v]!=dir) cand[nn++]=v;} bestv=cand[rnd()%nn]; }
    else for(int k=0;k<csz;k++){ int v=cvars[c][k]; if(x[v]==dir) continue;
      long long d=0; int del = dir?1:-1;
      for(int q=0;q<nocc[v];q++){ int cc=occ[v][q]; d+= viol(cc,cnt[cc]+del)-viol(cc,cnt[cc]); }
      if(d<bd){bd=d;bestv=v;nties=1;} else if(d==bd){ nties++; if(rnd()%nties==0) bestv=v; } }
    int v=bestv; int del = x[v]?-1:1; x[v]^=1;
    for(int q=0;q<nocc[v];q++){ int cc=occ[v][q]; tot+= viol(cc,cnt[cc]+del)-viol(cc,cnt[cc]); cnt[cc]+=del; }
    if(tot<best) best=tot;
  }
  if(tot==0){ printf("FOUND\nred:"); for(int v=0;v<nv;v++) if(x[v]) printf(" %d",vmask[v]); printf("\n"); }
  else printf("NOTFOUND best %lld\n",best);
  return 0;
}
