// Positional top-down scan: decide membership of m = N, N-1, ..., 1 in the set S (union of runs).
// S must be a union of maximal runs each of length >= d, at most r runs; product of S a perfect square.
// When m is prime, all multiples of m are decided, so m is in S iff the parity of m is currently odd.
// usage: scan Nlo Nhi d r maxnodes_per_top [maxsol]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define MAXN 20000
static int d,R; static int spf[MAXN+1]; static unsigned char par[MAXN+1]; // par[p] parity of prime p
static int op[MAXN+1][8], nop[MAXN+1]; // odd-exponent primes of m
static int pp[MAXN+1]; // pp[m] = largest prime <= m
static long long nodes,maxnodes,sols,maxsol=1; static int sa[64],sb[64],ns; static int TOP;
static inline void tog(int m){ for(int i=0;i<nop[m];i++) par[op[m][i]]^=1; }
static void report(void){ sols++; int mn=1<<30,cap=0; for(int i=0;i<ns;i++){int l=sa[i]-sb[i]+1; if(l<mn)mn=l;} for(int i=0;i<ns;i++) cap+=(sa[i]-sb[i]+1)/d;
  printf("%d runs=%d cap=%d ",mn,ns,cap); for(int i=ns-1;i>=0;i--) printf(" [%d,%d]",sb[i],sa[i]); printf("\n"); fflush(stdout); }
// m: next number to decide; inrun: m+1 in S; len: current run length; runs: runs started
static void rec(int m,int inrun,int len,int runs){
  if(sols>=maxsol) return; if(++nodes>maxnodes) return;
  while(1){
    if(m==0){ if(inrun&&len<d) return; if(inrun){sb[ns-1]=1;} report(); return; }
    int isp=(spf[m]==m);
    int must_in = (inrun&&len<d) || (isp&&par[m]);
    int must_out = (isp&&!par[m]);
    if(must_in&&must_out) return;
    int can_in = !must_out && (inrun || runs<R);
    int can_out = !must_in && (!inrun || len>=d);
    if(can_in && !inrun && m>2*d){ // starting a run at m: primes in (m-d, m) have final status and must be odd
      int q=pp[m-1]; while(q>m-d){ if(!par[q]){can_in=0;break;} q=pp[q-1]; }
      if(m-d<1) can_in=0; }
    if(can_in && !inrun && m<d) can_in=0;
    if(!can_in && !can_out) return;
    if(can_in && can_out){
      // branch: try include first
      tog(m); if(!inrun){sa[ns]=m;ns++; rec(m-1,1,1,runs+1); ns--;} else rec(m-1,1,len+1,runs); tog(m);
      if(sols>=maxsol||nodes>maxnodes) return;
      if(inrun){ sb[ns-1]=m+1; } inrun=0; len=0; m--; continue; }
    if(can_in){ tog(m); if(!inrun){sa[ns]=m;ns++;runs++; rec(m-1,1,1,runs); ns--; } else rec(m-1,1,len+1,runs); tog(m); return; }
    // only out
    if(inrun){ sb[ns-1]=m+1; } inrun=0; len=0; m--; 
  }
}
int main(int argc,char**argv){
  int Nlo=atoi(argv[1]),Nhi=atoi(argv[2]); d=atoi(argv[3]); R=atoi(argv[4]); long long cap=atoll(argv[5]); if(argc>6) maxsol=atoll(argv[6]);
  for(int i=2;i<=Nhi;i++) if(!spf[i]) for(int j=i;j<=Nhi;j+=i) if(!spf[j]) spf[j]=i;
  for(int n=1;n<=Nhi;n++){ int m=n; while(m>1){int p=spf[m],e=0; while(m%p==0){m/=p;e++;} if(e&1) op[n][nop[n]++]=p; } pp[n]=(n>=2&&spf[n]==n)?n:pp[n-1]; }
  long long tot=0; int cut=0;
  for(int N=Nlo;N<=Nhi;N++){ if(spf[N]==N) continue;
    // top run starts exactly at N
    memset(par,0,sizeof(par)); nodes=0; maxnodes=cap; ns=0; TOP=N; long long s0=sols;
    tog(N); sa[0]=N; ns=1; rec(N-1,1,1,1); tot+=nodes; if(nodes>maxnodes){cut++;}
    if(sols>=maxsol) break;
  }
  fprintf(stderr,"N=%d..%d d=%d r=%d nodes=%lld cut_tops=%d sols=%lld\n",Nlo,Nhi,d,R,tot,cut,sols);
  return 0;
}
