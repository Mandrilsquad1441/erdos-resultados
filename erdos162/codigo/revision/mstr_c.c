/* m_alpha(t) by DFS from the right; independent of the authors' code.
   red(X) = sum over elements of X coloured R of (#later elements of X).
   f[d][r] = min red over r-subsets of suffix of length d; g = max. */
#include "common.h"
static int t; static ll P,Q; static int best; static char bests[64]; static char cur[64];
static int f[64][64], g[64][64];
static long long nleaf=0, nbest=0;
static int Mof(int d){ /* d == t */
  int M=0;
  for (int s=1;s<=t;s++){ ll C2=(ll)s*(s-1)/2; ll minred=f[t][s], maxred=g[t][s];
    if (poorcnt(minred,s,P,Q) || poorcnt(C2-maxred,s,P,Q)) M=s; }
  return M;
}
static void dfs(int d){ /* f[d] computed for suffix positions t-d+1..t */
  if (d==t){ nleaf++; int M=Mof(d); if (M<best){best=M; nbest=0; memcpy(bests,cur,t); bests[t]=0;} if (M==best) nbest++; return; }
  int pos=t-d-1; /* 0-based position to add */
  for (int c=0;c<2;c++){ /* 0=R 1=B */
    if (d==0 && c==1) continue; /* last symbol irrelevant */
    cur[pos]= c? 'B':'R';
    int *fo=f[d], *go=g[d], *fn=f[d+1], *gn=g[d+1];
    fn[0]=0; gn[0]=0;
    for (int r=1;r<=d+1;r++){
      int w = (c==0)? (r-1):0;
      int a1 = (r<=d)? fo[r] : 1<<29, b1 = fo[r-1]+w;
      fn[r] = a1<b1? a1:b1;
      int a2 = (r<=d)? go[r] : -(1<<29), b2 = go[r-1]+w;
      gn[r] = a2>b2? a2:b2;
    }
    dfs(d+1);
  }
}
int main(int argc,char**argv){
  int tmax=atoi(argv[1]); P=atoll(argv[2]); Q=atoll(argv[3]);
  for (t=2;t<=tmax;t++){
    best=1<<30; f[0][0]=0; g[0][0]=0; nleaf=0; dfs(0);
    ll fl=floor_t_over_gamma(P,Q,t);
    printf("%d %lld/%lld m=%d floor(t/g)=%lld diff=%lld ext=%s minimizers(last fixed)=%lld %s\n",t,P,Q,best,fl,(ll)best-fl,bests,nbest, best<fl?"VIOLATION":"");
    fflush(stdout);
  }
}
