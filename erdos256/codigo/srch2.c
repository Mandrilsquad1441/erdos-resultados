// list all primitive sorted n-tuples with entries <= B and M^2 <= T (floating point, for orientation only)
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static int n,B; static double T; static int a[16];
static double F(double t){ double p=1; for(int i=0;i<n;i++){ double s=sin(M_PI*a[i]*t); p*=4*s*s; } return p; }
static int gcdi(int x,int y){ while(y){int r=x%y;x=y;y=r;} return x; }
static double ps[3000]; static int np;
static double maxF(double thr){ int mx=a[n-1]; int N=64*mx; double m=0;
  for(int j=0;j<=N;j++){ double v=F(0.5*j/N); if(v>m)m=v; if(m>thr) return m; }
  for(int j=0;j<=N;j++){ double t=0.5*j/N; if(F(t)<0.97*m) continue; double lo=t-0.5/N,hi=t+0.5/N; for(int it=0;it<60;it++){ double m1=lo+(hi-lo)/3,m2=hi-(hi-lo)/3; if(F(m1)<F(m2)) lo=m1; else hi=m2;} double v=F(0.5*(lo+hi)); if(v>m)m=v; if(m>thr) return m; }
  return m; }
static void rec(int i,int lo,int g){ if(i==n){ if(g!=1) return; for(int k=0;k<np;k++) if(F(ps[k])>T) return; double m=maxF(T); if(m<=T){ printf("%.9f :",m); for(int k=0;k<n;k++) printf(" %d",a[k]); printf("\n"); } return; }
  for(int v=lo;v<=B;v++){ a[i]=v; rec(i+1,v,gcdi(g,v)); } }
int main(int c,char**v){ n=atoi(v[1]); B=atoi(v[2]); T=atof(v[3]); np=0; for(int q=2;q<=40;q++) for(int p=1;2*p<=q;p++) if(gcdi(p,q)==1) ps[np++]=(double)p/q; rec(0,1,0); }
