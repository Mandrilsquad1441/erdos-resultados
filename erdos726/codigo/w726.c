/* w726.c -- direct recomputation from the literal definition at given points n (no telescoping):
   sweep all primes p <= max n (segmented Eratosthenes), and for each target n >= p add
   floor(2^100/p) to A(n) if 2*(n mod p) > p (C(n)++), and to B(n) always (pi(n)++). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 U;
static void p128(U x){ char s[50]; int k=49; s[k]=0; if(!x) s[--k]='0'; while(x){ s[--k]='0'+(int)(x%10); x/=10; } fputs(s+k,stdout); }
int main(int argc,char**argv){
  uint64_t T[4096]; int nt=0; unsigned long long x; FILE*f=fopen(argv[1],"r"); while(fscanf(f,"%llu",&x)==1) T[nt++]=x; fclose(f);
  uint64_t mx=0; for(int i=0;i<nt;i++) if(T[i]>mx) mx=T[i];
  U *A=calloc(nt,sizeof(U)), *B=calloc(nt,sizeof(U)); uint64_t *C=calloc(nt,8), *PI=calloc(nt,8);
  const U Q=((U)1)<<100;
  uint64_t r=(uint64_t)sqrtl((long double)mx)+1; char*cs=calloc(r+1,1); uint64_t*sp=malloc(8*(r+1)); int ns=0;
  for(uint64_t i=2;i<=r;i++) if(!cs[i]){ sp[ns++]=i; for(uint64_t j=i*i;j<=r;j+=i) cs[j]=1; }
  const uint64_t SEG=1<<22; char*seg=malloc(SEG);
  for(uint64_t lo=2; lo<=mx; lo+=SEG){
    uint64_t hi=lo+SEG-1; if(hi>mx) hi=mx; memset(seg,1,hi-lo+1);
    for(int k=0;k<ns;k++){ uint64_t p=sp[k]; if(p*p>hi) break; uint64_t s=((lo+p-1)/p)*p; if(s<p*p) s=p*p; for(uint64_t m=s;m<=hi;m+=p) seg[m-lo]=0; }
    for(uint64_t m=lo;m<=hi;m++) if(seg[m-lo]){
      U w=Q/m;
      for(int i=0;i<nt;i++) if(T[i]>=m){ B[i]+=w; PI[i]++; if(2*(T[i]%m)>m){ A[i]+=w; C[i]++; } }
    }
  }
  for(int i=0;i<nt;i++){ printf("W %llu ",(unsigned long long)T[i]); p128(A[i]); printf(" "); p128(B[i]); printf(" %llu %llu\n",(unsigned long long)C[i],(unsigned long long)PI[i]); }
  return 0;
}
