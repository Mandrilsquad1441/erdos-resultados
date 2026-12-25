/* directC.c -- Erdos #377, program C: direct evaluation of f(n) for a list
 * of given n, from the definition via Kummer's criterion, for EVERY prime
 * p <= n (own segmented sieve of Eratosthenes, no reuse of A/B code):
 *     p does not divide C(2n,n)  <=>  every base-p digit of n is <= (p-1)/2.
 * For each n it accumulates
 *     W60(n)  = sum floor(2^60 / p)      (must equal programs A and B)
 *     W120(n) = sum floor(2^120 / p)     (128-bit; f(n) in [W120, W120+cnt) / 2^120)
 * and prints f(n) to 30 decimals, with the number of contributing primes and
 * the contributions from p <= sqrt(n) and p > sqrt(n).
 * usage: directC listfile   (one n per line; extra columns ignored)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef unsigned __int128 u128;

static void print_fix(u128 x, int shift_bits){ /* print x / 2^shift_bits with 30 decimals (truncated) */
  u128 ip = x >> shift_bits; u128 fr = x - (ip << shift_bits);
  printf("%llu.", (unsigned long long)ip);
  for(int i=0;i<30;i++){ fr*=10; u128 d=fr>>shift_bits; printf("%d",(int)d); fr-= d<<shift_bits; }
}

int main(int argc,char**argv){
  FILE *F=fopen(argv[1],"r"); if(!F){fprintf(stderr,"open\n");return 1;}
  u64 *ns=NULL; int m=0, cap=0; char line[256];
  while(fgets(line,sizeof line,F)){ u64 v=strtoull(line,0,10); if(!v) continue; if(m==cap){cap=cap?2*cap:64; ns=realloc(ns,8*cap);} ns[m++]=v; }
  fclose(F);
  u64 X=0; for(int i=0;i<m;i++) if(ns[i]>X) X=ns[i];
  u64 *w60=calloc(m,8), *cnt=calloc(m,8), *cntlo=calloc(m,8); u128 *w120=calloc(m,16), *w120lo=calloc(m,16);
  u64 *sq=malloc(8*m); for(int i=0;i<m;i++){ u64 s=(u64)sqrtl((long double)ns[i]); while(s*s>ns[i]) s--; while((s+1)*(s+1)<=ns[i]) s++; sq[i]=s; }
  const u128 S120=((u128)1)<<120; const u64 S60=1ULL<<60;
  /* base primes up to sqrt(X) */
  u64 R=(u64)sqrtl((long double)X)+2;
  unsigned char *c=calloc(R+1,1); u64 *bp=malloc(8*(R+1)); u64 nb=0;
  for(u64 i=2;i<=R;i++) if(!c[i]){ bp[nb++]=i; for(u64 j=i*i;j<=R;j+=i) c[j]=1; }
  const u64 SEG=1ULL<<21;
  unsigned char *s=malloc(SEG);
  u64 nprimes=0;
  for(u64 lo=2; lo<=X; lo+=SEG){
    u64 hi=lo+SEG-1; if(hi>X) hi=X;           /* segment [lo,hi] */
    memset(s,1,hi-lo+1);
    for(u64 t=0;t<nb;t++){ u64 p=bp[t]; if(p*p>hi) break;
      u64 st=(lo+p-1)/p*p; if(st<p*p) st=p*p;
      for(u64 j=st;j<=hi;j+=p) s[j-lo]=0; }
    for(u64 x=lo;x<=hi;x++) if(s[x-lo]){
      u64 p=x; nprimes++;
      u64 h=(p-1)/2; u64 w=S60/p; u128 ww=S120/p;
      for(int i=0;i<m;i++){
        u64 n=ns[i]; if(p>n) continue;
        /* all base-p digits of n <= h ? (literal digit loop) */
        u64 t=n; int ok=1;
        while(t){ if(t%p>h){ok=0;break;} t/=p; }
        if(ok){ w60[i]+=w; w120[i]+=ww; cnt[i]++; if(p<=sq[i]){ cntlo[i]++; w120lo[i]+=ww; } }
      }
    }
  }
  printf("# primes enumerated up to X=%llu: %llu\n",(unsigned long long)X,(unsigned long long)nprimes);
  for(int i=0;i<m;i++){
    printf("n=%llu good_primes=%llu (of which <=sqrt(n): %llu) W60=%llu f=",(unsigned long long)ns[i],(unsigned long long)cnt[i],(unsigned long long)cntlo[i],(unsigned long long)w60[i]);
    print_fix(w120[i],120); printf(" (+<%llu*2^-120)  part_p<=sqrt=",(unsigned long long)cnt[i]); print_fix(w120lo[i],120);
    printf("  part_p>sqrt="); print_fix(w120[i]-w120lo[i],120); printf("\n");
  }
  return 0;
}
