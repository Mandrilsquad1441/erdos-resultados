/* census828.c -- all (a,n) with 1<=a<=A, 1<=n<=N, phi(n) | n+a.  Segmented sieve:
   for each n keep rem (n with small primes divided out) and phi (product over found prime powers).
   Leftover rem>1 is a prime > sqrt(N). Output lines: a n phi omega  */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#define SEGL (1<<18)
int main(int argc,char**argv){
  uint64_t N=strtoull(argv[1],0,10); int A=atoi(argv[2]);
  uint64_t lim=(uint64_t)sqrtl((long double)N)+1;
  char*c=calloc(lim+1,1); uint32_t*pr=malloc(4*(lim/2+10)); int np=0;
  for(uint64_t i=2;i<=lim;i++) if(!c[i]){ pr[np++]=i; for(uint64_t j=i*i;j<=lim;j+=i) c[j]=1; }
  uint64_t *rem=malloc(8*SEGL), *ph=malloc(8*SEGL); uint8_t *om=malloc(SEGL);
  uint64_t hits=0; uint64_t cnt[1024]={0};
  for(uint64_t L=1; L<=N; L+=SEGL){
    uint64_t len = (N-L+1<SEGL)? N-L+1 : SEGL, H=L+len-1;
    for(uint64_t i=0;i<len;i++){ rem[i]=L+i; ph[i]=1; om[i]=0; }
    for(int k=0;k<np;k++){ uint64_t p=pr[k]; if(p*p>H) break;
      uint64_t s = ((L+p-1)/p)*p;
      for(uint64_t m=s;m<=H;m+=p){ uint64_t i=m-L; uint64_t r=rem[i]/p, f=p-1; while(r%p==0){ r/=p; f*=p; } rem[i]=r; ph[i]*=f; om[i]++; }
    }
    for(uint64_t i=0;i<len;i++){
      uint64_t n=L+i, f=ph[i]; int w=om[i];
      if(rem[i]>1){ f*=rem[i]-1; w++; }
      uint64_t r = n % f;               /* need a == -n mod f, 1<=a<=A */
      uint64_t a0 = (f - r) % f; if(a0==0) a0=f;
      for(uint64_t a=a0; a<=(uint64_t)A; a+=f){ printf("%llu %llu %llu %d\n",(unsigned long long)a,(unsigned long long)n,(unsigned long long)f,w); hits++; cnt[a]++; }
    }
  }
  fprintf(stderr,"N=%llu A=%d hits=%llu\n",(unsigned long long)N,A,(unsigned long long)hits);
  return 0;
}
