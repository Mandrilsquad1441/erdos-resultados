// sieve681.c -- Erdos #681: exhaustive search of "bad" primes p in [lo,hi).
// n = p-1 is an exception (no k>=1 with n+k composite and lpf(n+k) > k^2)
// iff p is prime and for every odd k>=3 with k^4 < n+k, n+k is prime or lpf(n+k) <= k^2.
// (n+1 composite => k=1 works; n even => even k are killed by 2.)
// Method: segmented sieve over odd m storing S[m] = ceil(sqrt(lpf(m))) (0 if m prime).
// Witness at shift k  <=>  S[n+k] != 0 && S[n+k] > k.
// Output: one line "BAD p" per bad prime, then a summary; also least-witness records.
// Usage: sieve681 lo hi [recfile]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

typedef uint64_t u64;
static u64 isqrt_u64(u64 x){ u64 r=(u64)sqrtl((long double)x); while(r*r>x) r--; while((r+1)*(r+1)<=x) r++; return r; }

int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"usage: lo hi\n");return 1;}
  u64 lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10);
  if(lo<3) lo=3;
  // KMAX: largest odd k with k^4 < hi + k  (plus margin)
  u64 KMAX=1; while((KMAX+1)*(KMAX+1)*(KMAX+1)*(KMAX+1) < hi + KMAX+1) KMAX++;
  KMAX += 4;
  u64 top = hi + KMAX + 4;               // sieve up to here
  u64 B = isqrt_u64(top)+1;              // sieving primes up to B
  // small sieve for primes <= B
  char *cmp = calloc(B+1,1); u64 np=0;
  for(u64 i=2;i<=B;i++){ if(!cmp[i]){ np++; for(u64 j=i*i;j<=B;j+=i) cmp[j]=1; } }
  uint32_t *pr = malloc(np*sizeof(uint32_t)); uint16_t *sq = malloc(np*sizeof(uint16_t)); u64 c=0;
  for(u64 i=3;i<=B;i++) if(!cmp[i]){ pr[c]=(uint32_t)i; u64 s=isqrt_u64(i); if(s*s<i) s++; sq[c]=(uint16_t)s; c++; }
  np=c; free(cmp);
  const u64 SEG = 1u<<22;                // odd numbers per segment (core part)
  const u64 EXT = SEG + KMAX/2 + 8;      // extended length (odd numbers)
  uint16_t *S = malloc(EXT*sizeof(uint16_t));
  u64 A = lo | 1;                        // first odd number of segment
  u64 nprimes=0, nbad=0, maxbadshiftcnt=0;
  u64 reck=0; // record least witness k
  FILE *rf = (argc>3)? fopen(argv[3],"w"):NULL;
  u64 kwhist[4096]; memset(kwhist,0,sizeof kwhist);
  while(A < hi){
    u64 Aend = A + 2*EXT;              // exclusive bound (odd numbers A, A+2, ..., < Aend)
    memset(S,0,EXT*sizeof(uint16_t));
    // decreasing order of primes, unconditional stores => final value = s(lpf)
    for(long long t=(long long)np-1;t>=0;t--){
      u64 q=pr[t]; u64 qq=q*q; if(qq>=Aend) continue;
      u64 st = qq;
      if(st < A){ u64 r = A % q; st = r? A + (q-r) : A; if(!(st&1)) st += q; }
      uint16_t v=sq[t];
      for(u64 i=(st-A)>>1; i<EXT; i+=q) S[i]=v;
    }
    // examine primes p in [A, min(A+2*SEG, hi))
    u64 pend = A + 2*SEG; if(pend>hi) pend=hi;
    for(u64 p=A; p<pend; p+=2){
      u64 ip=(p-A)>>1;
      if(S[ip]) continue;               // composite
      nprimes++;
      u64 n=p-1; u64 k=3; int good=0;
      for(;;k+=2){
        if(k*k*k*k >= n+k) break;       // no witness possible beyond
        uint16_t s=S[ip+((k-1)>>1)];    // m = p+k-1 = A + 2*(ip + (k-1)/2)
        if(s && s>k){ good=1; break; }
      }
      if(good){ if(k<4096) kwhist[k]++; if(k>reck){ reck=k; if(rf){fprintf(rf,"REC n=%llu k=%llu\n",(unsigned long long)n,(unsigned long long)k); fflush(rf);} } }
      else { nbad++; printf("BAD %llu\n",(unsigned long long)p); }
    }
    A += 2*SEG;
  }
  fflush(stdout);
  fprintf(stderr,"lo=%llu hi=%llu KMAX=%llu B=%llu primes=%llu bad=%llu maxLeastWitness=%llu\n",
    (unsigned long long)lo,(unsigned long long)hi,(unsigned long long)KMAX,(unsigned long long)B,
    (unsigned long long)nprimes,(unsigned long long)nbad,(unsigned long long)reck);
  if(rf){ for(int k=0;k<4096;k++) if(kwhist[k]) fprintf(rf,"HIST k=%d count=%llu\n",k,(unsigned long long)kwhist[k]); fclose(rf);}
  (void)maxbadshiftcnt;
  return 0;
}
