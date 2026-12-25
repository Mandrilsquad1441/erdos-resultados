// fam_census.c -- Program B for Erdos #826, constant C = 3 (independent of tau_census.c).
// Uses Lemma 1 (write-up): for n >= 100, tau(n+1) <= 3 and tau(n+2) <= 6 hold iff
//   F1: n+1 prime and (n+2)/2 an odd prime,      F2: n+1 prime and (n+2)/4 an odd prime,
//   F3: n+1 prime and n+2 = 2q^2, q odd prime,   F4: n+1 = p^2, p prime, and tau(n+2) <= 6.
// n <= 99 are checked by brute force.  Candidates come from segmented odd-only
// Eratosthenes sieves; tau(n+k) (k >= 2 where needed) is computed by trial division with a
// shrinking cube-root bound plus a deterministic Miller-Rabin test of the cofactor.
// Every candidate is tested for k = 1..KC (KC = 2560 suffices for n <= 1e12, Lemma 2).
// Output: SURV3 j=1..40 (j=1 counted as in tau_census: tau(n+1)<=3) restricted to n>=100
// plus brute part, and SOL3 lines.
// Usage: ./fam_census N0 N1     or     ./fam_census -list < numbers.txt (certifies each n)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
#define KC 2560
#define JT 40
static uint32_t *sp; static int nsp; // primes up to 1e6+
static u64 mulmod(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 powmod(u64 a,u64 e,u64 m){ u64 r=1; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static int isprime64(u64 n){
  if(n<2) return 0; static const u64 B[12]={2,3,5,7,11,13,17,19,23,29,31,37};
  for(int i=0;i<12;i++){ if(n==B[i]) return 1; if(n%B[i]==0) return 0; }
  u64 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(int i=0;i<12;i++){ u64 x=powmod(B[i],d,n); if(x==1||x==n-1) continue; int ok=0; for(int r=1;r<s;r++){ x=mulmod(x,x,n); if(x==n-1){ok=1;break;} } if(!ok) return 0; }
  return 1;
}
static u64 isqrt64(u64 n){ u64 r=(u64)sqrtl((long double)n); while(r*r>n) r--; while((r+1)*(r+1)<=n) r++; return r; }
// returns tau(m) if tau(m) <= lim, else 0 (early abort)
static unsigned tau_upto(u64 m, unsigned lim){
  unsigned t=1; u64 c=m;
  for(int i=0;i<nsp;i++){
    u64 p=sp[i]; if(p*p*p>c) break;
    if(c%p==0){ int e=0; do{ c/=p; e++; }while(c%p==0); t*=(e+1); if(t*(c>1?2u:1u)>lim) return 0; }
  }
  if(c>1){
    u64 s=isqrt64(c);
    if(s*s==c) t*=3; else if(isprime64(c)) t*=2; else t*=4;
  }
  return t<=lim ? t : 0;
}
static u64 surv[JT+1]; static u64 nsol=0;
static void test(u64 n){ // full test k=1..KC
  for(int k=1;k<=KC;k++){
    unsigned t=tau_upto(n+k, 3u*k);
    if(!t) return;
    if(k<=JT) surv[k]++;
  }
  nsol++; printf("SOL3 %llu\n",n);
}
// segmented odd sieve: mark[i] = 1 if (lo+2i) composite, lo odd; numbers in [lo, hi]
static void oddsieve(u64 lo, u64 hi, uint8_t*mk){
  u64 cnt=(hi-lo)/2+1; memset(mk,0,cnt);
  for(int i=1;i<nsp;i++){ u64 p=sp[i]; if(p*p>hi) break;
    u64 st=p*p; if(st<lo){ st=((lo+p-1)/p)*p; } if(!(st&1)) st+=p; // odd multiple
    for(u64 x=st;x<=hi;x+=2*p) mk[(x-lo)/2]=1; }
  if(lo==1) mk[0]=1; // 1 is not prime
}
int main(int argc,char**argv){
  if(argc>=2 && !strcmp(argv[1],"-list")){ // certify a list of n (stdin): tau(n+k) <= 3k for k=1..KC
    u64 mx=0, n, cnt=0; u64 *v=malloc(sizeof(u64)*2000000);
    while(scanf("%llu",&n)==1){ v[cnt++]=n; if(n>mx) mx=n; }
    u64 lim=isqrt64(mx+KC+10)+10; if(lim<1100000) lim=1100000;
    { char*c=calloc(lim+1,1); sp=malloc(sizeof(uint32_t)*(lim/2+10)); nsp=0; for(u64 i=2;i<=lim;i++) if(!c[i]){ sp[nsp++]=(uint32_t)i; for(u64 j=i*i;j<=lim;j+=i) c[j]=1; } free(c); }
    for(u64 i=0;i<cnt;i++) test(v[i]);
    printf("LIST tested=%llu certified=%llu\n",cnt,nsol); return 0;
  }
  u64 N0=strtoull(argv[1],0,10), N1=strtoull(argv[2],0,10);
  u64 lim=isqrt64(N1+KC+10)+10; if(lim<1100000) lim=1100000;
  { char*c=calloc(lim+1,1); sp=malloc(sizeof(uint32_t)*(lim/2+10)); nsp=0; for(u64 i=2;i<=lim;i++) if(!c[i]){ sp[nsp++]=(uint32_t)i; for(u64 j=i*i;j<=lim;j+=i) c[j]=1; } free(c); }
  // brute part n <= 99
  for(u64 n=N0;n<=N1 && n<=99;n++){ test(n); }
  u64 A0 = N0<100?100:N0; // families for n >= 100, i.e. n in [A0, N1]
  if(A0<=N1){
    const u64 SEG=1u<<24; uint8_t*m1=malloc(SEG/2+8), *m2=malloc(SEG/4+8), *m3=malloc(SEG/8+8);
    for(u64 A=A0; A<=N1; A+=SEG){
      u64 B=A+SEG-1; if(B>N1) B=N1;
      // n even, n in [A,B]: n+1 odd in [A+1,B+1]
      u64 lo1=(A+1)|1, hi1=B+1; if(!(hi1&1)) hi1--;
      oddsieve(lo1,hi1,m1);
      // F1: q=(n+2)/2 odd => n = 2q-2 ; q in [ (A+2)/2 , (B+2)/2 ]
      u64 qlo=(A+2+1)/2, qhi=(B+2)/2; if(!(qlo&1)) qlo++; if(!(qhi&1)) qhi--;
      if(qlo<=qhi){ oddsieve(qlo,qhi,m2);
        for(u64 q=qlo;q<=qhi;q+=2){ if(m2[(q-qlo)/2]) continue; u64 n=2*q-2; if(n<A||n>B) continue; u64 p=n+1; if(m1[(p-lo1)/2]) continue; test(n); } }
      // F2: q=(n+2)/4 odd => n = 4q-2
      u64 rlo=(A+2+3)/4, rhi=(B+2)/4; if(!(rlo&1)) rlo++; if(!(rhi&1)) rhi--;
      if(rlo<=rhi){ oddsieve(rlo,rhi,m3);
        for(u64 q=rlo;q<=rhi;q+=2){ if(m3[(q-rlo)/2]) continue; u64 n=4*q-2; if(n<A||n>B) continue; u64 p=n+1; if(m1[(p-lo1)/2]) continue; test(n); } }
    }
    // F3: n = 2q^2-2, q odd prime, n+1 = 2q^2-1 prime
    for(int i=1;i<nsp;i++){ u64 q=sp[i]; u64 n=2*q*q-2; if(n>N1) break; if(n<A0) continue; if(isprime64(n+1)) test(n); }
    // F4: n = p^2-1
    for(int i=0;i<nsp;i++){ u64 p=sp[i]; u64 n=p*p-1; if(n>N1) break; if(n<A0) continue; test(n); }
  }
  printf("RANGE %llu %llu\n",N0,N1);
  printf("SURV3"); for(int j=1;j<=JT;j++) printf(" %llu",surv[j]); printf("\n");
  printf("NSOL3 %llu\n",nsol);
  return 0;
}
