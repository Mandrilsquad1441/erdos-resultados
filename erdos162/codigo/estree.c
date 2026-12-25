// Erdős–Szekeres tree count: N(h) = 1 if h+x contains an alpha-poor set of size >= s (x = any
// final symbol; the last symbol never colours an edge), else N(h) = N(hR) + N(hB).
// Then R_alpha(s) <= N(empty): every 2-colouring of K_n with n >= N(empty) has an alpha-poor
// set of size >= s.  DP from the front: picking j adds (#picked earlier of colour b) b-edges.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MX 48
typedef long long ll;
static ll an, ad; static int s;
static const int INF = 1<<29;
// dp[b][k][m]: min #b-edges over k-subsets of the current string with m picked of colour b
static int dp[MX+1][2][MX+1][MX+1];
static int len=0; static char str[MX+2];
static long nodes=0;
static int success_after_dummy(int L){ // string of length L in dp level L; add dummy symbol
  // dummy last element j: picking it adds m (earlier picked b-elements), any colour
  for(int b=0;b<2;b++) for(int k=s;k<=L+1;k++){
    int best=INF;
    for(int m=0;m<=k;m++){
      int v=dp[L][b][k][m]; if(v<best) best=v;            // dummy not picked
      if(k>=1){ int w=dp[L][b][k-1][m]; if(w<INF && w+m<best) best=w+m; } // dummy picked (adds m)
    }
    if(best<INF && (ll)best*ad*2 <= an*(ll)k*(k-1)) return 1;
  }
  return 0;
}
static void extend(int L, int x){ // level L -> L+1 appending colour x (0=R,1=B)
  for(int b=0;b<2;b++){
    for(int k=0;k<=L+2 && k<=MX;k++) for(int m=0;m<=MX;m++) dp[L+1][b][k][m]=INF;
    for(int k=0;k<=L;k++) for(int m=0;m<=k;m++){ int v=dp[L][b][k][m]; if(v>=INF) continue;
      if(v<dp[L+1][b][k][m]) dp[L+1][b][k][m]=v;                       // not picked
      int m2=m+(x==b); int w=v+m; if(w<dp[L+1][b][k+1][m2]) dp[L+1][b][k+1][m2]=w; } // picked
  }
}
static ll N(int L){
  nodes++;
  if(success_after_dummy(L)) return 1;
  if(L>=MX-1){ fprintf(stderr,"depth overflow\n"); exit(1);}
  ll tot=0;
  for(int x=0;x<2;x++){ extend(L,x); str[L]= x?'B':'R'; tot+=N(L+1); }
  return tot;
}
int main(int argc,char**argv){
  an=atoll(argv[1]); ad=atoll(argv[2]); int smax=atoi(argv[3]);
  for(s=2;s<=smax;s++){
    for(int b=0;b<2;b++){ for(int k=0;k<=MX;k++) for(int m=0;m<=MX;m++) dp[0][b][k][m]=INF; dp[0][b][0][0]=0; }
    nodes=0; ll n=N(0);
    printf("alpha=%lld/%lld s=%d N=%lld log2N/s=%.4f nodes=%ld\n",an,ad,s,n, log2((double)n)/s, nodes); fflush(stdout);
  }
}
