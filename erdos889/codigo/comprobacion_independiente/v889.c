/* Independent check for Erdos #889 (Claude Opus 5.5, my own code; not derived from engA.c/engB.c).
   By Lemma 1, v(n,k) = #{p prime : p | n+k, p > k}.  So v0(n) >= 3 iff some m = n+k (k >= 0) has three
   distinct prime factors all > k, i.e. iff some m >= n with omega(m) >= 3 has q3(m) > m - n, where q3(m)
   is the third largest distinct prime factor of m.  Each such m "covers" [m - q3(m) + 1, m].  Since
   q3(m) <= m^(1/3), only m <= n + m^(1/3) matter.  This program factors every m of a window with a
   segmented sieve (primes <= sqrt(max m); the cofactor left is 1 or a prime) and lists every n of
   [L, L+W) that is not covered, i.e. every n with v0(n) <= 2.   Usage: v889 L W   (prints uncovered n) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
int main(int argc,char**argv){
  u64 L=strtoull(argv[1],0,10), W=strtoull(argv[2],0,10);
  u64 top=L+W; u64 K=(u64)cbrtl((long double)(top+1000))+3;
  u64 M=top+K; u64 r=(u64)sqrtl((long double)M)+2;
  char*sm=calloc(r+1,1); u64*pr=malloc(sizeof(u64)*(r/2+10)); u64 np=0;
  for(u64 i=2;i<=r;i++) if(!sm[i]){ pr[np++]=i; for(u64 j=i*i;j<=r;j+=i) sm[j]=1; }
  const u64 S=1<<20; u64 SEG=S+K;
  u64 *rem=malloc(8*SEG), *a=malloc(8*SEG), *b=malloc(8*SEG), *c=malloc(8*SEG); unsigned char*om=malloc(SEG);
  u64 uncovered=0, done=0;
  for(u64 A=L; A<top; A+=S){
    u64 nA = (top-A<S)? top-A : S;          /* n in [A, A+nA) */
    u64 m0=A, cnt=nA+K;                     /* m in [A, A+nA+K) */
    for(u64 i=0;i<cnt;i++){ rem[i]=m0+i; a[i]=b[i]=c[i]=0; om[i]=0; }
    for(u64 t=0;t<np;t++){ u64 p=pr[t]; u64 st=(m0%p)? p-(m0%p) : 0;
      for(u64 i=st;i<cnt;i+=p){ if(rem[i]==0) continue; do rem[i]/=p; while(rem[i]%p==0);
        c[i]=b[i]; b[i]=a[i]; a[i]=p; om[i]++; } }
    for(u64 i=0;i<cnt;i++){ if(rem[i]>1){ c[i]=b[i]; b[i]=a[i]; a[i]=rem[i]; om[i]++; } }
    /* sweep right to left: best = min start over m >= n within the window */
    u64 best=UINT64_MAX;
    for(u64 i=cnt; i-- > 0; ){
      u64 m=m0+i;
      if(om[i]>=3 && m>=1){ u64 s=m-c[i]+1; if(s<best) best=s; }
      if(i<nA){ u64 n=m; if(!(best<=n)){ printf("%llu\n",(unsigned long long)n); uncovered++; } }
    }
    done+=nA;
  }
  fprintf(stderr,"range [%llu,%llu): %llu values, uncovered %llu\n",(unsigned long long)L,(unsigned long long)top,(unsigned long long)done,(unsigned long long)uncovered);
  return 0;
}
