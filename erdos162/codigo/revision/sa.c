/* Adversarial search: simulated annealing over strings of length t to minimise M(c)
   (largest alpha-poor set). Every evaluated string is checked against M >= floor(t/gamma)
   and against the four-set claim of Theorem 1 with s=floor(t/gamma). */
#include "common.h"
static int t; static ll P,Q; static ll *f,*g; static int *c;
static unsigned long long rs=88172645463325252ULL; static unsigned long long xr(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static int M_of(void){ /* right-to-left DP, O(t^2) */
  int d=0; f[0]=0; g[0]=0;
  for (int i=t-1;i>=0;i--){ d++; f[d]=1LL<<60; g[d]=-(1LL<<60);
    for (int r=d;r>=1;r--){ ll w = (c[i]==0)? (r-1):0; ll b1=f[r-1]+w, b2=g[r-1]+w; if(b1<f[r]) f[r]=b1; if(b2>g[r]) g[r]=b2; } }
  int M=0; for (int s=1;s<=t;s++){ ll C2=(ll)s*(s-1)/2; if (poorcnt(f[s],s,P,Q)||poorcnt(C2-g[s],s,P,Q)) M=s; }
  return M;
}
static int fourset(ll s){ int rho=0,beta=0; for(int i=0;i<t;i++){ if(c[i]) beta++; else rho++; }
  if (rho>=s||beta>=s) return 1; ll k=s-rho, kp=s-beta;
  /* X1: reds + last k blues; blue edges = C(k,2)+P */
  ll Pp=0; ll seen=0, redsafter=0; for(int i=t-1;i>=0;i--){ if(c[i]){ if(seen<k){ Pp+=redsafter; } seen++; } else redsafter++; }
  ll b1=k*(k-1)/2+Pp, r1=s*(s-1)/2-b1;
  ll Qq=0; seen=0; ll bluesafter=0; for(int i=t-1;i>=0;i--){ if(!c[i]){ if(seen<kp){ Qq+=bluesafter; } seen++; } else bluesafter++; }
  ll r2=kp*(kp-1)/2+Qq, b2=s*(s-1)/2-r2;
  return poorcnt(b1,s,P,Q)||poorcnt(r1,s,P,Q)||poorcnt(b2,s,P,Q)||poorcnt(r2,s,P,Q);
}
int main(int argc,char**argv){
  t=atoi(argv[1]); P=atoll(argv[2]); Q=atoll(argv[3]); long iters=atol(argv[4]); rs ^= (unsigned long long)atol(argv[5])*2654435761ULL;
  f=malloc(sizeof(ll)*(t+2)); g=malloc(sizeof(ll)*(t+2)); c=malloc(sizeof(int)*t);
  ll fl=floor_t_over_gamma(P,Q,t);
  double a=(double)P/Q, ga=1-sqrt(a)+sqrt(1-a); ll aa=(ll)floor((1-sqrt(a))*t/ga);
  for(int i=0;i<t;i++) c[i]=(xr()%2);
  int cur=M_of(), best=cur; long viol=0, fsfail=0;
  double T=2.0;
  for(long it=0;it<iters;it++){
    int typ=xr()%3; int i=xr()%t, j=xr()%t; if(i>j){int x=i;i=j;j=x;}
    int save[4096]; int len=j-i+1; if (len>4096) len=4096, j=i+len-1;
    for(int u=0;u<len;u++) save[u]=c[i+u];
    if(typ==0) c[i]^=1; else if(typ==1){ int v=xr()%2; for(int u=i;u<=j;u++) c[u]=v; } else { int x=c[i]; c[i]=c[j]; c[j]=x; }
    int nm=M_of();
    if (nm<fl){ viol++; if(viol<3){ printf("VIOLATION M=%d < %lld: ",nm,fl); for(int u=0;u<t;u++) putchar(c[u]?'B':'R'); printf("\n"); } }
    if (!fourset(fl)){ fsfail++; }
    double dl=nm-cur;
    if (dl<=0 || exp(-dl/T) > (xr()%1000000)/1e6){ cur=nm; if(nm<best) best=nm; }
    else for(int u=0;u<len;u++) c[i+u]=save[u];
    T*=0.9995; if(T<0.05) T=0.05;
  }
  /* block string of Prop 2 */
  for(int u=0;u<t;u++) c[u]=(u<aa)?1:0; int Mb=M_of();
  double bound=t/ga+1/(1-sqrt(a))+1;
  printf("t=%d a=%lld/%lld floor(t/g)=%lld SA_best=%d viol=%ld fourset_fail=%ld | block a=%lld M(B^aR^(t-a))=%d prop2_bound=%.4f %s\n",t,P,Q,fl,best,viol,fsfail,aa,Mb,bound,(Mb<bound)?"ok":"PROP2-FAIL");
}
