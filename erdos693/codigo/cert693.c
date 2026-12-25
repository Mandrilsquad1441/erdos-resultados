// cert693.c -- endpoint certificates, independent of both sieves.  Reads lines "n a s" (stdin), k from argv.
// For every row with a>0 checks by explicit divisor lists that:  n <= s,  s+a <= n^k,  s and s+a each have a
// divisor d with n<d<2n, and no integer strictly between s and s+a has one.  (So a_k(n) >= a for every row.)
// Divisors are obtained by trial-division factorisation; rows with the same (s,a) reuse the divisor lists.
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64;
static u64 *dv[4096]; static int nd[4096];
static int divisors(u64 m,u64 **out){ u64 pr[64]; int ex[64], np=0; u64 t=m;
  for(u64 p=2; p*p<=t; p+=(p==2?1:2)) if(t%p==0){ pr[np]=p; ex[np]=0; while(t%p==0){ t/=p; ex[np]++; } np++; }
  if(t>1){ pr[np]=t; ex[np]=1; np++; }
  int cnt=1; for(int i=0;i<np;i++) cnt*=ex[i]+1; u64 *d=malloc(8*cnt); d[0]=1; int c=1;
  for(int i=0;i<np;i++){ int c0=c; u64 pw=1; for(int e=1;e<=ex[i];e++){ pw*=pr[i]; for(int j=0;j<c0;j++) d[c++]=d[j]*pw; } }
  *out=d; return cnt; }
static int has(int idx,u64 n){ for(int j=0;j<nd[idx];j++) if(dv[idx][j]>n && dv[idx][j]<2*n) return 1; return 0; }
int main(int argc,char**argv){ int K=atoi(argv[1]); u64 n,a; long long s; u64 cs=0, ca=0; int have=0; u64 rows=0, groups=0, zero=0;
  while(scanf("%llu %llu %lld",&n,&a,&s)==3){ rows++;
    if(a==0){ zero++; continue; }
    if(!have || (u64)s!=cs || a!=ca){ if(have) for(u64 i=0;i<=ca;i++) free(dv[i]); if(a>=4096){ printf("a too large\n"); return 2; }
      cs=s; ca=a; have=1; groups++; for(u64 i=0;i<=a;i++) nd[i]=divisors(cs+i,&dv[i]); }
    u64 top=1; for(int i=0;i<K;i++) top*=n;
    int ok = ((u64)s>=n) && (cs+a<=top) && has(0,n) && has((int)a,n);
    for(u64 i=1;i<a && ok;i++) if(has((int)i,n)) ok=0;
    if(!ok){ printf("FAIL at n=%llu a=%llu s=%lld\n",n,a,s); return 1; } }
  printf("OK rows=%llu distinct_consecutive_(s,a)_groups=%llu rows_with_a=0:%llu\n",rows,groups,zero); return 0; }
