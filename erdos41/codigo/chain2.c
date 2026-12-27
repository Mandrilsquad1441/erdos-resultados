// Longest B_3 chain under density deadlines.
// c = p/q, window start X.  need(N) = least m with m >= c*N^(1/3)  (m^3 q^3 >= p^3 N).
// t_m = first N >= X with need(N) >= m.  A B_3 set a_1<a_2<... is c-dense on [X,Y]  (A(N) >= c N^(1/3) for X<=N<=Y)
// iff a_m <= t_m for every m with t_m <= Y.  We compute K* = max K such that a B_3 set with a_m <= t_m (m<=K) exists.
// usage: chain p q X [maxsecs]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define KM 64
typedef unsigned long long u64;
static const int Dk[]={0,0,1,4,11,23,45,82,129,208,309,445}; // A227358(1..11)
static int Dlow(int i){ return i<=11?Dk[i]:445+(i-11); }   // valid lower bound for the span of i marks
static int S[KM],ns; static unsigned char *used; static int *stack; static int sp;
static long long t[KM]; static int K; static long long nodes; static int found; static int sol[KM];
static double tend; static int timeout; static int SD=0,SN=1,SI=0; static long long pref=0, prefdone=0;
static double now(void){ struct timespec ts; clock_gettime(CLOCK_MONOTONIC,&ts); return ts.tv_sec+1e-9*ts.tv_nsec; }
static int try_add(int x){ int sp0=sp;
  #define PUT(v) { int vv=(v); if(used[vv]) goto fail; used[vv]=1; stack[sp++]=vv; }
  PUT(3*x);
  for(int i=0;i<ns;i++){ int y=S[i]; PUT(2*x+y); PUT(x+2*y); for(int j=i+1;j<ns;j++) PUT(x+y+S[j]); }
  S[ns++]=x; return 1;
  fail: while(sp>sp0) used[stack[--sp]]=0; return 0; }
static void undo(int sp0){ while(sp>sp0) used[stack[--sp]]=0; ns--; }
static void rec(int m){ // a_1..a_m placed (S[0..m-1]); place a_{m+1}
  if(found||timeout) return;
  if(m==K){ found=1; memcpy(sol,S,sizeof(int)*K); return; }
  if(m==SD){ long long id=pref++; if(id%SN!=SI) return; prefdone++; }
  if(((++nodes)&0xFFFFF)==0 && now()>tend){ timeout=1; return; }
  long long hi=t[m+1];
  for(int j=m+2;j<=K;j++){ long long b=t[j]-Dlow(j-m); if(b<hi) hi=b; } // a_{m+1}..a_j : j-m marks
  for(int x=S[m-1]+1; x<=hi && !found && !timeout; x++){ int sp0=sp; if(!try_add(x)) continue; rec(m+1); undo(sp0); }
}
int main(int argc,char**argv){
  long long p=atoll(argv[1]), q=atoll(argv[2]); long long X=atoll(argv[3]); double secs=argc>4?atof(argv[4]):600;
  int Kfix=argc>5?atoi(argv[5]):0; if(argc>8){SD=atoi(argv[6]);SN=atoi(argv[7]);SI=atoi(argv[8]);}
  long long p3=p*p*p, q3=q*q*q;
  int k0=1; while((long long)k0*k0*k0*q3 < p3*X) k0++;
  for(int m=1;m<KM;m++){ long long v=((long long)(m-1)*(m-1)*(m-1)*q3)/p3+1; t[m]= (m<=k0||v<X)? X : v; }
  long long cap=t[KM-1]; if(cap>4000000){ int m=KM-1; while(t[m]>4000000) m--; cap=t[m]; }
  used=calloc(3*cap+16,1); stack=malloc(sizeof(int)*KM*KM*KM);
  printf("c=%lld/%lld X=%lld need(X)=%d deadlines:",p,q,X,k0); for(int m=1;m<=k0+12&&m<KM;m++) printf(" %lld",t[m]); printf("\n");
  int best=0; double T0=now(); tend=T0+secs;
  for(K=(Kfix?Kfix:1);K<KM-1 && t[K]<=cap;K++){
    memset(used,0,3*cap+16); sp=0; ns=0; found=0; timeout=0; nodes=0;
    try_add(1); rec(1);
    if(Kfix){ printf("SHARD c=%lld/%lld X=%lld K=%d depth=%d shard=%d/%d prefixes_total=%lld done=%lld nodes=%lld %s %.1fs",p,q,X,K,SD,SI,SN,pref,prefdone,nodes,timeout?"TIMEOUT":(found?"FOUND":"NONE"),now()-T0); if(found){printf(" :"); for(int i=0;i<K;i++) printf(" %d",sol[i]);} printf("\n"); return 0; }
    if(timeout){ printf("K=%d TIMEOUT nodes=%lld\n",K,nodes); break; }
    if(!found){ printf("K=%d none (exhaustive) nodes=%lld %.1fs\n",K,nodes,now()-T0); break; }
    best=K; printf("K=%d yes nodes=%lld %.1fs :",K,nodes,now()-T0); for(int i=0;i<K;i++) printf(" %d",sol[i]); printf("\n"); fflush(stdout);
  }
  if(!timeout){ if(best<k0) printf("RESULT c=%lld/%lld X=%lld: infeasible already at N=X (K*=%d < need(X)=%d)\n",p,q,X,best,k0);
    else printf("RESULT c=%lld/%lld X=%lld: K*=%d, Ystar=%lld (no B3 set is c-dense on [X,%lld])\n",p,q,X,best,t[best+1]-1,t[best+1]); }
  return 0;
}
