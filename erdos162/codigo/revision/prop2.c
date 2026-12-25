/* Prop 2: block string B^a R^(t-a), a=floor((1-sqrt(alpha)) t/gamma). Largest poor set, exact, O(t).
   Check M < t/gamma + 1/(1-sqrt(alpha)) + 1, and report max of M - t/gamma, and also M vs floor(t/gamma). */
#include "common.h"
int main(int argc,char**argv){
  ll P=atoll(argv[1]), Q=atoll(argv[2]); int T=atoi(argv[3]);
  long double a=(long double)P/Q, ga=1-sqrtl(a)+sqrtl(1-a);
  long double worst=-1e9, minmargin=1e9; long fails=0, belowfloor=0;
  for (int t=1;t<=T;t++){
    /* a_t = floor((1-sqrt a) t / gamma), computed in long double; guard near-integers */
    long double v=(1-sqrtl(a))*t/ga; ll A=(ll)floorl(v); if (fabsl(v-roundl(v))<1e-9L) A=(ll)roundl(v) - (argc>4 ? atoi(argv[4]) : 0);
    int M=0;
    for (ll s=1;s<=t;s++){ ll C2=s*(s-1)/2; ll ymin = s-A>0? s-A:0; ll ymax = s < t-A? s : t-A;
      if (ymin>ymax) continue;
      ll redmin = ymin*(ymin-1)/2, bluemin = C2 - ymax*(ymax-1)/2;
      if (poorcnt(redmin,s,P,Q) || poorcnt(bluemin,s,P,Q)) M=s; }
    long double bound = t/ga + 1/(1-sqrtl(a)) + 1;
    if (!(M < bound)) fails++;
    if (bound-M < minmargin) minmargin=bound-M;
    if (M - t/ga > worst) worst = M - t/ga;
    if (M < floor_t_over_gamma(P,Q,t)) belowfloor++;
  }
  printf("alpha=%lld/%lld T=%d prop2_fails=%ld min(bound-M)=%.4Lf max(M-t/gamma)=%.4Lf  (1/(1-sqrt a)+1=%.4Lf) M<floor(t/g):%ld\n",P,Q,T,fails,minmargin,worst,1/(1-sqrtl(a))+1,belowfloor);
}
