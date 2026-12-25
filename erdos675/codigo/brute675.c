// brute675.c -- literal brute force for A401757: scan t = 1,2,3,... in increasing order (no lemma, no CRT),
// with a plain segmented sieve of the squarefree indicator, and record for each n the first t such that
// (j squarefree <=> j+t squarefree) for all 1<=j<=n.   Usage: ./brute675 TMAX [NCAP]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64;
#define SEG (1u<<22)
int main(int argc,char**argv){
  u64 TMAX=argc>1?strtoull(argv[1],0,10):1000000; int NCAP=argc>2?atoi(argv[2]):400;
  u64 lim=(u64)sqrtl((long double)(TMAX+NCAP+SEG))+2;
  char *c=calloc(lim+1,1); u64 *pr=malloc(sizeof(u64)*(lim/2+10)); int np=0;
  for(u64 i=2;i<=lim;i++){ if(!c[i]){ pr[np++]=i; for(u64 k=i*i;k<=lim;k+=i)c[k]=1; } }
  unsigned char *sm=malloc(NCAP+2); for(int j=1;j<=NCAP;j++){ sm[j]=1; for(int d=2;d*d<=j;d++) if(j%(d*d)==0){sm[j]=0;break;} }
  unsigned char *s=malloc(SEG+NCAP+2);
  int cur=0; // T(n) known for n<=cur
  for(u64 base=1; base<=TMAX; base+=SEG){
    u64 len=SEG+NCAP+1; // s[i] <-> integer base+i
    memset(s,1,len);
    for(int i=0;i<np;i++){ u64 p2=pr[i]*pr[i]; if(p2>base+len) break; u64 st=((base+p2-1)/p2)*p2; for(u64 x=st-base;x<len;x+=p2) s[x]=0; }
    u64 tend = base+SEG-1; if(tend>TMAX) tend=TMAX;
    for(u64 t=base;t<=tend;t++){
      const unsigned char *q=s+(t-base); // q[j] = sf(t+j)
      int j=1; while(j<=NCAP && q[j]==sm[j]) j++;
      int L=j-1;
      if(L>cur){ for(int n=cur+1;n<=L;n++) printf("%d %llu\n",n,(unsigned long long)t); fflush(stdout); cur=L; if(cur>=NCAP) return 0; }
    }
  }
  printf("# scanned all t <= %llu ; no t <= %llu is valid for n = %d\n",(unsigned long long)TMAX,(unsigned long long)TMAX,cur+1);
  return 0;
}
