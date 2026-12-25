// sieve_omega.c -- Program D2 (dense part, method 2: segmented sieve).
// Computes omega(m) for every 1 <= m <= Y by a segmented sieve (distinct
// prime count from primes <= sqrt(Y), plus one for a remaining cofactor,
// detected with a fixed-point log2 sum), then lists S = {m : omega(m) >= k+1}
// (hash, count) and the k-bad starts n with n + P_k - 1 <= Y directly from
// the run structure.  Shares no code with dfs_omega.c.
// Usage: ./sieve_omega k Y
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
typedef unsigned long long u64;
#define SEG (1u<<22)
int main(int argc,char**argv){
  int k=atoi(argv[1]); u64 Y=strtoull(argv[2],0,10);
  u64 P=1; {int c=0; for(u64 q=2;c<k;q++){int ip=1; for(u64 d=2;d*d<=q;d++) if(q%d==0){ip=0;break;} if(ip){P*=q;c++;}}}
  u64 r=(u64)sqrtl((long double)Y); while(r*r>Y) r--; while((r+1)*(r+1)<=Y) r++;
  char*c=calloc(r+1,1); u64*pr=malloc(sizeof(u64)*(r/2+10)); int np=0; uint16_t*lp=malloc(sizeof(uint16_t)*(r/2+10));
  for(u64 i=2;i<=r;i++) if(!c[i]){ pr[np]=i; lp[np]=(uint16_t)llround(log2((double)i)*64.0); np++; for(u64 j=i*i;j<=r;j+=i) c[j]=1; }
  free(c);
  uint8_t*om=malloc(SEG); uint16_t*lg=malloc(SEG*sizeof(uint16_t));
  u64 cntS=0, h=1469598103934665603ULL; char buf[32];
  u64 lastS=0; // last S element seen (0 = sentinel)
  u64 total=0,lastbad=0,nint=0; u64 firstS=0;
  for(u64 L=1; L<=Y; L+=SEG){
    u64 H=L+SEG-1; if(H>Y) H=Y; u64 n=H-L+1;
    memset(om,0,n); memset(lg,0,n*sizeof(uint16_t));
    for(int i=0;i<np;i++){
      u64 p=pr[i]; if(p>H) break;
      u64 st=((L+p-1)/p)*p;
      for(u64 m=st;m<=H;m+=p){ om[m-L]++; lg[m-L]+=lp[i]; }
      // higher powers add log p again
      u64 pk=p;
      while(pk <= H/p){ pk*=p; u64 s2=((L+pk-1)/pk)*pk; for(u64 m=s2;m<=H;m+=pk) lg[m-L]+=lp[i]; }
    }
    for(u64 t=0;t<n;t++){
      u64 m=L+t; int w=om[t];
      if(w==k){ // only then can a cofactor decide omega >= k+1
        double full = log2((double)m)*64.0;
        if(full - (double)lg[t] > 32.0) w++; // cofactor > 1 (a prime > sqrt(Y))
      }
      if(w>=k+1){
        cntS++; if(!firstS) firstS=m;
        int Ln=sprintf(buf,"%llu\n",m); for(int z=0;z<Ln;z++){h^=(unsigned char)buf[z]; h*=1099511628211ULL;}
        // bad starts between lastS and m
        if(m>=P && m-P>=lastS+1){ u64 lo=lastS+1,hi=m-P; total+=hi-lo+1; lastbad=hi; nint++; printf("BAD %llu %llu\n",lo,hi); }
        lastS=m;
      }
    }
  }
  { u64 b=Y+1; if(b>=P && b-P>=lastS+1){ u64 lo=lastS+1,hi=b-P; total+=hi-lo+1; lastbad=hi; nint++; printf("BAD %llu %llu\n",lo,hi);} }
  printf("k=%d P_k=%llu Y=%llu |S|=%llu fnv=%016llx first=%llu last=%llu\n",k,P,Y,cntS,h,firstS,lastS);
  printf("SUMMARY k=%d Y=%llu bad_starts=%llu intervals=%llu last_bad=%llu\n",k,Y,total,nint,lastbad);
  return 0;
}
