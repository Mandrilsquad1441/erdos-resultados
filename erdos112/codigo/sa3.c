// SA for t-circulant oriented graphs on Z_n x {0..t-1}, specialised to "no transitive triangle" (M=3)
// and no independent A-set.  Same model as sa.c but restarts with different temperatures; prints S_ij.
// usage: sa3 n t A seed iters T0 T1 restarts
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int n,t,A,N;
static u128 out[128], adj[128];
static int nv; static int vi[4096],vj[4096],vd[4096]; static signed char st[4096];
static uint64_t rs;
static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static inline int pc(u128 x){ return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64)); }
static inline int ctz(u128 x){ uint64_t lo=(uint64_t)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((uint64_t)(x>>64)); }
#define B(v) (((u128)1)<<(v))
static void setvar(int k,int s){ int i=vi[k], j=vj[k], d=vd[k]; int old=st[k];
  for(int x=0;x<n;x++){ int u=i*n+x, v=j*n+(x+d)%n;
    if(old==1){ out[u]&=~B(v);} else if(old==2){ out[v]&=~B(u);} 
    if(s==1){ out[u]|=B(v);} else if(s==2){ out[v]|=B(u);} 
    if(s){ adj[u]|=B(v); adj[v]|=B(u);} else { adj[u]&=~B(v); adj[v]&=~B(u);} }
  st[k]=s; }
static long cap;
static long cntI(u128 P,int k){ if(k==1) return pc(P); long c=0;
  while(P){ int v=ctz(P); P&=P-1; u128 Q=P&~adj[v]; if(pc(Q)>=k-1) c+=cntI(Q,k-1); if(c>cap) return c;} return c; }
static long energy(void){ long e=0; u128 all=(N==128)?~(u128)0:(B(N)-1);
  for(int i=0;i<t;i++){ int v=i*n; u128 P=out[v]; // arcs inside out-neighbourhood = transitive triangles with source v
    while(P){ int w=ctz(P); P&=P-1; e+=pc(out[v]&out[w]); } }
  if(e>cap) return e;
  for(int i=0;i<t;i++){ int v=i*n; u128 Z=all&~adj[v]&~B(v); e+=cntI(Z,A-1); if(e>cap) return e; }
  return e; }
int main(int argc,char**argv){ if(argc<9) return 1;
  n=atoi(argv[1]); t=atoi(argv[2]); A=atoi(argv[3]); rs=strtoull(argv[4],0,10)*2654435761u+88172645463325252ULL;
  long iters=atol(argv[5]); double T0=atof(argv[6]), T1=atof(argv[7]); int restarts=atoi(argv[8]);
  N=n*t; if(N>128) return 1;
  nv=0; for(int i=0;i<t;i++) for(int j=i;j<t;j++){ if(i==j){ for(int d=1;2*d<n;d++){vi[nv]=i;vj[nv]=j;vd[nv]=d;nv++;} } else for(int d=0;d<n;d++){vi[nv]=i;vj[nv]=j;vd[nv]=d;nv++;} }
  long best=1L<<60;
  for(int r=0;r<restarts;r++){
    memset(out,0,sizeof out); memset(adj,0,sizeof adj); memset(st,0,sizeof st);
    for(int k=0;k<nv;k++){ int q=rnd()%8; setvar(k,q<6?0:(q-5)); }
    cap=200000; long e=energy();
    for(long it=0;it<iters && e>0;it++){
      double T=T0*pow(T1/T0,(double)it/iters);
      int k=rnd()%nv; int old=st[k]; int s=(old+1+rnd()%2)%3;
      cap=e+(long)(12*T)+2;
      setvar(k,s); long e2=energy();
      if(e2<=e || (e2<=cap && (double)(rnd()>>11)*(1.0/9007199254740992.0) < exp((e-e2)/T))) e=e2; else setvar(k,old);
      if(e<best) best=e;
    }
    fprintf(stderr,"restart %d e=%ld best=%ld\n",r,e,best);
    if(e==0){ printf("FOUND n=%d t=%d A=%d M=3 N=%d\n",n,t,A,N);
      for(int i=0;i<t;i++) for(int j=0;j<t;j++){ printf("S_%d%d =",i,j); for(int d=0;d<n;d++){ int u=i*n, v=j*n+d; if(out[u]&B(v)) printf(" %d",d);} printf("\n"); }
      fflush(stdout); return 0; } }
  printf("NOTFOUND n=%d t=%d A=%d best=%ld\n",n,t,A,best); return 0; }
