/* Programa D: greedy exacto de Erdos #460 para n dados (marcando primos usados).
   Selecciona d (1<=d<n) si n-d no tiene factor primo ya usado; con includeZero=1 los primos de n
   cuentan como usados desde el principio. Devuelve totalSum, properSum, roughSum (Kahan, double)
   para las dos convenciones. Uso: ./greedy_d n1 n2 ...   (o ./greedy_d -range A B) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static uint32_t*spf; static long SN;
static void sieve(long N){ SN=N; spf=calloc(N+1,4); for(long i=2;i<=N;i++) if(!spf[i]) for(long j=i;j<=N;j+=i) if(!spf[j]) spf[j]=(uint32_t)i; }
typedef struct { double s, c; } kahan;
static void kadd(kahan*k,double x){ double y=x-k->c; double t=k->s+y; k->c=(t-k->s)-y; k->s=t; }
static void run(long n,int iz,double*tot,double*prop,double*rough,unsigned char*used){
  memset(used,0,n+1);
  if(iz){ long m=n; while(m>1){ long p=spf[m]; used[p]=1; while(m%p==0) m/=p; } }
  kahan T={0,0},P={0,0},R={0,0};
  for(long d=1;d<n;d++){
    long m=n-d; int ok=1;
    if(d>1){ long x=m; while(x>1){ long p=spf[x]; if(used[p]){ok=0;break;} while(x%p==0) x/=p; } }
    if(!ok) continue;
    { long x=m; while(x>1){ long p=spf[x]; used[p]=1; while(x%p==0) x/=p; } }
    double v=1.0/(double)d; kadd(&T,v);
    int isproper = (m>=2 && (long)spf[m]<=d);
    if(isproper) kadd(&P,v); else kadd(&R,v);
  }
  *tot=T.s; *prop=P.s; *rough=R.s;
}
int main(int argc,char**argv){
  long lo,hi; long *list=NULL; int nl=0;
  if(argc>3 && !strcmp(argv[1],"-range")){ lo=atol(argv[2]); hi=atol(argv[3]); }
  else { list=malloc(sizeof(long)*argc); for(int i=1;i<argc;i++) list[nl++]=atol(argv[i]); lo=hi=0; for(int i=0;i<nl;i++) if(list[i]>hi) hi=list[i]; }
  sieve(hi); unsigned char*used=malloc(hi+2);
  if(nl){ for(int i=0;i<nl;i++){ double t1,p1,r1,t0,p0,r0; run(list[i],1,&t1,&p1,&r1,used); run(list[i],0,&t0,&p0,&r0,used);
      printf("n=%ld totalB=%.12f properB=%.12f roughB=%.12f totalA=%.12f properA=%.12f roughA=%.12f\n",list[i],t1,p1,r1,t0,p0,r0);} }
  else { for(long n=lo;n<=hi;n++){ double t1,p1,r1,t0,p0,r0; run(n,1,&t1,&p1,&r1,used); run(n,0,&t0,&p0,&r0,used);
      printf("%ld %.15f %.15f %.15f %.15f\n",n,r1,t1,t0,r0);} }
  return 0;
}
