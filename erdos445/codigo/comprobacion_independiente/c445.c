/* Coordinator's own check for Erdős #445 (written without reading cadena445.c / raices445.c).
   For every odd prime p in [lo,hi], with W = floor(p^0.805) (computed with a 1e-9 safety margin, so W may be 1 too small,
   which only makes the check harder), certify  m(p) <= W, i.e. every block of W consecutive integers contains a,b with ab = 1 mod p:
   - p < EXACT: full inverse table; with E(t) = min{max(x,x') : min(x,x') >= t} (x' the inverse in [1,p-1]),
     check E(t) <= t+W-1 for all 2 <= t <= p-1 (blocks starting at 1 or p contain 1 or p+1).
   - otherwise a chain (s_0,e_0)=(1,1), ..., (p-1,p-1) with s_{i+1} > s_i and e_{i+1} <= s_i + W (chain lemma, re-proved by me).
     Search rule (mine): from start s, scan x downward from s+W in batches of 64 (Montgomery batch inversion) and accept the first x
     whose inverse x' also lies in [s+2W/3, s+W]; every accepted pair is re-checked by a direct product.  If that window has
     no pair, fall back to any pair inside (s, s+W]; if none, report the prime as FAILED. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
typedef uint64_t u64; typedef int64_t i64;
static u64 inv1(u64 a,u64 p){ i64 t=0,nt=1; i64 r=(i64)p,nr=(i64)(a%p); while(nr){ i64 q=r/nr,tmp; tmp=t-q*nt;t=nt;nt=tmp; tmp=r-q*nr;r=nr;nr=tmp; } if(r!=1) return 0; if(t<0)t+=(i64)p; return (u64)t; }
static void batchinv(const u64*x,u64*out,int n,u64 p){ u64 pre[64]; u64 acc=1; for(int i=0;i<n;i++){ pre[i]=acc; acc=acc*x[i]%p; } u64 ia=inv1(acc,p);
  for(int i=n-1;i>=0;i--){ out[i]=ia*pre[i]%p; ia=ia*x[i]%p; } }
static long ninv=0;
/* search x in [lo..hi] descending, accept if inverse in [ylo,yhi]; returns x or 0 */
static u64 search(u64 hi,u64 lo,u64 ylo,u64 yhi,u64 p,u64*yout){ u64 xs[64],ys[64];
  for(u64 top=hi; top>=lo && top>0; ){ int n=0; while(n<64 && top-(u64)n>=lo) { xs[n]=top-n; n++; } batchinv(xs,ys,n,p); ninv+=n;
    for(int i=0;i<n;i++){ if(ys[i]>=ylo && ys[i]<=yhi){ if(xs[i]*ys[i]%p!=1){ fprintf(stderr,"BAD INVERSE p=%llu\n",(unsigned long long)p); exit(9);} *yout=ys[i]; return xs[i]; } }
    if(top<lo+(u64)n) break; top-=n; }
  return 0; }
static u64 Wof(u64 p){ long double w=powl((long double)p,0.805L)-1e-9L; return (u64)floorl(w); }
int main(int argc,char**argv){ u64 lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10); u64 EXACT=argc>3?strtoull(argv[3],0,10):20000;
  /* odd-only sieve up to hi */
  u64 nb=hi/2+1; uint8_t *comp=calloc(nb+1,1); for(u64 i=1;(2*i+1)*(2*i+1)<=hi;i++) if(!comp[i]){ u64 q=2*i+1; for(u64 j=(q*q)/2;j<=nb;j+=q) comp[j]=1; }
  long cnt=0,byexact=0,bychain=0,fails=0,fallbacks=0; u64 *invt=NULL; u64 *E=NULL; long steps=0;
  for(u64 p=(lo<3?3:(lo|1)); p<=hi; p+=2){ if(comp[p/2]) continue; cnt++; u64 W=Wof(p);
    if(W<2){ printf("p=%llu W<2\n",(unsigned long long)p); fails++; continue; }
    if(p<EXACT){ invt=realloc(invt,sizeof(u64)*(p+1)); E=realloc(E,sizeof(u64)*(p+2)); invt[1]=1; for(u64 i=2;i<p;i++) invt[i]=(p-(p/i)*invt[p%i]%p)%p;
      for(u64 t=0;t<=p+1;t++) E[t]=~0ULL;
      for(u64 x=1;x<p;x++){ u64 y=invt[x]; if(x*y%p!=1){ fprintf(stderr,"inv table bad\n"); exit(9);} u64 a=x<y?x:y,b=x<y?y:x; if(b<E[a]) E[a]=b; }
      for(u64 t=p-1;t>=1;t--) if(E[t+1]<E[t]) E[t]=E[t+1];
      int ok=1; for(u64 t=2;t<=p-1;t++) if(E[t]>t+W-1){ ok=0; break; }
      if(ok) byexact++; else { printf("FAILED exact p=%llu W=%llu\n",(unsigned long long)p,(unsigned long long)W); fails++; }
      continue; }
    u64 s=1; int ok=1;
    while(s+W<p-1){ u64 y=0; u64 a=s+(2*W)/3; u64 x=search(s+W,a,a,s+W,p,&y);
      if(!x){ fallbacks++; x=search(s+W,s+1,s+1,s+W,p,&y); }
      if(!x){ ok=0; break; }
      u64 na=x<y?x:y; if(na<=s){ ok=0; break; } s=na; steps++; }
    if(ok) bychain++; else { printf("FAILED chain p=%llu W=%llu at s=%llu\n",(unsigned long long)p,(unsigned long long)W,(unsigned long long)s); fails++; }
  }
  printf("range [%llu,%llu]: odd primes=%ld certified_exact=%ld certified_chain=%ld FAILED=%ld fallbacks=%ld chain_steps=%ld inverses=%ld\n",
     (unsigned long long)lo,(unsigned long long)hi,cnt,byexact,bychain,fails,fallbacks,steps,ninv);
  return fails?1:0; }
