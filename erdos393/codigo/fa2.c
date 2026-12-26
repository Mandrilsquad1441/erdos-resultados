// Program A for Erdos #393 / OEIS A388302: exact f(n) with certificate and exhaustive minimality.
// f(n) = min m>=1 such that n! = a_1*...*a_t, a_1<...<a_t = a_1+m (distinct positive integers).
// Input on stdin: n, then K, then K lines "t b_t" with b_t = floor((n!)^(1/t)) < 2^62
// (the driver handles every t whose b_t >= 2^62 separately, by a divisor count).
// Method: a factorization with t factors and span m <= n-3 has a_1 <= b_t < a_t (n! is never a
// perfect power) and all factors in [b_t-m+1, b_t+m], all dividing n!. We list every divisor of n!
// in the union of [b_t-(n-4), b_t+(n-3)], and for each window [x,y] of divisors with
// x <= b_t < y for some t and y-x <= n-3 whose divisors' product is a multiple of n!, we search
// exhaustively for a set O of interior divisors with prod(O) = prod(window)/n! (the omitted set).
// Windows are processed by increasing span; the first feasible one gives f(n); if none, f(n)=n-2.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef long long ll; typedef unsigned long long ull;

static int n, P; static int pr[400]; static int E[400];
static ull *D; static unsigned char *V; static ll ND=0, CAPD=0; // divisors and exponent vectors (P bytes each)
static int *cum; // cum[(ll)p*(ND+1)+k]

static void add_div(ull d, unsigned char *v){
  if(ND==CAPD){ CAPD = CAPD? CAPD*2 : 1<<16; D=realloc(D,CAPD*sizeof(ull)); V=realloc(V,(size_t)CAPD*P); }
  D[ND]=d; memcpy(V+(size_t)ND*P, v, P); ND++; }

// ---- DFS for omitted set ----
static int K; static int itm[4096]; static int need[400]; static int act[400], NA;
static int *suf; // suf[(k)*NA + a] remaining sum of exponents of active prime a over items k..K-1
static double *slog; static double ilog[4096];
static int chosen[4096]; static long long nodes;
// memo of failed states (k, need restricted to active primes); full keys stored, so no false hits
#define HBITS 22
#define HSIZE (1u<<HBITS)
static unsigned *hgen; static size_t *hoff; static unsigned curgen=0;
static unsigned short *arena; static size_t arenacap=0, arenaused=0;
static uint64_t keyhash(int k){ uint64_t h=1469598103934665603ULL ^ (uint64_t)k*0x9E3779B97F4A7C15ULL;
  for(int a=0;a<NA;a++){ h^=(uint64_t)need[act[a]]; h*=1099511628211ULL; } return h; }
static int memo_has(int k, uint64_t h){ size_t s=h&(HSIZE-1);
  while(hgen[s]==curgen){ unsigned short*q=arena+hoff[s]; if(q[0]==(unsigned short)k){ int eq=1; for(int a=0;a<NA;a++) if(q[1+a]!=(unsigned short)need[act[a]]){eq=0;break;} if(eq) return 1; } s=(s+1)&(HSIZE-1); }
  return 0; }
static size_t memo_count=0;
static void memo_add(int k, uint64_t h){ if(memo_count > HSIZE/2) return; if(arenaused+NA+1>arenacap) return;
  size_t s=h&(HSIZE-1); while(hgen[s]==curgen) s=(s+1)&(HSIZE-1);
  hgen[s]=curgen; hoff[s]=arenaused; arena[arenaused]=(unsigned short)k; for(int a=0;a<NA;a++) arena[arenaused+1+a]=(unsigned short)need[act[a]]; arenaused+=NA+1; memo_count++; }
static int dfs(int k){
  nodes++;
  int zero=1;
  for(int a=0;a<NA;a++){ int pp=act[a]; if(need[pp]){ zero=0; if(need[pp] > suf[k*NA+a]) return 0; } }
  if(zero) return 1;
  if(k>=K) return 0;
  uint64_t h=keyhash(k); if(memo_has(k,h)) return 0;
  unsigned char *v = V+(size_t)itm[k]*P; int fits=1;
  for(int a=0;a<NA;a++){ int pp=act[a]; if(v[pp]>need[pp]){fits=0;break;} }
  if(fits){ for(int a=0;a<NA;a++){int pp=act[a]; need[pp]-=v[pp];} chosen[k]=1;
    if(dfs(k+1)) return 1;
    chosen[k]=0; for(int a=0;a<NA;a++){int pp=act[a]; need[pp]+=v[pp];} }
  if(dfs(k+1)) return 1;
  memo_add(k,h); return 0;
}
static int lpf_idx(int k){ unsigned char*v=V+(size_t)k*P; for(int p=P-1;p>=0;p--) if(v[p]) return p; return -1; }
static int cmp_items(const void*a,const void*b){ int x=*(const int*)a, y=*(const int*)b; int px=lpf_idx(x), py=lpf_idx(y);
  if(px!=py) return py-px; return (D[x]<D[y])?1:(D[x]>D[y]?-1:0); }

typedef struct { ll span; ll i,j; } Win;
static int cmpw(const void*a,const void*b){ const Win*x=a,*y=b; if(x->span!=y->span) return x->span<y->span?-1:1; if(x->i!=y->i) return x->i<y->i?-1:1; return x->j<y->j?-1:(x->j>y->j); }

int main(void){
  if(scanf("%d",&n)!=1) return 1; int KT; if(scanf("%d",&KT)!=1) return 1;
  ull *bt=malloc(sizeof(ull)*(KT+1)); int *tt=malloc(sizeof(int)*(KT+1));
  for(int i=0;i<KT;i++){ if(scanf("%d %llu",&tt[i],&bt[i])!=2) return 1; }
  // primes and Legendre exponents
  P=0; for(int q=2;q<=n;q++){ int ip=1; for(int r=2;r*r<=q;r++) if(q%r==0){ip=0;break;} if(ip){ pr[P]=q; int e=0; ll pk=q; while(pk<=n){ e+=n/pk; pk*=q; } E[P]=e; P++; } }
  ll M = n-3; if(M<1){ printf("n=%d f=%d trivial\n",n,n>=3?n-2:1); return 0; }
  // intervals [b_t-(M-1), b_t+M], clipped at 2, merged
  // sort b
  for(int i=1;i<KT;i++){ ull b=bt[i]; int t=tt[i]; int j=i-1; while(j>=0 && bt[j]>b){ bt[j+1]=bt[j]; tt[j+1]=tt[j]; j--; } bt[j+1]=b; tt[j+1]=t; }
  unsigned char v[400];
  ull curlo=0, curhi=0; int have=0;
  for(int i=0;i<=KT;i++){
    ull lo=0,hi=0; if(i<KT){ lo = (bt[i] > (ull)(M-1)+2) ? bt[i]-(M-1) : 2; hi = bt[i]+M; }
    if(i<KT && have && lo<=curhi+1){ if(hi>curhi) curhi=hi; continue; }
    if(have){ // enumerate [curlo,curhi]
      for(ull d=curlo; d<=curhi; d++){ ull r=d; int ok=1; memset(v,0,P);
        for(int p=0;p<P && r>1;p++){ ull q=pr[p]; while(r%q==0){ r/=q; v[p]++; } if(v[p]>E[p]){ok=0;break;} }
        if(ok && r==1) add_div(d,v); }
    }
    if(i<KT){ curlo=lo; curhi=hi; have=1; }
  }
  // cumulative exponent sums
  cum = malloc(sizeof(int)*(size_t)P*(ND+1));
  for(int p=0;p<P;p++){ int *c=cum+(size_t)p*(ND+1); c[0]=0; for(ll k=0;k<ND;k++) c[k+1]=c[k]+V[(size_t)k*P+p]; }
  // collect covering windows
  Win *W=NULL; ll NW=0, CW=0; ll nstart=0;
  for(ll i=0;i<ND;i++){
    ull x=D[i];
    // smallest b_t >= x
    int lo=0, hi=KT; while(lo<hi){ int mid=(lo+hi)/2; if(bt[mid]>=x) hi=mid; else lo=mid+1; }
    if(lo>=KT) continue; ull bmin=bt[lo]; if(bmin >= x+(ull)M) continue; // need y>bmin, y<=x+M
    nstart++;
    // covering index: smallest jj (exclusive end) with cum[jj]-cum[i] >= E for all p
    ll J=i+1;
    for(int p=0;p<P;p++){ int *c=cum+(size_t)p*(ND+1); int target=c[i]+E[p]; if(c[ND]<target){ J=ND+1; break; }
      ll a=i+1,b=ND; while(a<b){ ll mid=(a+b)/2; if(c[mid]>=target) b=mid; else a=mid+1; } if(a>J) J=a; }
    if(J>ND) continue;
    for(ll j=J-1;j<ND;j++){ // window D[i..j]
      if(j<=i) continue; ull y=D[j]; if(y> x+(ull)M) break; if(y<=bmin) continue;
      if(NW==CW){ CW=CW?CW*2:1024; W=realloc(W,sizeof(Win)*CW); }
      W[NW].span=(ll)(y-x); W[NW].i=i; W[NW].j=j; NW++; }
  }
  qsort(W,NW,sizeof(Win),cmpw);
  ll best=n-2; ll bi=-1,bj=-1; long long totnodes=0; ll dfscalls=0;
  suf = malloc(sizeof(int)*4097*400); slog=malloc(sizeof(double)*4097);
  hgen=calloc(HSIZE,sizeof(unsigned)); hoff=malloc(HSIZE*sizeof(size_t)); arenacap=(size_t)96<<20; arena=malloc(arenacap*sizeof(unsigned short));
  for(ll w=0; w<NW; w++){
    if(W[w].span>=best) break;
    ll i=W[w].i, j=W[w].j;
    for(int p=0;p<P;p++){ int *c=cum+(size_t)p*(ND+1); need[p]=c[j+1]-c[i]-E[p]; }
    NA=0; for(int p=0;p<P;p++) if(need[p]>0) act[NA++]=p;
    K=0;
    for(ll k=i+1;k<j;k++){ unsigned char*vv=V+(size_t)k*P; int fits=1; for(int p=0;p<P;p++) if(vv[p]>need[p]){fits=0;break;} if(fits){ if(K>=4096){fprintf(stderr,"K overflow\n"); return 3;} itm[K++]=(int)k; } }
    qsort(itm,K,sizeof(int),cmp_items);
    for(int a=0;a<NA;a++) suf[K*NA+a]=0;
    for(int k=K-1;k>=0;k--){ unsigned char*vv=V+(size_t)itm[k]*P; for(int a=0;a<NA;a++) suf[k*NA+a]=suf[(k+1)*NA+a]+vv[act[a]]; }
    for(int k=0;k<K;k++) chosen[k]=0;
    nodes=0; dfscalls++; curgen++; memo_count=0; arenaused=0; for(int a=0;a<NA;a++) if(need[act[a]]>65535){fprintf(stderr,"need overflow\n"); return 4;}
    int ok=dfs(0); totnodes+=nodes;
    if(ok){ best=W[w].span; bi=i; bj=j;
      // certificate: window divisors minus omitted
      printf("n=%d f=%lld windows=%lld starts=%lld divs=%lld dfscalls=%lld nodes=%lld cert=",n,best,NW,nstart,ND,dfscalls,totnodes);
      // mark omitted
      char *om=calloc(j-i+1,1); for(int k=0;k<K;k++) if(chosen[k]) om[itm[k]-i]=1;
      int first=1; for(ll k=i;k<=j;k++) if(!om[k-i]){ printf(first?"%llu":",%llu",D[k]); first=0; }
      printf("\n"); free(om); break; }
  }
  if(bi<0){ printf("n=%d f=%d windows=%lld starts=%lld divs=%lld dfscalls=%lld nodes=%lld cert=TRIVIAL\n",n,n-2,NW,nstart,ND,dfscalls,totnodes); }
  return 0;
}
