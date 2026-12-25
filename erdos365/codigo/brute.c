// Literal check, independent of hyb.c: all even m in [2, MAX] with m^2+1 powerful, by a factor sieve.
// For every prime p = 1 mod 4, p <= P (P^3 > MAX^2+1) the two roots of r^2 = -1 mod p are found by brute search
// (p < 2^21) ; rem[m] = m^2+1 is divided by p as often as possible; exponent 1 => not powerful.
// After the sieve the cofactor has only prime factors > P, hence at most two of them: powerful iff cofactor is 1 or a square.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64;
static u64 mulmod(u64 a,u64 b,u64 m){ return (u64)((unsigned __int128)a*b%m); }
static u64 powmod(u64 a,u64 e,u64 m){ u64 r=1; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
int main(int argc,char**argv){ u64 MAX=strtoull(argv[1],0,10);
  u64 P=(u64)cbrtl((long double)MAX*(long double)MAX+1)+2;
  char *comp=calloc(P+1,1); u64 *pr=malloc(8*(P/4+100)),*rt=malloc(8*(P/4+100)); int np=0;
  for(u64 i=2;i<=P;i++){ if(!comp[i]){ for(u64 j=i*i;j<=P;j+=i) comp[j]=1;
      if((i&3)==1){ u64 r=0; for(u64 g=2;g<i;g++){ u64 t=powmod(g,(i-1)/4,i); if(mulmod(t,t,i)==i-1){ r=t; break; } }
        if(!r){ printf("no root %llu\n",(unsigned long long)i); return 1; } pr[np]=i; rt[np++]=r; } } }
  const u64 SEG=1u<<20; u64 *rem=malloc(8*SEG); char *bad=malloc(SEG); u64 cnt=0;
  for(u64 lo=2; lo<=MAX; lo+=SEG){ u64 hi=lo+SEG-1; if(hi>MAX) hi=MAX; u64 len=hi-lo+1;
    for(u64 i=0;i<len;i++){ u64 m=lo+i; rem[i]=m*m+1; bad[i]=(m&1); }   // m odd: m^2+1 = 2 mod 4, not powerful
    for(int k=0;k<np;k++){ u64 p=pr[k]; for(int s=0;s<2;s++){ u64 r=s?p-rt[k]:rt[k]; u64 st=lo+((r+p-lo%p)%p);
        for(u64 m=st;m<=hi;m+=p){ u64 i=m-lo; int e=0; while(rem[i]%p==0){ rem[i]/=p; e++; } if(e==1) bad[i]=1; } } }
    for(u64 i=0;i<len;i++){ if(bad[i]) continue; u64 c=rem[i]; if(c!=1){ u64 s=(u64)sqrtl((long double)c); while(s*s>c)s--; while((s+1)*(s+1)<=c)s++; if(s*s!=c) continue; }
      printf("POWERFUL m=%llu\n",(unsigned long long)(lo+i)); cnt++; } }
  printf("checked all m in [1,%llu]: %llu values with m^2+1 powerful\n",(unsigned long long)MAX,(unsigned long long)cnt); return 0; }
