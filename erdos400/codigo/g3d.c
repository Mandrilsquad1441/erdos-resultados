/* g3d.c -- third program for g_3(n) (OEIS A400981), written separately from g3a.c.
   Criterion (Lemma 1 of the write-up): with S = n+t, Q = (n+1)...(n+t),
     a!b!c! | n!  <=>  for every prime p | Q:  v_p(a!)+v_p(b!)+v_p(c!) <= v_p(n!).
   Search: binary digits from the top; the state is (carry demanded from the lower
   bits, number of carries counted so far, order flags a>=b>=c). The number of
   binary carries of a+b+c equals v_2(S!/(a!b!c!)) and must reach
   v_2(Q) = v_2(S!) - v_2(n!). best[i][k] is the largest number of carries the
   bits below position i can still produce when they must deliver carry k.
   No base-3 or base-5 pruning; leaves are checked with Legendre's formula for
   every prime dividing Q (found by trial division), p = 2 included.
   Every level is searched from scratch (no witness is inherited from n-1).
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef long long ll;
typedef unsigned long long ull;

static ll curN, curS;
static int nbits, sb[64];
static int best[64][3];
static int want2;
static ll P[700]; static int nP;
static ll W[3];
static ll leafcount;
static int need3, need5;   /* t + s_3(n), t + s_5(n): lower bounds for s_p(a)+s_p(b)+s_p(c) */

static int sdig(ll x, int p){ int s=0; while(x){ s+=x%p; x/=p; } return s; }
/* maximum base-p digit sum of an integer in [lo,hi] (0 <= lo <= hi) */
static int maxsd(ll lo, ll hi, int p){
  int d[64], k=0; ll h=hi; while(h){ d[k++]=h%p; h/=p; }
  int bestv = sdig(hi,p);
  /* candidates: keep digits of hi above position j, lower digit j by one, fill below with p-1 */
  ll prefix=0; int prefsum=0; ll pj=1; for(int j=1;j<k;j++) pj*=p;
  /* walk from the top digit down */
  ll pk=pj;
  for(int j=k-1;j>=0;j--){
    if(d[j]>0){
      ll cand = prefix + (ll)(d[j]-1)*pk + (pk-1);   /* digits below j all p-1 */
      if(cand>=lo){ int v = prefsum + d[j]-1 + (p-1)*j; if(v>bestv) bestv=v; }
    }
    prefix += (ll)d[j]*pk; prefsum += d[j]; pk/=p;
  }
  return bestv;
}

static ll vfact(ll m, ll p){ ll r=0; while(m>=p){ m/=p; r+=m; } return r; }

static int check(ll a, ll b, ll c){
  leafcount++;
  if(c==0) return 0;
  for(int k=0;k<nP;k++){
    ll p=P[k];
    if(vfact(a,p)+vfact(b,p)+vfact(c,p) > vfact(curN,p)) return 0;
  }
  W[0]=a; W[1]=b; W[2]=c; return 1;
}

/* pos: bit being decided; dem: carry that bits <= pos must send to bit pos+1;
   cnt: carries already counted (carries into bits > pos); oa: a==b so far; ob: b==c so far */
static int search(int pos, int dem, int cnt, int oa, int ob, ll a, ll b, ll c){
  for(int u=0;u<8;u++){
    int xa=(u>>2)&1, xb=(u>>1)&1, xc=u&1;
    if(oa && xa<xb) continue;
    if(ob && xb<xc) continue;
    int cin = sb[pos] + 2*dem - xa - xb - xc;   /* carry needed into this bit */
    if(cin<0 || cin>2) continue;
    ll na=a|((ll)xa<<pos), nb=b|((ll)xb<<pos), nc=c|((ll)xc<<pos);
    if(pos==0){
      if(cin!=0 || cnt<want2) continue;
      if(check(na,nb,nc)) return 1;
      continue;
    }
    if(best[pos][cin] < 0) continue;
    if(cnt + cin + best[pos][cin] < want2) continue;
    if(pos<=12){
      ll span=((ll)1<<pos)-1;
      if(maxsd(na,na+span,3)+maxsd(nb,nb+span,3)+maxsd(nc,nc+span,3) < need3) continue;
      if(maxsd(na,na+span,5)+maxsd(nb,nb+span,5)+maxsd(nc,nc+span,5) < need5) continue;
    }
    if(search(pos-1, cin, cnt+cin, oa&&(xa==xb), ob&&(xb==xc), na, nb, nc)) return 1;
  }
  return 0;
}

static void addP(ll p){ for(int k=0;k<nP;k++) if(P[k]==p) return; P[nP++]=p; }

static int level_ok(ll n, int t){
  curN=n; curS=n+t; nP=0;
  for(int i=1;i<=t;i++){
    ll m=n+i;
    for(ll d=2; d*d<=m; d++) if(m%d==0){ addP(d); while(m%d==0) m/=d; }
    if(m>1) addP(m);
  }
  want2 = (int)(vfact(curS,2) - vfact(n,2));
  need3 = t + sdig(n,3); need5 = t + sdig(n,5);
  nbits=0; while(((ull)1<<nbits) <= (ull)curS) nbits++;
  for(int i=0;i<nbits;i++) sb[i]=(curS>>i)&1;
  /* best[i][k], i>=1: bits 0..i-1 must deliver carry k into bit i;
     carries counted: those into bits 1..i-1 */
  for(int k=0;k<3;k++){ int w=sb[0]+2*k; best[1][k] = (w<=3)?0:-1; }
  for(int i=2;i<=nbits;i++) for(int k=0;k<3;k++){
    int r=-1;
    for(int kk=0;kk<3;kk++){
      int w=sb[i-1]+2*k-kk; if(w<0||w>3) continue;
      if(best[i-1][kk]<0) continue;
      if(kk+best[i-1][kk] > r) r=kk+best[i-1][kk];
    }
    best[i][k]=r;
  }
  return search(nbits-1, 0, 0, 1, 1, 0, 0, 0);
}

int main(int argc, char **argv){
  if(argc<2){ fprintf(stderr,"usage: g3d N [out]\n"); return 1; }
  ll N=atoll(argv[1]); FILE *f = argc>2 ? fopen(argv[2],"w") : stdout;
  fprintf(f,"0 3 1 1 1\n");
  int g=3; ll total=3; clock_t t0=clock();
  for(ll n=1;n<=N;n++){
    int t = g-1 < 2 ? 2 : g-1;
    if(!level_ok(n,t)){ fprintf(stderr,"inconsistency at n=%lld level %d\n",n,t); return 3; }
    ll x=W[0],y=W[1],z=W[2];
    while(level_ok(n,t+1)){ t++; x=W[0]; y=W[1]; z=W[2]; }
    g=t; total+=g;
    fprintf(f,"%lld %d %lld %lld %lld\n",n,g,x,y,z);
    if(n%50000==0){ fprintf(stderr,"n=%lld total=%lld leaves=%lld cpu=%.1fs\n",n,total,leafcount,(double)(clock()-t0)/CLOCKS_PER_SEC); fflush(f); }
  }
  fprintf(stderr,"done N=%lld total=%lld leaves=%lld cpu=%.1fs\n",N,total,leafcount,(double)(clock()-t0)/CLOCKS_PER_SEC);
  if(f!=stdout) fclose(f);
  return 0;
}
