/* Prime counts for the lower-bound data: for each H on the command line prints
   H  s=pi(H-1)-pi(ceil(H/2)-1)  pi0=pi(floor(H/2))  pi(H)
   Segmented odd-only Eratosthenes, one thread.  usage: picount H1 H2 ... (each <= 1e12) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){ int k=argc-1; u64 *H=malloc(k*8); for(int i=0;i<k;i++) H[i]=strtoull(argv[i+1],0,10);
  /* checkpoints: H-1, ceil(H/2)-1, floor(H/2), H */
  int nq=4*k; u64 *q=malloc(nq*8), *qs=malloc(nq*8); for(int i=0;i<k;i++){ q[4*i]=H[i]-1; q[4*i+1]=(H[i]+1)/2-1; q[4*i+2]=H[i]/2; q[4*i+3]=H[i]; }
  memcpy(qs,q,nq*8); qsort(qs,nq,8,cmpu); u64 X=qs[nq-1];
  u64 r=1; while((r+1)*(r+1)<=X) r++;
  char *sm=calloc(r+1,1); u64 *pr=malloc(8*(r+1)); u64 np=0;
  for(u64 i=2;i<=r;i++) if(!sm[i]){ pr[np++]=i; for(u64 j=i*i;j<=r;j+=i) sm[j]=1; }
  u64 *cnt=calloc(nq,8); /* cnt for sorted checkpoints */
  const u64 SEG=1<<22; char *seg=malloc(SEG);
  u64 count=0; int qi=0; /* count = #primes <= current position */
  while(qi<nq && qs[qi]<2){ cnt[qi++]=0; }
  /* handle prime 2 */
  /* segment over odd numbers: index i <-> lo+2i */
  for(u64 lo=1; lo<=X && qi<nq; lo+=2*SEG){ u64 hi=lo+2*SEG-2; if(hi>X) hi=X; if(!(hi&1)) hi--; u64 len=(hi-lo)/2+1;
    memset(seg,1,len); if(lo==1) seg[0]=0;
    for(u64 j=1;j<np;j++){ u64 p=pr[j]; if(p*p>hi) break; u64 st=p*p; if(st<lo){ st=(lo+p-1)/p*p; if(!(st&1)) st+=p; }
      for(u64 x=st;x<=hi;x+=2*p) seg[(x-lo)/2]=0; }
    for(u64 i=0;i<len;i++){ u64 x=lo+2*i;
      while(qi<nq && qs[qi]<x){ cnt[qi]=count+(qs[qi]>=2); qi++; }
      if(seg[i]) count++; }
  }
  while(qi<nq){ cnt[qi]=count+(qs[qi]>=2); qi++; }
  for(int i=0;i<k;i++){ u64 v[4]; for(int t=0;t<4;t++){ for(int j=0;j<nq;j++) if(qs[j]==q[4*i+t]){ v[t]=cnt[j]; break; } }
    printf("%llu %llu %llu %llu\n",(unsigned long long)H[i],(unsigned long long)(v[0]-v[1]),(unsigned long long)v[2],(unsigned long long)v[3]); }
  return 0; }
