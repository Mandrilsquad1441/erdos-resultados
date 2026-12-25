/* Exact F(n,alpha) for n<=7 from the Formal-Conjectures definition directly:
   F = least k such that SOME colouring has, for every H with |H|>=k, MORE than alpha*C(|H|,2) edges of each colour.
   Compare with the claimed lower bound 1+floor((floor(log2 n)+1)/gamma). */
#include "common.h"
int main(int argc,char**argv){
  int n=atoi(argv[1]); int na=(argc-2)/2; ll Pa[32],Qa[32]; for(int i=0;i<na;i++){Pa[i]=atoll(argv[2+2*i]);Qa[i]=atoll(argv[3+2*i]);}
  int E=n*(n-1)/2; int eid[8][8]; int e=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) eid[i][j]=e++;
  unsigned emask[256]; int hs[256];
  for(int H=0;H<(1<<n);H++){ unsigned m=0; int sz=0; for(int i=0;i<n;i++) if(H>>i&1){ sz++; for(int j=i+1;j<n;j++) if(H>>j&1) m|=1u<<eid[i][j]; } emask[H]=m; hs[H]=sz; }
  int best[32]; for(int a=0;a<na;a++) best[a]=1000;
  for (unsigned long col=0; col < (1UL<<E); col++){
    /* minimal admissible k for this colouring = 1 + max size of a poor H */
    int mn[9], mx[9]; for(int s=0;s<=n;s++){mn[s]=1000;mx[s]=-1;}
    for(int H=0;H<(1<<n);H++){ int r=__builtin_popcount((unsigned)col & emask[H]); int s=hs[H]; if(r<mn[s]) mn[s]=r; if(r>mx[s]) mx[s]=r; }
    for(int a=0;a<na;a++){ int Mc=0; for(int s=0;s<=n;s++){ ll C2=(ll)s*(s-1)/2; if(poorcnt(mn[s],s,Pa[a],Qa[a])||poorcnt(C2-mx[s],s,Pa[a],Qa[a])) Mc=s; }
      if (Mc+1<best[a]) best[a]=Mc+1; }
  }
  int lg=0; while((1<<(lg+1))<=n) lg++;
  for(int a=0;a<na;a++){ ll t=lg+1; ll lb=1+floor_t_over_gamma(Pa[a],Qa[a],t);
    printf("n=%d alpha=%lld/%lld F=%d lowerbound=%lld %s\n",n,Pa[a],Qa[a],best[a],lb,(best[a]>=lb)?"ok":"BOUND-FAILS"); }
}
