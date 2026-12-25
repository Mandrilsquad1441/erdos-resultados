/* Exhaustive computation of a_t(n,m) for tiny (t,n): enumerate ALL 2^C(n,t) colourings by Gray code.
   Prints "t n m a" for every t+1 <= m <= n.  Usage: brute t n */
#include <stdio.h>
#include <stdlib.h>
static long long Cb(int N,int K){ if(K<0||K>N) return 0; long long r=1; for(int i=1;i<=K;i++) r=r*(N-K+i)/i; return r; }
int main(int argc,char**argv){
  int t=atoi(argv[1]), n=atoi(argv[2]);
  int nv=0, vm[64]; for(int s=0;s<(1<<n);s++) if(__builtin_popcount(s)==t) vm[nv++]=s;
  int ns=0, sm[1<<12], sz[1<<12]; for(int s=0;s<(1<<n);s++){ int p=__builtin_popcount(s); if(p>t){ sm[ns]=s; sz[ns]=p; ns++; } }
  static int occ[64][1<<12]; int nocc[64]={0};
  for(int v=0;v<nv;v++) for(int c=0;c<ns;c++) if((vm[v]&sm[c])==vm[v]) occ[v][nocc[v]++]=c;
  int cnt[1<<12]={0}; long long best[20]; for(int m=0;m<20;m++) best[m]=-1;
  unsigned long long N=1ULL<<nv; int col[64]={0};
  for(unsigned long long g=0; g<N; g++){
    if(g){ int v=__builtin_ctzll(g); int d=col[v]?-1:1; col[v]^=1; for(int k=0;k<nocc[v];k++) cnt[occ[v][k]]+=d; }
    long long mn[20]; for(int m=t+1;m<=n;m++) mn[m]=1LL<<40;
    for(int c=0;c<ns;c++){ long long tot=Cb(sz[c],t); long long r=cnt[c]; long long q=r<tot-r?r:tot-r; if(q<mn[sz[c]]) mn[sz[c]]=q; }
    for(int m=t+1;m<=n;m++) if(mn[m]>best[m]) best[m]=mn[m];
  }
  for(int m=t+1;m<=n;m++) printf("%d %d %d %lld\n",t,n,m,best[m]);
  return 0; }
