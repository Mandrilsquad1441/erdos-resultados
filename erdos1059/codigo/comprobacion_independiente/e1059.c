/* Independent count for Erdos #1059 (Claude Opus 5.5, my own code; not derived from conteo_a/b.c).
   E(x) = #{primes p <= x : p - k! is composite for every k >= 1 with k! < p}  (1 is not composite).
   Method: odd-only byte sieve in blocks of B odd numbers.  For a block of p values, the window
   [lo - 10!, lo + 2B) is sieved once (serves k <= 10); for each k >= 11 with k! < block end the
   window [lo - k!, lo - k! + 2B) is sieved separately.  Prints E, pi, sum p, sum p^2 (mod 2^64). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef int64_t i64; typedef uint64_t u64;
static int *bp; static int nbp;
static void sieve(i64 lo, i64 n, unsigned char *out){           /* out[i] = [lo+2i is prime], lo odd */
  memset(out,1,(size_t)n); i64 hi=lo+2*(n-1);
  for(int t=0;t<nbp;t++){ i64 q=bp[t], q2=q*q; if(q2>hi) break;
    i64 s = lo>q2? lo : q2; i64 r=s%q; i64 m = r? s+(q-r) : s; if(!(m&1)) m+=q;
    for(i64 j=(m-lo)/2;j<n;j+=q) out[j]=0; }
  for(i64 i=0;i<n && lo+2*i<=1;i++) out[i]=0;
}
int main(int argc,char**argv){
  i64 N=atoll(argv[1]); const i64 B=1<<22;
  i64 cps[64]; int ncp=0; for(i64 d=1000;d<=N;d*=10){ i64 c[3]={d,2*d,5*d}; for(int j=0;j<3;j++) if(c[j]>=1000000 && c[j]<=N) cps[ncp++]=c[j]; }
  /* sort checkpoints */ for(int a=0;a<ncp;a++)for(int b=a+1;b<ncp;b++) if(cps[b]<cps[a]){i64 t=cps[a];cps[a]=cps[b];cps[b]=t;}
  i64 r=1; while(r*r<=N) r++; r+=2;
  unsigned char *sm=calloc(r+1,1); bp=malloc(sizeof(int)*r); nbp=0;
  for(i64 i=2;i<=r;i++) if(!sm[i]){ if(i>2) bp[nbp++]=(int)i; for(i64 j=i*i;j<=r;j+=i) sm[j]=1; }
  i64 f[20]; f[0]=1; int K=1; for(K=1;K<20;K++){ f[K]=f[K-1]*K; if(f[K]>N) break; }   /* f[1..K-1] <= N */
  const i64 T=3628800; /* 10! */
  unsigned char *ext=malloc(B+T/2), *far[20]={0};
  for(int k=11;k<K;k++) far[k]=malloc(B);
  i64 E=1 /* not yet: p=2,3 handled below */, PI=0; u64 S1=0,S2=0; E=0;
  /* p = 2: 2-1 = 1 not composite -> excluded (strict). p = 3: 3-1 = 2 prime -> excluded. */
  PI=1; int cp=0;
  for(i64 lo=3; lo<=N; lo+=2*B){
    i64 n=B; if(lo+2*(n-1)>N) n=(N-lo)/2+1;
    sieve(lo-T, n+T/2, ext);
    for(int k=11;k<K;k++) if(f[k] < lo+2*(n-1)) sieve(lo-f[k], n, far[k]);
    for(i64 i=0;i<n;i++){ if(!ext[T/2+i]) continue; i64 p=lo+2*i;
      while(cp<ncp && p>cps[cp]){ printf("%lld E=%lld pi=%lld s1=%llu s2=%llu\n",(long long)cps[cp],(long long)E,(long long)PI,(unsigned long long)S1,(unsigned long long)S2); fflush(stdout); cp++; }
      PI++;
      if(p<5) continue;                       /* k=1: p-1 composite iff p>=5 */
      int ok=1;
      for(int k=2;k<K && f[k]<p;k++){ i64 v=p-f[k];
        if(v==1){ok=0;break;}
        int pr = (f[k]<=T) ? ext[T/2+i-f[k]/2] : far[k][i];
        if(pr){ok=0;break;} }
      if(ok){ E++; S1+=(u64)p; S2+=(u64)p*(u64)p; }
    }
  }
  while(cp<ncp){ printf("%lld E=%lld pi=%lld s1=%llu s2=%llu\n",(long long)cps[cp],(long long)E,(long long)PI,(unsigned long long)S1,(unsigned long long)S2); cp++; }
  return 0;
}
