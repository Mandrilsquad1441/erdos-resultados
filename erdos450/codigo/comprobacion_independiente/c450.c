/* Coordinator's own check for Erdős #450 (written without reading paseo450.c / huecos450.c).
   m is marked if some d with n<d<2n divides m; the marked set is periodic with period P=lcm(n+1..2n-1).
   Scan m=1..P+EXT with a segmented sieve; for every marked q and j<=J, d_j = min length of a run of consecutive integers
   containing j marked numbers (window ending at q).  EXT=(J+1)(n+1) covers every window that starts in [1,P]
   (gaps between marked numbers are <= n+1, since n+1 is a divisor in range).
   M(w)=max{j: d_j<=w} is exact for w<d_J.  y is bad iff M(y-1) > eps*y; Y = 1 + last bad y (0 if none).
   Tail: M is subadditive, so for w0 with delta = a*w0 - b*M(w0) > 0 and Q = ceil(max_{r<w0}(b*M(r)-a*(r+1))/delta),
   no y with y-1 >= Q*w0 is bad; the result is certified only when Q*w0 < d_J (all smaller y are read from the exact table). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64; typedef int64_t i64;
static u64 gcd(u64 a,u64 b){ while(b){u64 t=a%b;a=b;b=t;} return a; }
int main(int argc,char**argv){ int n=atoi(argv[1]); int J=atoi(argv[2]);
  u64 P=1; for(int d=n+1;d<=2*n-1;d++) P=P/gcd(P,d)*d;
  u64 EXT=(u64)(J+1)*(n+1); u64 END=P+EXT;
  u64 *dj=malloc(sizeof(u64)*(J+2)); for(int j=0;j<=J+1;j++) dj[j]=~0ULL;
  u64 *buf=malloc(sizeof(u64)*(4*(u64)J+8)); u64 nbuf=0; u64 marked_in_period=0;
  const u64 S=1<<22; uint8_t *seg=malloc(S);
  for(u64 L=1; L<=END; L+=S){ u64 R=L+S-1; if(R>END) R=END; u64 len=R-L+1; memset(seg,0,len);
    for(int d=n+1; d<=2*n-1; d++){ u64 st=((L+d-1)/d)*d; for(u64 m=st;m<=R;m+=d) seg[m-L]=1; }
    for(u64 i=0;i<len;i++){ if(!seg[i]) continue; u64 q=L+i; if(q<=P) marked_in_period++;
      if(nbuf==4*(u64)J+8){ memmove(buf,buf+nbuf-J,sizeof(u64)*J); nbuf=J; }
      buf[nbuf++]=q; u64 lim = nbuf<(u64)J? nbuf : (u64)J;
      u64 *b=buf+nbuf-1; for(u64 j=1;j<=lim;j++){ u64 w=q-b[-(i64)(j-1)]+1; if(w<dj[j]) dj[j]=w; } } }
  u64 W=dj[J]; /* M exact for w < W */
  int *M=malloc(sizeof(int)*(W+1)); { int j=0; for(u64 w=0;w<W;w++){ while(j+1<=J && dj[j+1]<=w) j++; M[w]=j; } }
  printf("n=%d P=%llu marked/period=%llu rho=%.4f J=%d d_J=%llu\n",n,(unsigned long long)P,(unsigned long long)marked_in_period,(double)marked_in_period/P,J,(unsigned long long)W);
  int E[4][2]={{1,2},{3,5},{2,3},{3,4}};
  for(int e=0;e<4;e++){ i64 a=E[e][0],b=E[e][1];
    if(b*(i64)marked_in_period >= a*(i64)P){ printf("  eps=%lld/%lld: eps <= rho, Y infinite\n",a,b); continue; }
    i64 lastbad=0; for(u64 y=1;y<=W;y++){ if(b*(i64)M[y-1] > a*(i64)y) lastbad=(i64)y; }
    /* tail certificate */
    i64 best=-1; u64 bw0=0; i64 bQ=0; i64 run=-(1LL<<62);
    for(u64 w0=1; w0<W; w0++){ i64 vr=b*(i64)M[w0-1]-a*(i64)w0; if(vr>run) run=vr; /* run = max_{r<w0} b M(r) - a(r+1) */
      i64 delta=a*(i64)w0-b*(i64)M[w0]; if(delta<=0) continue; i64 Q = run<=0?0:(run+delta-1)/delta; i64 reach=Q*(i64)w0;
      if(reach<(i64)W && (best<0||reach<best)){ best=reach; bw0=w0; bQ=Q; } }
    if(best<0) printf("  eps=%lld/%lld: last bad y in table = %lld, tail NOT certified (increase J)\n",a,b,lastbad);
    else printf("  eps=%lld/%lld: Y=%lld  (tail certified with w0=%llu, Q=%lld: no bad y with y-1>=%lld; table covers y-1<%llu)\n",a,b,lastbad?lastbad+1:0,(unsigned long long)bw0,bQ,best,(unsigned long long)W);
  }
  return 0; }
