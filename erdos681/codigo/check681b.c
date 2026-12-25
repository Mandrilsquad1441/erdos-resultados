// check681b.c -- second, independent exhaustive checker for Erdos #681 (different method).
// Primes p in [lo,hi) from a plain segmented bit sieve; for each p and each odd k>=3 with
// k^4 < n+k (n=p-1): trial division of m=n+k by the primes q<=k^2 (smallest first);
// if none divides, m is a witness unless m is prime (deterministic Miller-Rabin, 12 bases).
// Prints "BAD p" for every prime p with no witness, then a summary on stderr.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 mulmod(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 powmod(u64 a,u64 e,u64 m){ u64 r=1; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static int isprime_mr(u64 n){
  static const u64 B[12]={2,3,5,7,11,13,17,19,23,29,31,37};
  if(n<2) return 0;
  for(int i=0;i<12;i++){ if(n%B[i]==0) return n==B[i]; }
  u64 d=n-1; int s=0; while(!(d&1)){ d>>=1; s++; }
  for(int i=0;i<12;i++){
    u64 x=powmod(B[i],d,n); if(x==1||x==n-1) continue;
    int ok=0; for(int r=1;r<s;r++){ x=mulmod(x,x,n); if(x==n-1){ok=1;break;} }
    if(!ok) return 0;
  }
  return 1;
}
int main(int argc,char**argv){
  u64 lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10); if(lo<3) lo=3;
  u64 K=1; while((K+1)*(K+1)*(K+1)*(K+1) < hi+K+1) K++;
  u64 Q = (K+2)*(K+2);                       // primes up to K^2 for trial division
  u64 B = (u64)sqrtl((long double)hi)+2; if(B<Q) B=Q;
  char *c=calloc(B+1,1); u64 np=0; for(u64 i=2;i<=B;i++) if(!c[i]){ np++; for(u64 j=i*i;j<=B;j+=i) c[j]=1; }
  u64 *pr=malloc(np*8); u64 t=0; for(u64 i=2;i<=B;i++) if(!c[i]) pr[t++]=i; free(c);
  const u64 L=1u<<24; unsigned char *seg=malloc(L);
  u64 nprime=0,nbad=0;
  for(u64 A=lo; A<hi; A+=L){
    u64 E=A+L; if(E>hi) E=hi; memset(seg,1,E-A);
    for(u64 i=0;i<np;i++){ u64 q=pr[i]; if(q*q>=E) break; u64 s=(A+q-1)/q*q; if(s<q*q) s=q*q; for(u64 j=s;j<E;j+=q) seg[j-A]=0; }
    for(u64 p=(A|1); p<E; p+=2){
      if(!seg[p-A]) continue; nprime++;
      u64 n=p-1; int good=0;
      for(u64 k=3; k*k*k*k < n+k; k+=2){
        u64 m=n+k, kk=k*k; int killed=0;
        for(u64 i=1;i<np && pr[i]<=kk;i++){ if(m%pr[i]==0){ killed=1; break; } }  // pr[0]=2 skipped: m odd
        if(killed) continue;
        if(isprime_mr(m)) continue;          // n+k prime: not composite, not a witness
        good=1; break;                       // composite with lpf > k^2
      }
      if(!good){ nbad++; printf("BAD %llu\n",(unsigned long long)p); }
    }
  }
  fprintf(stderr,"lo=%llu hi=%llu primes=%llu bad=%llu\n",(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)nprime,(unsigned long long)nbad);
  return 0;
}
