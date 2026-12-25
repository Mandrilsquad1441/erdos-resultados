/* literal brute force in C: all i for every n <= NMAX */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
int main(int c,char**v){ long N=atol(v[1]); long L=2*N+10; long lim=(long)(L*(log(L)+log(log(L))))+100;
 char*s=calloc(lim+1,1); int64_t*p=malloc(sizeof(int64_t)*(L+5)); long k=1;
 for(long i=2;i<=lim;i++){ if(!s[i]){ if(k<L+4) p[k++]=i; for(long j=i*i;j<=lim;j+=i) s[j]=1; } }
 int64_t H=INT64_MIN;
 for(long n=2;n<=N;n++){ int64_t b=INT64_MAX; long a=0; for(long i=1;i<n;i++){ int64_t x=p[n+i]+p[n-i]-2*p[n]; if(x<b){b=x;a=i;} }
   if(b>H){ H=b; printf("%ld %lld %lld %ld\n",n,(long long)p[n],(long long)b,a);} }
}
