// Erdos 536: size E(N) of the recursive triple-free set U(N):
//   U(M) = {1..M} for M<=5 ;  U(M) = union over primes P with P*P>M, P<=M of P*U(floor(M/P)) for M>=6.
// Prints E(N) for the targets given on the command line (each <= 10^9), plus E(N)*(log N)^c/N.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef unsigned long long u64;
static unsigned char *bits; // odd-only sieve: bit i <-> 2i+1 composite
#define ISC(i) (bits[(i)>>3] & (1<<((i)&7)))
#define SETC(i) (bits[(i)>>3] |= (1<<((i)&7)))
int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage: rec536 N1 [N2 ...]\n");return 1;}
  int nt=argc-1; u64 *T=malloc(nt*sizeof(u64)); u64 NM=0;
  for(int i=0;i<nt;i++){T[i]=strtoull(argv[i+1],0,10); if(T[i]>NM)NM=T[i];}
  u64 half=NM/2+1; bits=calloc(half/8+1,1);
  for(u64 i=1;(2*i+1)*(2*i+1)<=NM;i++) if(!ISC(i)) for(u64 j=2*i*(i+1);j<half;j+=2*i+1) SETC(j);
  // small table E(M), M <= R where R >= sqrt(NM)+1
  u64 R=(u64)sqrt((double)NM)+2; if(R<10)R=10;
  u64 *E=calloc(R+1,sizeof(u64));
  // primes up to R
  int *pr=malloc((R+10)*sizeof(int)); int np=0;
  for(u64 p=2;p<=R;p++){ int isp = (p==2) || ((p&1) && !ISC(p/2)); if(p==1)isp=0; if(isp) pr[np++]=(int)p; }
  for(u64 M=1;M<=R;M++){
    if(M<=5){E[M]=M;continue;}
    u64 s=0; for(int k=np-1;k>=0;k--){ u64 p=pr[k]; if(p>M) continue; if(p*p<=M) break; s+=E[M/p]; }
    E[M]=s;
  }
  double c=0.2228206900;
  for(int i=0;i<nt;i++){
    u64 N=T[i]; u64 s=0;
    if(N<=R){ s=E[N]; }
    else {
      // primes P with P*P>N, P<=N
      u64 lo=(u64)sqrt((double)N); while(lo*lo>N)lo--; while((lo+1)*(lo+1)<=N)lo++; // lo=floor(sqrt N); need P>lo
      if(2>lo && 2<=N) s+=E[N/2];
      u64 start=lo+1; if(start<3)start=3; if(!(start&1))start++;
      for(u64 p=start;p<=N;p+=2) if(!ISC(p/2)) s+=E[N/p];
    }
    double L=log((double)N);
    printf("N=%llu E=%llu E/N=%.6f E*(logN)^c*/N=%.6f  NloglogN/logN=%.0f\n",N,s,(double)s/N,(double)s*pow(L,c)/N, N*log(L)/L);
  }
  return 0;
}
