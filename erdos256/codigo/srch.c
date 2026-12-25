// Exhaustive search over sorted primitive n-tuples 1<=a1<=...<=an<=B for small max|prod(1-z^ai)|^2.
// Floating point only (used to FIND candidates; certification is done separately in exact arithmetic).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
static int n,B; static double best; static int bestA[64];
#define NPROBE 4096
static double ps[NPROBE]; static int np;
static double S2[64][4096]; // unused
static int a[64];
static double F(double t){ double p=1; for(int i=0;i<n;i++){ double s=sin(M_PI*a[i]*t); p*=4*s*s; } return p; }
static double maxF(double thr){ // accurate max (approx), early abort if > thr
  int mx=a[n-1]; int N=64*mx; double m=0; int jb=0;
  for(int j=0;j<=N;j++){ double t=0.5*j/N; double v=F(t); if(v>m){m=v;jb=j;} if(m>thr) return m; }
  // refine around all grid local maxima above 0.9*m
  for(int j=0;j<=N;j++){ double t=0.5*j/N; double v=F(t); if(v<0.97*m) continue;
    double lo=t-0.5/N, hi=t+0.5/N; for(int it=0;it<60;it++){ double m1=lo+(hi-lo)/3,m2=hi-(hi-lo)/3; if(F(m1)<F(m2)) lo=m1; else hi=m2; }
    double v2=F(0.5*(lo+hi)); if(v2>m) m=v2; if(m>thr) return m; }
  return m;
}
static int gcdi(int x,int y){ while(y){int r=x%y;x=y;y=r;} return x; }
// probes: rationals p/q, q<=Q
static long cnt=0,cand=0;
static void rec(int i,int lo,int g){
  if(i==n){ if(g!=1) return; cnt++;
    for(int k=0;k<np;k++){ if(F(ps[k])>best) return; }
    cand++;
    double m=maxF(best); if(m<=best*1.0000001){ if(m<best){best=m; memcpy(bestA,a,sizeof(int)*n);}
      printf("cand %.9f :",m); for(int k=0;k<n;k++) printf(" %d",a[k]); printf("\n"); fflush(stdout);} return; }
  for(int v=lo; v<=B; v++){ a[i]=v; rec(i+1,v,gcdi(g,v)); }
}
int main(int argc,char**argv){ n=atoi(argv[1]); B=atoi(argv[2]); best=atof(argv[3]);
  np=0; for(int q=2;q<=40 && np<NPROBE;q++) for(int p=1;2*p<=q;p++) if(gcdi(p,q)==1) ps[np++]=(double)p/q;
  // also irrational-ish probes
  for(int k=1;k<=200;k++) ps[np++]=fmod(k*0.6180339887498949,0.5);
  rec(0,1,0);
  fprintf(stderr,"n=%d B=%d tuples=%ld cand=%ld best=%.9f\n",n,B,cnt,cand,best);
  printf("BEST %.10f :",best); for(int k=0;k<n;k++) printf(" %d",bestA[k]); printf("\n");
}
