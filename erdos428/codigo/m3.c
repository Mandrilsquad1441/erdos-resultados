/* Method 3 (C): literal triple loop over m, n, a as in eq. (4.1); primality by trial division
   stored in a table.  Ties: first maximiser with m ascending then n ascending.
   usage: m3 Hlo Hhi   (every H in [Hlo,Hhi]) */
#include <stdio.h>
#include <stdlib.h>
static int td(long k){ if(k<2) return 0; for(long i=2;i*i<=k;i++) if(k%i==0) return 0; return 1; }
int main(int c,char**v){ long lo=atol(v[1]), hi=atol(v[2]); long M=2*hi+2; char*ip=malloc(M+1); for(long k=0;k<=M;k++) ip[k]=td(k);
  long *pc=malloc((M+1)*sizeof(long)); long s=0; for(long k=0;k<=M;k++){ s+=ip[k]; pc[k]=s; }
  for(long H=lo;H<=hi;H++){ long bn=-1,bd=1,bm=0,bnn=0;
    for(long m=H;m<=2*H;m++){ long den=pc[m/2];
      for(long n=m+1;n<=2*H;n++){ long cnt=0; for(long a=1;a<=m/2;a++) if(ip[m-a]&&ip[n-a]) cnt++;
        if(bn<0 || cnt*bd>bn*den){ bn=cnt; bd=den; bm=m; bnn=n; } } }
    printf("H=%ld R=%ld/%ld=%.9f m=%ld n=%ld d=%ld\n",H,bn,bd,(double)bn/bd,bm,bnn,bnn-bm); }
  return 0; }
