// Independent census of B_3 chains under density deadlines (second program, forbidden-counter method).
// c = p/q, window start X.  Deadlines t_m as in the write-up: t_m = X for m <= need(X), else floor((m-1)^3 q^3/p^3)+1.
// Enumerates ALL sequences 1 = a_1 < a_2 < ... with a_m <= t_m that are B_3 sets (no other pruning) and prints, for
// every length m, the number of such sequences, plus the lexicographically first sequence of maximal length.
// Method: a counter F[x] = number of reasons why x cannot be added to the current set S:
//   (1) 3x in T  (2) 2x+y in T  (3) x+p in T  (4) 2x in P  (5) x = p-y with y not a summand of p
// where T = multiset triple sums of S, P = multiset pair sums of S.  F is updated incrementally.
// usage: census2 p q X [maxlen [SD SN SI]]
// optional sharding: only the prefixes of length SD whose index (in search order) is = SI mod SN are explored;
// counts for levels >= SD add up over the SN shards (levels < SD are then counted in every shard).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KM 40
typedef long long ll;
static ll t[KM+2]; static int cap;
static int S[KM], n;               // current set
static int *P, nP;                 // pair sums (as values), P1/P2 = indices of summands
static int *P1, *P2;
static int *T, nT;                 // triple sums
static int *F;                     // forbidden counters, index 0..cap
static ll cnt[KM+2]; static int bestlen; static int best[KM]; static int maxlen;
static inline void bump(int x,int d){ if(x>0 && x<=cap) F[x]+=d; }
static void apply(int w,int d){ // account (d=+1) or remove (d=-1) the effect of w, S = S_old (n elements) before the call
  // new pair sums: w+y (y in S_old), 2w ; new triple sums: w+p (p in P_old), 2w+y, 3w
  int nPo=nP, nTo=nT;
  if(d>0){ for(int i=0;i<n;i++){ P[nP]=w+S[i]; P1[nP]=i; P2[nP]=n; nP++; } P[nP]=2*w; P1[nP]=n; P2[nP]=n; nP++;
           for(int i=0;i<nPo;i++) T[nT++]=w+P[i]; for(int i=0;i<n;i++) T[nT++]=2*w+S[i]; T[nT++]=3*w; S[n]=w; }
  else   { nPo=nP-(n+1); nTo=nT-(nPo+n+1); }
  int nn=n+1; // size including w (S[n]=w in both cases)
  // (1),(2),(3) for new t against everything; for old t against new y=w and new p
  for(int i=nTo;i<nTo+(nPo+n+1);i++){ int tv=T[i];
    if(tv%3==0) bump(tv/3,d);
    for(int j=0;j<nn;j++){ int v=tv-S[j]; if(v>0 && (v&1)==0) bump(v>>1,d); }
    for(int j=0;j<nPo+n+1;j++) bump(tv-P[j],d); }
  for(int i=0;i<nTo;i++){ int tv=T[i];
    { int v=tv-w; if(v>0 && (v&1)==0) bump(v>>1,d); }
    for(int j=nPo;j<nPo+n+1;j++) bump(tv-P[j],d); }
  // (4),(5) for new p ; (5) for old p with y=w
  for(int j=nPo;j<nPo+n+1;j++){ int pv=P[j]; if((pv&1)==0) bump(pv>>1,d);
    for(int i=0;i<nn;i++){ if(i==P1[j]||i==P2[j]) continue; bump(pv-S[i],d); } }
  for(int j=0;j<nPo;j++) bump(P[j]-w,d);
  if(d>0){ n=nn; } else { nP=nPo; nT=nTo; }
}
static int SD=0,SN=1,SI=0; static long long pidx=0;
static void rec(void){
  if(n==SD){ long long id=pidx++; if(id%SN!=SI) return; }
  cnt[n]++;
  if(n>bestlen){ bestlen=n; memcpy(best,S,sizeof(int)*n); }
  if(n>=maxlen) return;
  ll hi=t[n+1]; if(hi>cap) hi=cap;
  for(int x=S[n-1]+1;x<=hi;x++){ if(F[x]) continue; apply(x,+1); rec(); n--; apply(x,-1); }
}
int main(int argc,char**argv){
  ll p=atoll(argv[1]), q=atoll(argv[2]), X=atoll(argv[3]); maxlen=argc>4?atoi(argv[4]):KM-2;
  if(argc>7){ SD=atoi(argv[5]); SN=atoi(argv[6]); SI=atoi(argv[7]); }
  ll p3=p*p*p,q3=q*q*q; int k0=1; while((ll)k0*k0*k0*q3<p3*X) k0++;
  for(int m=1;m<=KM;m++){ ll v=((ll)(m-1)*(m-1)*(m-1)*q3)/p3+1; t[m]=(m<=k0||v<X)?X:v; }
  cap=(int)t[maxlen<KM?maxlen+1:KM]; if(cap>3000000) cap=3000000;
  P=malloc(sizeof(int)*KM*KM); P1=malloc(sizeof(int)*KM*KM); P2=malloc(sizeof(int)*KM*KM); T=malloc(sizeof(int)*KM*KM*KM); F=calloc(cap+2,sizeof(int));
  n=0; nP=0; nT=0; apply(1,+1);
  rec();
  printf("CENSUS2 c=%lld/%lld X=%lld need(X)=%d maxlen=%d\n",p,q,X,k0,maxlen);
  if(SN>1) printf("shard depth=%d index=%d of %d\n",SD,SI,SN);
  for(int m=1;m<=bestlen;m++) printf("len %d deadline %lld count %lld\n",m,t[m],cnt[m]);
  printf("Kstar=%d next_deadline=%lld first:",bestlen,t[bestlen+1]); for(int i=0;i<bestlen;i++) printf(" %d",best[i]); printf("\n");
  return 0;
}
