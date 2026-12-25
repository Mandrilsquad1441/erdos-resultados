/* All strings with at most 4 maximal blocks (either starting colour), length t. Check M(c) >= floor(t/gamma)
   and record min M. */
#include "common.h"
static int t; static ll P,Q; static ll f[512],g[512]; static int c[512];
static int M_of(void){ int d=0; f[0]=0; g[0]=0;
  for (int i=t-1;i>=0;i--){ d++; f[d]=1LL<<60; g[d]=-(1LL<<60);
    for (int r=d;r>=1;r--){ ll w=(c[i]==0)?(r-1):0; ll b1=f[r-1]+w,b2=g[r-1]+w; if(b1<f[r]) f[r]=b1; if(b2>g[r]) g[r]=b2; } }
  int M=0; for(int s=1;s<=t;s++){ ll C2=(ll)s*(s-1)/2; if(poorcnt(f[s],s,P,Q)||poorcnt(C2-g[s],s,P,Q)) M=s; } return M; }
int main(int argc,char**argv){ P=atoll(argv[1]); Q=atoll(argv[2]); int T=atoi(argv[3]);
  long viol=0, n=0;
  for (t=4;t<=T;t++){ ll fl=floor_t_over_gamma(P,Q,t); int best=1<<30; int bb[4]={0};
    for (int a=1;a<=t;a++) for (int b=0;a+b<=t;b++) for (int cc=0;a+b+cc<=t;cc++){ int d=t-a-b-cc; if (b==0&&(cc>0||d>0)) continue; if(cc==0&&d>0) continue;
      for (int st=0;st<2;st++){ int p=0; for(int u=0;u<a;u++) c[p++]=st; for(int u=0;u<b;u++) c[p++]=1-st; for(int u=0;u<cc;u++) c[p++]=st; for(int u=0;u<d;u++) c[p++]=1-st;
        int M=M_of(); n++; if (M<fl){ viol++; printf("VIOL t=%d %d %d %d %d st=%d M=%d fl=%lld\n",t,a,b,cc,d,st,M,fl);} if(M<best){best=M; bb[0]=a;bb[1]=b;bb[2]=cc;bb[3]=d;} } }
    if (t%10==0) printf("t=%d floor=%lld minM(<=4 blocks)=%d at blocks %d,%d,%d,%d\n",t,fl,best,bb[0],bb[1],bb[2],bb[3]); }
  printf("alpha=%lld/%lld strings=%ld violations=%ld\n",P,Q,n,viol);
}
