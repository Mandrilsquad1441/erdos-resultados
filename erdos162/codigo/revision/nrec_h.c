/* N(h) recursion of Observation 5, computed independently by a left-to-right DP.
   F[l] = min over l-subsets {y1<..<yl} of prefix h of sum_{j} [c_{yj}=R]*(s-j); G = max. */
#include "common.h"
static ll P,Q; static int s; static int F[80][80], G[80][80]; static ll nodes; static ll hist[100];
static ll N(int L){ /* F[L],G[L] valid for prefix length L */
  nodes++;
  if (L >= s-1){ ll C2=(ll)s*(s-1)/2; ll mn=F[L][s-1], mx=G[L][s-1];
    if (poorcnt(mn,s,P,Q) || poorcnt(C2-mx,s,P,Q)) { hist[L]++; return 1; } }
  if (L>70){ fprintf(stderr,"depth\n"); exit(1); }
  ll tot=0;
  for (int c=0;c<2;c++){
    int *fo=F[L],*go=G[L],*fn=F[L+1],*gn=G[L+1]; fn[0]=0; gn[0]=0;
    int top = (L+1 < s-1)? L+1 : s-1;
    for (int l=1;l<=top;l++){ int w=(c==0)? (s-l):0;
      int a1=(l<=L)? fo[l]:(1<<29), b1=fo[l-1]+w; fn[l]=a1<b1?a1:b1;
      int a2=(l<=L)? go[l]:-(1<<29), b2=go[l-1]+w; gn[l]=a2>b2?a2:b2; }
    tot += N(L+1);
  }
  return tot;
}
int main(int argc,char**argv){
  P=atoll(argv[1]); Q=atoll(argv[2]); int smax=atoi(argv[3]);
  for (s=1;s<=smax;s++){ nodes=0; F[0][0]=0; G[0][0]=0; ll n=N(0);
    ll ub_exp=0; while(!gamma_le(P,Q,s,ub_exp)) ub_exp++; /* ceil(gamma s) */
    printf("alpha=%lld/%lld s=%d N=%lld nodes=%lld  2^(ceil(gs)-1)=2^%lld %s\n",P,Q,s,n,nodes,ub_exp-1, (n <= (1LL<<(ub_exp-1)))?"ok":"EXCEEDS");
    fflush(stdout); if(s==smax){ for(int d=0;d<100;d++) if(hist[d]) printf("  leaves with |h|=%d : %lld\n",d,hist[d]); } memset(hist,0,sizeof hist);}
}
