// coordinator's own check for #256: every 6-tuple 1<=a1<=...<=a6<=N with gcd 1 and M(a)^2 <= T.
// A tuple is discarded only when some point z on the circle gives |P_a(z)|^2 > T (a witness), so the survivors list is complete for entries <= N.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
#define NG 6
static const int GR[NG]={64,61,59,53,47,127};
static double *tab[NG];
static double Fexact(const int*a,double s){double p=1;for(int i=0;i<6;i++){double x=s*a[i];x-=floor(x);double v=sin(M_PI*x);p*=4*v*v;}return p;}
static double M2(const int*a){ // dense scan on s in [0,1/2] then golden refinement around the best samples
  int L=400*a[5]; double best=0,bs=0;
  for(int j=0;j<=L;j++){double s=0.5*j/L,v=Fexact(a,s); if(v>best){best=v;bs=s;}}
  double lo=bs-0.5/L,hi=bs+0.5/L;
  for(int it=0;it<200;it++){double m1=lo+(hi-lo)*0.381966,m2=hi-(hi-lo)*0.381966; if(Fexact(a,m1)<Fexact(a,m2)) lo=m1; else hi=m2;}
  double v=Fexact(a,(lo+hi)/2); return v>best?v:best; }
int main(int argc,char**argv){ int N=atoi(argv[1]); double T=atof(argv[2]);
  for(int g=0;g<NG;g++){tab[g]=malloc(GR[g]*sizeof(double));for(int k=0;k<GR[g];k++){double v=sin(M_PI*k/(double)GR[g]);tab[g][k]=4*v*v;}}
  long tested=0,surv=0; int a[6];
  for(a[0]=1;a[0]<=N;a[0]++)for(a[1]=a[0];a[1]<=N;a[1]++){int g1=gcd(a[0],a[1]);
  for(a[2]=a[1];a[2]<=N;a[2]++){int g2=gcd(g1,a[2]);for(a[3]=a[2];a[3]<=N;a[3]++){int g3=gcd(g2,a[3]);
  for(a[4]=a[3];a[4]<=N;a[4]++){int g4=gcd(g3,a[4]);for(a[5]=a[4];a[5]<=N;a[5]++){ if(gcd(g4,a[5])!=1) continue; tested++;
    int killed=0;
    for(int g=0;g<NG&&!killed;g++){int G=GR[g]; int r[6]; for(int i=0;i<6;i++) r[i]=a[i]%G;
      int acc[6]={0,0,0,0,0,0};
      for(int j=1;j<=G/2;j++){ double p=1; for(int i=0;i<6;i++){acc[i]+=r[i]; if(acc[i]>=G) acc[i]-=G; p*=tab[g][acc[i]];}
        if(p>T*(1+1e-12)){killed=1;break;} } }
    if(killed) continue;
    double m=M2(a); if(m<=T*(1+1e-9)){surv++; printf("%d %d %d %d %d %d  M2=%.12f\n",a[0],a[1],a[2],a[3],a[4],a[5],m);}
  }}}}}
  fprintf(stderr,"N=%d T=%g primitive tuples %ld, with M^2<=T: %ld\n",N,T,tested,surv); return 0; }
