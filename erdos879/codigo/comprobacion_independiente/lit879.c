/* Literal dual check: for EVERY m in [2,N], factor m (segmented sieve dividing out primes <= R) and test sum_{p|m} u_p >= m.
   u_p from the certificate (small list; large q: q + beta_q). Prints violations and the minimum slack. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef long long i64;
typedef struct{u64 q,b;}qb; static int cq(const void*a,const void*b){u64 x=((qb*)a)->q,y=((qb*)b)->q;return x<y?-1:x>y;}
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"r"); char t[32]; u64 N,g; long ns,nb;
  fscanf(f,"%31s %llu %31s %llu %31s %ld",t,&N,t,&g,t,&ns); u64 R=(u64)sqrtl((long double)N); while(R*R>N)R--; while((R+1)*(R+1)<=N)R++;
  u64*p=malloc(8*ns),*u=malloc(8*ns); for(long i=0;i<ns;i++) fscanf(f,"%llu %llu",&p[i],&u[i]);
  fscanf(f,"%31s %ld",t,&nb); qb*B=malloc(sizeof(qb)*(nb+1)); for(long i=0;i<nb;i++) fscanf(f,"%llu %llu",&B[i].q,&B[i].b); qsort(B,nb,sizeof(qb),cq);
  const u64 S=1<<20; u64*rem=malloc(8*S); u64*sum=malloc(8*S); long viol=0; i64 minsl=-1; u64 cnt=0;
  for(u64 lo=2; lo<=N; lo+=S){ u64 hi=lo+S-1; if(hi>N)hi=N; u64 L=hi-lo+1;
    for(u64 i=0;i<L;i++){ rem[i]=lo+i; sum[i]=0; }
    for(long k=0;k<ns;k++){ u64 q=p[k]; u64 st=((lo+q-1)/q)*q; for(u64 m=st;m<=hi;m+=q){ u64 i=m-lo; sum[i]+=u[k]; do rem[i]/=q; while(rem[i]%q==0); } }
    for(u64 i=0;i<L;i++){ u64 m=lo+i; u64 s=sum[i];
      if(rem[i]>1){ u64 q=rem[i]; /* prime > R */ long a=0,b=nb-1,hit=-1; while(a<=b){long c=(a+b)/2; if(B[c].q==q){hit=c;break;} if(B[c].q<q)a=c+1; else b=c-1;} s+=q+(hit>=0?B[hit].b:0); }
      i64 sl=(i64)s-(i64)m; cnt++; if(sl<0){ if(viol<5) printf("VIOLATION m=%llu\n",m); viol++; } if(minsl<0||sl<minsl) minsl=sl; } }
  printf("N=%llu literal check of %llu values of m: violations=%ld min slack=%lld\n",N,cnt,viol,minsl); return viol?1:0; }
