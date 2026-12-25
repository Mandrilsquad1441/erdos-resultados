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
static int nodd=0; static int CREQ=0; static int nxp[MAXN+2];
static inline void tog(int m){ for(int i=0;i<nop[m];i++){ int p=op[m][i]; par[p]^=1; nodd+=par[p]?1:-1; } }
// called right after the membership of m=2p (p prime) is decided: statuses of all primes in [p, m) are final.
// returns 0 if infeasible. inrun: whether m is in S (run may continue down). left: runs still available to start.
static int look(int p,int m,int inrun,int left){
  // room check for the block of in-primes just above p when p is out
  if(!par[p]){ int q=nxp[p]; if(q<m && par[q]){ int q0=q; while(q0<m && par[q0]) q0=nxp[q0]; if(q0<m){ if(q0-p-1<d) return 0; } } }
  // count in-blocks among primes in [p, m)
  int blocks=0,prev=0; for(int q=p;q<m;q=nxp[q]){ if(par[q]&&!prev) blocks++; prev=par[q]; }
  if(blocks>left+(inrun?1:0)) return 0;
  return 1;
}
static void report(void){ sols++; int mn=1<<30,cap=0; for(int i=0;i<ns;i++){int l=sa[i]-sb[i]+1; if(l<mn)mn=l;} for(int i=0;i<ns;i++) cap+=(sa[i]-sb[i]+1)/d;
  if(cap<CREQ){sols--;return;} { static unsigned char seen[64][400]; if(seen[ns][cap>399?399:cap]){sols--;return;} seen[ns][cap>399?399:cap]=1; } printf("%d runs=%d cap=%d ",mn,ns,cap); for(int i=ns-1;i>=0;i--) printf(" [%d,%d]",sb[i],sa[i]); printf("\n"); fflush(stdout); }
// m: next number to decide; inrun: m+1 in S; len: current run length; runs: runs started
static void rec(int m,int inrun,int len,int runs){
  if(sols>=maxsol) return; if(++nodes>maxnodes) return;
  while(1){
    if(m==0){ if(inrun&&len<d) return; if(inrun){sb[ns-1]=1;} report(); return; }
    if(!inrun && runs==R){ if(nodd==0) report(); return; }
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
      tog(m); { int ok=1; int nr=inrun?runs:runs+1; if(!(m&1) && spf[m/2]==m/2 && m>4) ok=look(m/2,m,1,R-nr);
        if(ok){ if(!inrun){sa[ns]=m;ns++; rec(m-1,1,1,runs+1); ns--;} else rec(m-1,1,len+1,runs);} } tog(m);
      if(sols>=maxsol||nodes>maxnodes) return;
      if(!(m&1) && spf[m/2]==m/2 && m>4 && !look(m/2,m,0,R-runs)) return;
      if(inrun){ sb[ns-1]=m+1; } inrun=0; len=0; m--; continue; }
    if(can_in){ tog(m); { int ok=1; int nr=inrun?runs:runs+1; if(!(m&1) && spf[m/2]==m/2 && m>4) ok=look(m/2,m,1,R-nr);
        if(ok){ if(!inrun){sa[ns]=m;ns++;runs++; rec(m-1,1,1,runs); ns--; } else rec(m-1,1,len+1,runs);} } tog(m); return; }
    // only out
    if(!(m&1) && spf[m/2]==m/2 && m>4 && !look(m/2,m,0,R-runs)) return;
    if(inrun){ sb[ns-1]=m+1; } inrun=0; len=0; m--; 
  }
}
int main(int argc,char**argv){
  int Nlo=atoi(argv[1]),Nhi=atoi(argv[2]); d=atoi(argv[3]); R=atoi(argv[4]); long long cap=atoll(argv[5]); if(argc>6) maxsol=atoll(argv[6]); CREQ=R; if(argc>7) CREQ=atoi(argv[7]);
  for(int i=2;i<=Nhi;i++) if(!spf[i]) for(int j=i;j<=Nhi;j+=i) if(!spf[j]) spf[j]=i;
  for(int n=1;n<=Nhi;n++){ int m=n; while(m>1){int p=spf[m],e=0; while(m%p==0){m/=p;e++;} if(e&1) op[n][nop[n]++]=p; } pp[n]=(n>=2&&spf[n]==n)?n:pp[n-1]; }
  { int nx=MAXN+1; for(int x=Nhi;x>=0;x--){ nxp[x]=nx; if(x>=2&&spf[x]==x) nx=x; } }
  long long tot=0; int cut=0;
  for(int N=Nlo;N<=Nhi;N++){ if(spf[N]==N) continue;
    // top run starts exactly at N
    memset(par,0,sizeof(par)); nodd=0; nodes=0; maxnodes=cap; ns=0; TOP=N; long long s0=sols;
    tog(N); sa[0]=N; ns=1; rec(N-1,1,1,1); tot+=nodes; if(nodes>maxnodes){cut++;}
    if(sols>=maxsol) break;
  }
  fprintf(stderr,"N=%d..%d d=%d r=%d nodes=%lld cut_tops=%d sols=%lld\n",Nlo,Nhi,d,R,tot,cut,sols);
  return 0;
}
