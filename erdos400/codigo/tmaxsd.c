#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static int sdig(ll x, int p){ int s=0; while(x){ s+=x%p; x/=p; } return s; }
static int maxsd(ll lo, ll hi, int p){
  int d[64], k=0; ll h=hi; while(h){ d[k++]=h%p; h/=p; }
  int bestv = sdig(hi,p);
  ll prefix=0; int prefsum=0; ll pj=1; for(int j=1;j<k;j++) pj*=p;
  ll pk=pj;
  for(int j=k-1;j>=0;j--){
    if(d[j]>0){
      ll cand = prefix + (ll)(d[j]-1)*pk + (pk-1);
      if(cand>=lo){ int v = prefsum + d[j]-1 + (p-1)*j; if(v>bestv) bestv=v; }
    }
    prefix += (ll)d[j]*pk; prefsum += d[j]; pk/=p;
  }
  return bestv;
}
int main(){ srand(7); long bad=0, tests=0;
  for(int it=0; it<300000; it++){ int p = (it%2)?3:5; ll lo = rand()%3000000; ll len = rand()% (1<<(rand()%13)); ll hi=lo+len;
    int b=0; for(ll x=lo;x<=hi;x++){ int s=sdig(x,p); if(s>b) b=s; } tests++; if(b!=maxsd(lo,hi,p)) { bad++; if(bad<5) printf("bad lo=%lld hi=%lld p=%d %d %d\n",lo,hi,p,b,maxsd(lo,hi,p)); } }
  printf("tests=%ld bad=%ld\n",tests,bad); }
