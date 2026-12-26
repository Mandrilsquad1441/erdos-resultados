// Program B for Erdos #1061 (written separately from A): different sigma sieve
// (smallest prime factor, multiplicative formula, 64-bit) and different loop
// structure: tiles (n-block, a-block); innermost loop runs over n for fixed a,
// comparing sa + sigma[n-a] == sigma[n], hits accumulated directly in cnt[n].
// usage: progB X tlo thi out.bin  : handles n-tiles with index in [tlo,thi) (tile = NB consecutive n)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define NB 4096
#define ABL 4096
int main(int argc,char**argv){
  long X=atol(argv[1]); long tlo=atol(argv[2]), thi=atol(argv[3]);
  uint32_t *spf=calloc(X+1,4);
  uint64_t *sg=calloc(X+1,8);
  for(long i=2;i<=X;i++) if(!spf[i]) for(long j=i;j<=X;j+=i) if(!spf[j]) spf[j]=(uint32_t)i;
  sg[1]=1;
  for(long n=2;n<=X;n++){
    long p=spf[n], m=n; uint64_t pw=1, sum=1;
    while(m%p==0){ m/=p; pw*=p; sum+=pw; }
    sg[n]=sum*sg[m];
  }
  int32_t *s=malloc((X+1)*4);
  for(long n=0;n<=X;n++){ if(sg[n]>0x7fffffffULL){fprintf(stderr,"overflow\n");return 1;} s[n]=(int32_t)sg[n]; }
  free(sg); free(spf);
  int32_t *cnt=calloc(X+1+NB,4);
  for(long t=tlo;t<thi;t++){
    long n0=t*NB+1, n1=n0+NB; if(n0>X) break; if(n1>X+1) n1=X+1;   // n in [n0,n1)
    long amax=(n1-2)/2;        // largest a with 2a < n for some n in tile (n<=n1-1)
    for(long a0=1;a0<=amax;a0+=ABL){
      long a1=a0+ABL; if(a1>amax+1) a1=amax+1;
      for(long a=a0;a<a1;a++){
        long ns=2*a+1; if(ns<n0) ns=n0;       // need n > 2a
        int32_t sa=s[a];
        const int32_t *u=s-a;                 // u[n]=s[n-a]
        for(long n=ns;n<n1;n++) cnt[n]+=((sa+u[n])==s[n]);
      }
    }
  }
  FILE*f=fopen(argv[4],"wb"); fwrite(cnt,4,X+1,f); fclose(f);
  unsigned long long S=0; for(long n=1;n<=X;n++) S+=(uint32_t)cnt[n];
  printf("X=%ld tiles [%ld,%ld) partial unordered sum=%llu\n",X,tlo,thi,S);
  return 0;
}
