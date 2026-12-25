// Program A: exact value m(t,alpha) = min over 2-coloured strings of length t of the
// largest alpha-poor set (edge i<j gets colour c_i; X poor if some colour has <= alpha*C(|X|,2) edges).
// Uses an exact DP: for each colour b and size k, the minimum number of b-edges over k-subsets.
#include <stdio.h>
#include <stdlib.h>
static long an, ad; static int t;
static int ok(long bad,long s){ return bad*ad*2 <= an*s*(s-1); }
static int gval(unsigned c){
  int best=0;
  for(int col=0;col<2;col++){
    long dp[40]; const long INF=1L<<40;
    for(int k=0;k<=t;k++) dp[k]=INF; dp[0]=0;
    for(int i=t-1;i>=0;i--){ int ci=(c>>i)&1;
      for(int k=t-i;k>=1;k--){ long v=dp[k-1]+(ci==col?(k-1):0); if(v<dp[k]) dp[k]=v; } }
    for(int s=t;s>=1;s--) if(dp[s]<INF && ok(dp[s],s)){ if(s>best) best=s; break; }
  }
  return best;
}
int main(int argc,char**argv){
  t=atoi(argv[1]); an=atol(argv[2]); ad=atol(argv[3]);
  int mn=1000; unsigned arg=0; long cnt=0;
  for(unsigned c=0;c<(1u<<(t-1));c++){ // colour swap symmetry: bit t-1 fixed to 0
    int g=gval(c); if(g<mn){mn=g;arg=c;cnt=0;} if(g==mn) cnt++; }
  printf("%d %ld/%ld %d ",t,an,ad,mn);
  for(int i=0;i<t;i++) putchar(((arg>>i)&1)?'B':'R'); printf(" %ld\n",cnt);
  return 0;
}
