/* Independent sample check for Erdos #1061 (Claude Opus 5.5, my own code; not derived from progA/progB).
   sigma by a divisor-sum sieve; for each sampled n: c(n) = #{1<=a<n/2 : s(a)+s(n-a)=s(n)},
   p(n) = same with gcd(a,n)=1.  Compares with the lane's per-n files (u32 little-endian, index n).
   Also recomputes S(x)=2*sum c, P(x)=2*sum p from those files at every multiple of 10^4.
   Usage: s1061 N c.u32 p.u32 nsample seed lo_block */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef uint32_t u32;
static u64 gcd(u64 a,u64 b){while(b){u64 t=a%b;a=b;b=t;}return a;}
static u64 rng=88172645463325252ULL; static u64 xs(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return rng;}
int main(int argc,char**argv){
  long N=atol(argv[1]); long ns=atol(argv[4]); rng^=(u64)atol(argv[5])*0x9E3779B97F4A7C15ULL; long blk=atol(argv[6]);
  u32 *s=calloc(N+1,4); for(long d=1;d<=N;d++) for(long m=d;m<=N;m+=d) s[m]+=d;
  u32 *C=malloc(4*(N+1)), *P=malloc(4*(N+1));
  FILE*f=fopen(argv[2],"rb"); if(fread(C,4,N+1,f)!=(size_t)(N+1)){fprintf(stderr,"short c file\n");return 1;} fclose(f);
  f=fopen(argv[3],"rb"); if(fread(P,4,N+1,f)!=(size_t)(N+1)){fprintf(stderr,"short p file\n");return 1;} fclose(f);
  /* sums */
  u64 Sc=0,Sp=0; FILE*o=fopen("sums_from_files.txt","w");
  for(long n=1;n<=N;n++){ Sc+=C[n]; Sp+=P[n]; if(n%10000==0) fprintf(o,"%ld %llu %llu\n",n,(unsigned long long)(2*Sc),(unsigned long long)(2*Sp)); }
  fclose(o);
  long checked=0,bad=0; long maxc=0,argmax=0;
  for(long k=0;k<ns+(N-blk+1);k++){
    long n = k<ns ? 3+(long)(xs()%(u64)(N-2)) : blk+(k-ns);
    if(n==6519370 && 0) {}
    u32 t=s[n]; long c=0,p=0;
    for(long a=1;2*a<n;a++) if(s[a]+s[n-a]==t){ c++; if(gcd(a,n)==1) p++; }
    checked++; if(c!=C[n]||p!=P[n]){ bad++; if(bad<10) printf("MISMATCH n=%ld mine c=%ld p=%ld file c=%u p=%u\n",n,c,p,C[n],P[n]); }
    if(c>maxc){maxc=c;argmax=n;}
  }
  { long n=6519370; u32 t=s[n]; long c=0; for(long a=1;2*a<n;a++) if(s[a]+s[n-a]==t) c++; printf("n=6519370: c=%ld (file %u)\n",c,C[n]); }
  printf("checked %ld values of n (%ld random, all of [%ld,%ld]); mismatches %ld\n",checked,ns,blk,N,bad);
  return 0;
}
