/* literal brute force in the Formal Conjectures indexing: q_0 = 2 (q_k = (k+1)-th prime),
   f(n) = min_{0<i<n} (q_{n+i} + q_{n-i}),  M^FC_n = f(n) - 2 q_n,  n >= 2.
   prints strict prefix records  n  q_n  M  argmin ; and separately checks, for every
   3 <= m <= NMAX (1-based index m = n+1), that some minimiser of S_m(i) over 1<=i<m
   satisfies i <= m-2 (so both conventions have the same M). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
int main(int c,char**v){ long N=atol(v[1]); long L=2*N+10; long lim=(long)(L*(log(L)+log(log(L))))+100;
 char*s=calloc(lim+1,1); int64_t*q=malloc(sizeof(int64_t)*(L+5)); long k=0;
 for(long i=2;i<=lim;i++){ if(!s[i]){ if(k<L+4) q[k++]=i; for(long j=i*i;j<=lim;j+=i) s[j]=1; } }
 int64_t H=INT64_MIN; long bad=0;
 for(long n=2;n<=N;n++){ int64_t b=INT64_MAX; long a=0; for(long i=1;i<n;i++){ int64_t x=q[n+i]+q[n-i]-2*q[n]; if(x<b){b=x;a=i;} }
   /* 1-based m=n+1 with all i<m: extra term i=m-1=n uses p_1=2: */
   int64_t extra=q[2*n]+2-2*q[n]; if(extra<b) bad++;
   if(b>H){ H=b; printf("%ld %lld %lld %ld\n",n,(long long)q[n],(long long)b,a);} }
 fprintf(stderr,"n<=%ld: cases where the i=n-1 (1-based) term is strictly smaller: %ld\n",N,bad);
}
