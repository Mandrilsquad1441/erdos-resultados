/* g3b.c -- second, separately written program for g_3(n), n <= N.
   g_3(n) = max{ a+b+c-n : a,b,c >= 1, a!b!c! divides n! }  (OEIS A400981).

   Differences from g3a.c on purpose:
   - least-significant-bit-first carry DP over ORDERED triples (x,y,z) with
     x+y+z = S = n+t; the canonical order x>=y>=z>=1 is imposed only at the leaf;
   - pruning only by the 2-adic condition (exact bound on carries still
     obtainable in the higher bits), no base-3/base-5 interval bounds;
   - the leaf test uses Legendre's formula v_p(m!) = sum_k floor(m/p^k)
     directly, for p = 2 and for every prime p dividing (n+1)...(n+t),
     the primes being found by trial division;
   - for every n a witness is searched afresh at level t = max(2, g(n-1)-1)
     (no inherited witness), then t+1, t+2, ... until the first failure.
   Criterion used (proof in the write-up): with Q = (n+1)...(n+t),
   a!b!c! | n!  <=>  v_p(a!)+v_p(b!)+v_p(c!) <= v_p(n!) for every prime p | Q,
   because S!/(a!b!c!) = n! Q/(a!b!c!) is an integer, so for p not dividing Q
   the inequality holds automatically.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef long long ll;
static int Lb;            /* number of bits of S */
static int bitS[48];
static int H[48][3];      /* H[j][c]: max carries into bits j+1..Lb-1, carry c into bit j */
static int need;          /* v_2(Q) */
static int nprime; static ll plist[600];
static ll Nn, Sv;
static ll fx, fy, fz;     /* witness */
static ll cntleaf;

static ll legendre(ll m, ll p){ ll e=0; while(m){ m/=p; e+=m; } return e; }

static int leaf(ll x, ll y, ll z){
  cntleaf++;
  if(!(x>=y && y>=z && z>=1)) return 0;
  for(int k=0;k<nprime;k++){
    ll p=plist[k];
    if(legendre(x,p)+legendre(y,p)+legendre(z,p) > legendre(Nn,p)) return 0;
  }
  fx=x; fy=y; fz=z; return 1;
}

static int go(int j, int c, int acc, ll x, ll y, ll z){
  if(j==Lb) return (c==0) ? leaf(x,y,z) : 0;
  for(int m=0;m<8;m++){
    int bx=m&1, by=(m>>1)&1, bz=(m>>2)&1;
    int tot=bx+by+bz+c;
    if((tot&1)!=bitS[j]) continue;
    int c2=(tot-bitS[j])>>1;
    int acc2 = acc + ((j+1<=Lb-1) ? c2 : 0);
    if(j+1==Lb && c2!=0) continue;
    if(H[j+1][c2] < 0) continue;
    if(acc2 + H[j+1][c2] < need) continue;
    if(go(j+1,c2,acc2, x|((ll)bx<<j), y|((ll)by<<j), z|((ll)bz<<j))) return 1;
  }
  return 0;
}

static int feasible(ll n, int t){
  Nn=n; Sv=n+t;
  /* primes dividing Q by trial division, and v_2(Q) */
  nprime=0; need=0;
  for(int i=1;i<=t;i++){
    ll m=n+i;
    while(m%2==0){ m/=2; need++; }
    for(ll d=3; d*d<=m; d+=2){
      if(m%d==0){ int seen=0; for(int k=0;k<nprime;k++) if(plist[k]==d) seen=1; if(!seen) plist[nprime++]=d; while(m%d==0) m/=d; }
    }
    if(m>1){ int seen=0; for(int k=0;k<nprime;k++) if(plist[k]==m) seen=1; if(!seen) plist[nprime++]=m; }
  }
  plist[nprime++]=2; /* re-check p=2 by Legendre as well */
  Lb=0; while((1LL<<Lb) <= Sv) Lb++;
  for(int j=0;j<Lb;j++) bitS[j]=(Sv>>j)&1;
  /* H table from the top */
  for(int c=0;c<3;c++) H[Lb][c] = (c==0)?0:-1000;
  for(int j=Lb-1;j>=0;j--) for(int c=0;c<3;c++){
    int best=-1000;
    for(int m=0;m<8;m++){ int tot=(m&1)+((m>>1)&1)+((m>>2)&1)+c; if((tot&1)!=bitS[j]) continue; int c2=(tot-bitS[j])>>1;
      if(H[j+1][c2]<0) continue; int v=((j+1<=Lb-1)?c2:0)+H[j+1][c2]; if(v>best) best=v; }
    H[j][c]=best;
  }
  return go(0,0,0,0,0,0);
}

int main(int argc,char**argv){
  if(argc<2){ fprintf(stderr,"usage: g3b N [out]\n"); return 1; }
  ll N=atoll(argv[1]);
  FILE*out=argc>2?fopen(argv[2],"w"):stdout;
  fprintf(out,"0 3 1 1 1\n");
  int prev=3; ll sum=3; clock_t t0=clock();
  for(ll n=1;n<=N;n++){
    int t = prev-1; if(t<2) t=2;
    if(!feasible(n,t)){ fprintf(stderr,"ERROR: level %d not feasible at n=%lld\n",t,n); return 2; }
    ll a=fx,b=fy,c=fz;
    while(feasible(n,t+1)){ t++; a=fx; b=fy; c=fz; }
    fprintf(out,"%lld %d %lld %lld %lld\n",n,t,a,b,c);
    prev=t; sum+=t;
    if(n%10000==0){ fprintf(stderr,"n=%lld sum=%lld leaves=%lld time=%.1fs\n",n,sum,cntleaf,(double)(clock()-t0)/CLOCKS_PER_SEC); fflush(out); }
  }
  fprintf(stderr,"done N=%lld sum=%lld leaves=%lld time=%.1fs\n",N,sum,cntleaf,(double)(clock()-t0)/CLOCKS_PER_SEC);
  if(out!=stdout) fclose(out);
  return 0;
}
