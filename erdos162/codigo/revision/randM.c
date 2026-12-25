/* Typical size of the largest alpha-poor set in a uniformly random string, M/t, vs 1/gamma. */
#include "common.h"
static unsigned long long rs=0x9E3779B97F4A7C15ULL; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
int main(int argc,char**argv){ ll P=atoll(argv[1]),Q=atoll(argv[2]); int t=atoi(argv[3]), reps=atoi(argv[4]);
  ll *f=malloc(sizeof(ll)*(t+2)), *g=malloc(sizeof(ll)*(t+2)); int *c=malloc(sizeof(int)*t);
  double a=(double)P/Q, ga=1-sqrt(a)+sqrt(1-a); double sum=0, mn=1e9, mx=0;
  for(int r=0;r<reps;r++){ for(int i=0;i<t;i++) c[i]=xr()&1;
    int d=0; f[0]=0; g[0]=0;
    for (int i=t-1;i>=0;i--){ d++; f[d]=1LL<<60; g[d]=-(1LL<<60);
      for (int k=d;k>=1;k--){ ll w=(c[i]==0)?(k-1):0; ll b1=f[k-1]+w,b2=g[k-1]+w; if(b1<f[k]) f[k]=b1; if(b2>g[k]) g[k]=b2; } }
    int M=0; for(int s=1;s<=t;s++){ ll C2=(ll)s*(s-1)/2; if(poorcnt(f[s],s,P,Q)||poorcnt(C2-g[s],s,P,Q)) M=s; }
    double v=(double)M/t; sum+=v; if(v<mn)mn=v; if(v>mx)mx=v; }
  printf("alpha=%lld/%lld t=%d reps=%d  mean M/t=%.4f [min %.4f max %.4f]   1/gamma=%.4f\n",P,Q,t,reps,sum/reps,mn,mx,1/ga);
}
