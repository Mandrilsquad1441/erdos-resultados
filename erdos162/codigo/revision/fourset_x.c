/* For every string of length t and EVERY s>=1 with gamma*s<=t (exact), check:
   - one of {reds, blues, X1, X2} is alpha-poor and has size >= s
   - counting claims of the proof: blue(X1)=C(k,2)+P, red(X2)=C(k',2)+Q, and if pB<pR:
     Q <= mu k', P+Q <= lambda rho + mu k' = k rho - mu (t-s)
   - also: whenever neither X1 nor X2 is poor, inequalities (1),(2) hold (they must, then contradiction) */
#include "common.h"
int main(int argc,char**argv){
  int t=atoi(argv[1]); ll P=atoll(argv[2]), Q=atoll(argv[3]);
  ll smax=floor_t_over_gamma(P,Q,t)+atoi(argv[4]);
  long fails=0, cntfail=0, checks=0, mainc=0;
  int c[64];
  for (unsigned long m=0;m<(1UL<<(t-1));m++){ /* last symbol fixed R (irrelevant) */
    int rho=0,beta=0;
    for(int i=0;i<t;i++){ c[i]= (i<t-1)? (int)((m>>i)&1) : 0; if(c[i]) beta++; else rho++; } /* 1=B */
    for (ll s=1;s<=smax;s++){
      checks++;
      if (rho>=s || beta>=s) continue;
      mainc++;
      int k=s-rho, kp=s-beta;
      int inX1[64], inX2[64]; int seen=0, pB=-1, pR=-1;
      for(int i=t-1;i>=0;i--){ if(c[i]){ inX1[i]=(seen<k); if(seen==k-1) pB=i; seen++;} else inX1[i]=1; }
      seen=0;
      for(int i=t-1;i>=0;i--){ if(!c[i]){ inX2[i]=(seen<kp); if(seen==kp-1) pR=i; seen++;} else inX2[i]=1; }
      /* direct edge counts */
      ll b1=0,r1=0,b2=0,r2=0; int sz1=0,sz2=0;
      for(int i=0;i<t;i++){ if(inX1[i]) sz1++; if(inX2[i]) sz2++;
        for(int j=i+1;j<t;j++){ if(inX1[i]&&inX1[j]){ if(c[i]) b1++; else r1++; }
                                if(inX2[i]&&inX2[j]){ if(c[i]) b2++; else r2++; } } }
      if (sz1!=s||sz2!=s){ printf("SIZE BUG\n"); return 1; }
      int poor1 = poorcnt(b1,s,P,Q)||poorcnt(r1,s,P,Q);
      int poor2 = poorcnt(b2,s,P,Q)||poorcnt(r2,s,P,Q);
      if (!poor1 && !poor2){ fails++; if(fails<5){printf("FAIL t=%d s=%lld str=",t,s); for(int i=0;i<t;i++) putchar(c[i]?'B':'R'); printf("\n");} }
      /* counting claims */
      ll Pp=0,Qq=0;
      for(int i=0;i<t;i++) if(c[i]&&inX1[i]) for(int j=i+1;j<t;j++) if(!c[j]) Pp++;
      for(int i=0;i<t;i++) if(!c[i]&&inX2[i]) for(int j=i+1;j<t;j++) if(c[j]) Qq++;
      if (b1 != (ll)k*(k-1)/2+Pp || r2 != (ll)kp*(kp-1)/2+Qq) cntfail++;
      int lo=pB<pR; /* if pB>pR, analyse the swapped string: roles exchange */
      int mu=0;
      if (lo){ for(int j=pR+1;j<t;j++) if(c[j]) mu++; }
      else { for(int j=pB+1;j<t;j++) if(!c[j]) mu++; }
      ll lam = (lo? k:kp) - mu;
      ll R_= lo? rho:beta, KP = lo? kp:k;
      ll PP = lo? Pp:Qq, QQ = lo? Qq:Pp; /* swapped: X2 plays X1 */
      if (!(QQ <= (ll)mu*KP)) cntfail++;
      if (!(PP+QQ <= lam*R_ + (ll)mu*KP)) cntfail++;
      if (lam*R_ + (ll)mu*KP != (ll)(lo?k:kp)*R_ - (ll)mu*(t-s)) cntfail++;
    }
  }
  printf("t=%d a=%lld/%lld smax=%lld checks=%ld maincase=%ld fails=%ld countfails=%ld\n",t,P,Q,smax,checks,mainc,fails,cntfail);
  return 0;
}
