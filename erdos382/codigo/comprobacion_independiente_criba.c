// count bad intervals of 3 and 4 consecutive integers with first element u < L, from a largest-prime-factor sieve
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){ long L=atol(argv[1]), M=L+4; unsigned *lp=calloc(M,4); unsigned char *ex=calloc(M,1);
  for(long p=2;p<M;p++) if(!lp[p]) for(long m=p;m<M;m+=p) lp[m]=p;      // lp = largest prime factor (last write wins)
  for(long m=2;m<M;m++){ long p=lp[m], t=m, e=0; while(t%p==0){t/=p;e++;} ex[m]=e>=2; }
  long c3=0,c4=0; long first4=0;
  for(long u=2;u<L;u++){ for(int w=3;w<=4;w++){ long q=0; for(int i=0;i<w;i++) if(lp[u+i]>q) q=lp[u+i];
      int cnt=0; for(int i=0;i<w;i++){ long t=u+i; while(t%q==0){t/=q;cnt++;} } if(cnt>=2){ if(w==3)c3++; else {c4++; if(!first4) first4=u;} } } }
  printf("L=%ld bad triples %ld, bad 4-tuples %ld, first 4-tuple starts at %ld\n",L,c3,c4,first4); return 0; }
