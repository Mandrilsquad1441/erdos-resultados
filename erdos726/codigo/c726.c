/* c726.c -- brute force: for every n<=M, literal definition: loop over primes p<=n,
   test 2*(n mod p) > p. Outputs, per n: S_fl (sum of fl(1/p) scaled 2^92), H_fl, C(n),
   and A(n)=sum floor(2^100/p), B(n)=sum_{p<=n} floor(2^100/p), pi(n). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 U;
static U vfl(uint64_t p){ double d=1.0/(double)p; uint64_t b; memcpy(&b,&d,8); uint64_t m=(b&((1ULL<<52)-1))|(1ULL<<52); int e=(int)((b>>52)&0x7ff)-1075; return ((U)m)<<(e+92); }
static void p128(U x){ char s[50]; int k=49; s[k]=0; if(!x) s[--k]='0'; while(x){ s[--k]='0'+(int)(x%10); x/=10; } fputs(s+k,stdout); }
int main(int argc,char**argv){
  uint64_t M=strtoull(argv[1],0,10);
  char *c=calloc(M+1,1); uint64_t *pr=malloc(8*(M/2+10)); int np=0;
  for(uint64_t i=2;i<=M;i++){ if(!c[i]){ pr[np++]=i; for(uint64_t j=i*i;j<=M;j+=i) c[j]=1; } }
  for(uint64_t n=1;n<=M;n++){
    U S=0,H=0,A=0,B=0; uint64_t C=0,pi=0; U Q=((U)1)<<100;
    for(int k=0;k<np && pr[k]<=n;k++){ uint64_t p=pr[k]; pi++; H+=vfl(p); B+= Q/p;
      if (2*(n%p) > p){ S+=vfl(p); A+=Q/p; C++; } }
    printf("%llu ",(unsigned long long)n); p128(S); printf(" "); p128(H); printf(" %llu ",(unsigned long long)C); p128(A); printf(" "); p128(B); printf(" %llu\n",(unsigned long long)pi);
  }
  return 0;
}
