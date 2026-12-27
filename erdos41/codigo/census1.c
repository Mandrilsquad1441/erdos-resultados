// Census of B_3 chains under density deadlines (first program, bitmap of triple sums).
// Same definitions as chain.c: c = p/q, window start X, deadlines t_m.  Enumerates ALL sequences
// 1 = a_1 < a_2 < ... with a_m <= t_m whose multiset triple sums are pairwise distinct; no other pruning.
// usage: census1 p q X [maxlen [SD SN SI]]
// optional sharding: only the prefixes of length SD whose index (in search order) is = SI mod SN are explored;
// counts for levels >= SD add up over the SN shards (levels < SD are then counted in every shard).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KM 40
static int S[KM],ns; static unsigned char *used; static int *stack; static int sp;
static long long t[KM+2]; static long long cnt[KM+2]; static int bestlen,best[KM],maxlen; static long long cap;
static int try_add(int x){ int sp0=sp;
  #define PUT(v) { int vv=(v); if(used[vv]) goto fail; used[vv]=1; stack[sp++]=vv; }
  PUT(3*x);
  for(int i=0;i<ns;i++){ int y=S[i]; PUT(2*x+y); PUT(x+2*y); for(int j=i+1;j<ns;j++) PUT(x+y+S[j]); }
  S[ns++]=x; return 1;
  fail: while(sp>sp0) used[stack[--sp]]=0; return 0; }
static void undo(int sp0){ while(sp>sp0) used[stack[--sp]]=0; ns--; }
static int SD=0,SN=1,SI=0; static long long pidx=0;
static void rec(void){
  if(ns==SD){ long long id=pidx++; if(id%SN!=SI) return; }
  cnt[ns]++; if(ns>bestlen){ bestlen=ns; memcpy(best,S,sizeof(int)*ns); }
  if(ns>=maxlen) return;
  long long hi=t[ns+1]; if(hi>cap) hi=cap;
  for(int x=S[ns-1]+1;x<=hi;x++){ int sp0=sp; if(!try_add(x)) continue; rec(); undo(sp0); }
}
int main(int argc,char**argv){
  long long p=atoll(argv[1]), q=atoll(argv[2]), X=atoll(argv[3]); maxlen=argc>4?atoi(argv[4]):KM-2;
  if(argc>7){ SD=atoi(argv[5]); SN=atoi(argv[6]); SI=atoi(argv[7]); }
  long long p3=p*p*p,q3=q*q*q; int k0=1; while((long long)k0*k0*k0*q3<p3*X) k0++;
  for(int m=1;m<=KM;m++){ long long v=((long long)(m-1)*(m-1)*(m-1)*q3)/p3+1; t[m]=(m<=k0||v<X)?X:v; }
  cap=t[maxlen<KM?maxlen+1:KM]; if(cap>3000000) cap=3000000;
  used=calloc(3*cap+16,1); stack=malloc(sizeof(int)*KM*KM*KM);
  try_add(1); rec();
  printf("CENSUS1 c=%lld/%lld X=%lld need(X)=%d maxlen=%d\n",p,q,X,k0,maxlen);
  if(SN>1) printf("shard depth=%d index=%d of %d\n",SD,SI,SN);
  for(int m=1;m<=bestlen;m++) printf("len %d deadline %lld count %lld\n",m,t[m],cnt[m]);
  printf("Kstar=%d next_deadline=%lld first:",bestlen,t[bestlen+1]); for(int i=0;i<bestlen;i++) printf(" %d",best[i]); printf("\n");
  return 0;
}
