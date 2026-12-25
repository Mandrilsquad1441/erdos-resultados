/* coordinator's own check for #365 (written without reading the lane's programs).
   Finds every m <= M with m^2+1 = x^2 y^3 (y squarefree) by the negative Pell route ONLY:
   m^2 - y (xy)^2 = -1, y | xy.  Complete for M because y^3 <= M^2+1 forces y <= Y = floor(cbrt(M^2+1)).
   y runs over squarefree odd y <= Y all of whose primes are 1 mod 4 (segmented sieve);
   for each, convergents p/q of sqrt(y) are walked while p <= M and p^2 - y q^2 == -1 && q % y == 0 is
   tested with exact 128-bit arithmetic (Legendre: every solution is a convergent).
   usage: c365 M   (M <= 1e17: p^2 and a*p stay inside 128 bits) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef __int128 i128;
static u64 isqrt64(u64 n){ u64 r=(u64)sqrtl((long double)n); while(r*r>n) r--; while((r+1)*(r+1)<=n) r++; return r; }
int main(int argc,char**argv){
  u64 M=strtoull(argv[1],0,10);
  i128 T=(i128)M*M+1; u64 Y=(u64)cbrtl((long double)T)+2; while((i128)Y*Y*Y>T) Y--;
  u64 L=isqrt64(Y)+1; char*isc=calloc(L+1,1); int*pr=malloc(sizeof(int)*(L+1)); int np=0;
  for(u64 i=2;i<=L;i++) if(!isc[i]){ pr[np++]=i; for(u64 j=i*i;j<=L;j+=i) isc[j]=1; }
  const u64 SEG=1<<24; char*bad=malloc(SEG); u64 nyes=0, nsteps=0, nsol=0;
  for(u64 lo=1; lo<=Y; lo+=SEG){
    u64 hi=lo+SEG-1; if(hi>Y) hi=Y; u64 n=hi-lo+1; memset(bad,0,n);
    for(int k=0;k<np;k++){ u64 p=pr[k];
      if(p==2 || p%4==3){ u64 s=((lo+p-1)/p)*p; for(u64 j=s;j<=hi;j+=p) bad[j-lo]=1; }
      else { u64 pp=p*p; if(pp>hi) continue; u64 s=((lo+pp-1)/pp)*pp; for(u64 j=s;j<=hi;j+=pp) bad[j-lo]=1; } }
    for(u64 y=lo;y<=hi;y++){ if(bad[y-lo]||y<2) continue; /* remaining prime factor > L is 1 mod 4 iff y%4==1 */
      if(y%4!=1) continue; nyes++;
      u64 a0=isqrt64(y); if(a0*a0==y) continue;
      i128 P=0,Q=1,a=a0, pm=1,p=a0, qm=0,q=1;
      while(p<=(i128)M){ nsteps++;
        if(p*p-(i128)y*q*q==-1 && q%y==0){ nsol++; printf("SOL m=%llu y=%llu x=%llu\n",(u64)p,y,(u64)(q/y)); }
        P=a*Q-P; Q=((i128)y-P*P)/Q; a=((i128)a0+P)/Q;
        i128 pn=a*p+pm, qn=a*q+qm; pm=p; p=pn; qm=q; q=qn; }
    }
  }
  printf("M=%llu Y=%llu admissible_y=%llu convergents_tested=%llu solutions=%llu\n",M,Y,nyes,nsteps,nsol);
  return 0; }
