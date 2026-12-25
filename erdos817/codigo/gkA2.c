// Program A. Erdos 817: exhaustive enumeration of sets A subset [1..N], |A|<=n, whose subset-sum set H(A)
// has no non-constant k-term AP. Increasing-order DFS, bitset H, AP test by shift-and.
// usage: gkA k n N [mode]   mode 0: full counts V_j (number of valid j-subsets of [1..N]), j=1..n, plus first witness
//                           mode 1: stop at first valid n-subset
//                           mode 2: only sets whose largest element is N; stop at first valid n-subset
//                           mode 3: only sets whose largest element is N; full counts
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
#define WMAX 48
static int k,n,N,mode,W; static unsigned long long cnt[40]; static int cur[40], wit[40], havewit=0; static unsigned long long nodes=0;
static inline void shr(const u64*a,int s,u64*o){ int ws=s>>6,bs=s&63; for(int i=0;i<W;i++){ u64 v=0; if(i+ws<W){ v=a[i+ws]>>bs; if(bs&&i+ws+1<W) v|=a[i+ws+1]<<(64-bs);} o[i]=v; } }
static inline void shl_or(const u64*a,int s,u64*o){ int ws=s>>6,bs=s&63; for(int i=W-1;i>=0;i--){ u64 v=0; if(i-ws>=0){ v=a[i-ws]<<bs; if(bs&&i-ws-1>=0) v|=a[i-ws-1]>>(64-bs);} o[i]=a[i]|v; } }
static int apfree(const u64*H,int maxsum){
  u64 X[WMAX],T[WMAX];
  for(int d=1; d*(k-1)<=maxsum; d++){
    shr(H,d,T); u64 any=0; for(int i=0;i<W;i++){ X[i]=H[i]&T[i]; any|=X[i]; }
    int j=2; while(any && j<k){ shr(X,d,T); any=0; for(int i=0;i<W;i++){ X[i]&=T[i]; any|=X[i]; } j++; }
    if(any) return 0;
  }
  return 1;
}
static int rec(int depth,int last,const u64*H,int sum){
  int top=(mode>=2)?N-1:N; for(int a=last+1; a<=((mode==1||mode==2)?top-(n-depth-1):top); a++){
    u64 H2[WMAX]; shl_or(H,a,H2); nodes++;
    if(!apfree(H2,sum+a)) continue;
    cur[depth]=a; cnt[depth+1]++;
    if(depth+1==n){ if(!havewit){ havewit=1; memcpy(wit,cur,sizeof cur);} if(mode==1||mode==2) return 1; }
    else if(rec(depth+1,a,H2,sum+a)) return 1;
  }
  return 0;
}
int main(int c,char**v){ k=atoi(v[1]); n=atoi(v[2]); N=atoi(v[3]); mode=c>4?atoi(v[4]):0; W=(n*N+64)/64+1; if(W>WMAX){fprintf(stderr,"too big\n");return 2;}
  u64 H[WMAX]; memset(H,0,sizeof H); H[0]=1;
  if(mode>=2){ u64 H2[WMAX]; shl_or(H,N,H2); n--; if(n==0){ havewit=1; } else rec(0,0,H2,N); n++; if(havewit) wit[n-1]=N; }
  else rec(0,0,H,0);
  printf("A k=%d n=%d N=%d V:",k,n,N); for(int j=1;j<=(mode>=2?n-1:n);j++) printf(" %llu",cnt[j]); printf(" nodes=%llu",nodes);
  if(havewit){ printf(" witness:"); for(int j=0;j<n;j++) printf(" %d",wit[j]); } else printf(" none"); printf("\n"); return 0; }
