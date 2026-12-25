/* Check that the integer system  (1) & (2) & 0<=mu<=k  is infeasible whenever
   2<=s, gamma s <= t (exact), rho,beta<=s-1, rho+beta=t.  Exact integer arithmetic. */
#include "common.h"
int main(int argc,char**argv){
  ll P=atoll(argv[1]), Q=atoll(argv[2]); ll S=atoll(argv[3]);
  long cases=0, bad=0, caseA=0, caseB=0;
  for (ll s=2;s<=S;s++){
    i128 sig2=(i128)s*(s-1);
    for (ll t=s;t<=2*s-2;t++){
      if (!gamma_le(P,Q,s,t+1)) continue;
      for (ll rho=t-s+1; rho<=s-1; rho++){
        ll beta=t-rho; if (beta>s-1||beta<1) continue;
        ll k=s-rho, kp=s-beta; i128 R2=(i128)rho*(rho-1), K2=(i128)kp*(kp-1);
        cases++;
        /* (1): Q(sig2-R2+K2) - 2P sig2 - 2Q mu (t-s) > 0 ; (2): 2Q mu kp > P sig2 - Q K2 */
        if (Q*K2 >= P*sig2) caseA++; else caseB++;
        int feas=0; ll mufound=-1;
        for (ll mu=0; mu<=k; mu++){
          i128 e1 = (i128)Q*(sig2-R2+K2) - (i128)2*P*sig2 - (i128)2*Q*mu*(t-s);
          i128 e2 = (i128)2*Q*mu*kp - ((i128)P*sig2 - (i128)Q*K2);
          if (e1>0 && e2>0){ feas=1; mufound=mu; break; }
        }
        if (feas){ bad++; if (bad<10) printf("FEASIBLE a=%lld/%lld s=%lld t=%lld rho=%lld mu=%lld\n",P,Q,s,t,rho,mufound); }
      }
    }
  }
  printf("a=%lld/%lld S=%lld cases=%ld (K2>=A:%ld, K2<A:%ld) feasible=%ld\n",P,Q,S,cases,caseA,caseB,bad);
}
