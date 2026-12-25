// Own check for Erdos #153: Sidon sets {0<...<D} of n marks with S(A) < U (mode 0) or <= U (mode 1, list).
// Two-ended search; bound: definitive gaps at both ends + L(K+u, len) for the middle (balanced split).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n,D,U,mode,t; static long long nodes,found;
static int lo[20],hi[20],na,nb;           // lo[0]=0 ascending; hi[0]=D, hi[1].. descending (hi[nb-1] is innermost)
static unsigned char dif[400],sum[700];
static const int OGR[]={0,0,1,3,6,11,17,25,34,44,55,72,85,106,127,151};
static long long Lb(long long m,long long s){ long long q=s/m,r=s%m; return (m-r)*q*q+r*(q+1)*(q+1); }
static int bound(void){                     // returns lower bound on final S
  int la=lo[na-1], h1=hi[nb-1], top=h1+D, prev=-1, cnt=0, K=-1; long long c=0;
  for(int s=0;s<=2*D;s++) if(sum[s]){ cnt++;
      if(s<=la){ if(prev>=0) c+=(long long)(s-prev)*(s-prev); }
      else if(s<=top){ K++; }                // counts segments inside [la,top]: first such s is > la, la itself is a sum
      else { c+=(long long)(s-prev)*(s-prev); }
      if(s==top) K=K; prev=s; }
  // segments in [la,top]: number of fixed sums in (la,top] (each closes one segment)
  int u=t-cnt, segs=K+1, len=top-la;
  if(segs+u>len) return 1<<30;
  return (int)(c+Lb(segs+u,len));
}
static void report(void){ int A[20],k=0; for(int i=0;i<na;i++)A[k++]=lo[i]; for(int i=nb-1;i>=0;i--)A[k++]=hi[i];
  int S=0,p=-1; for(int s=0;s<=2*D;s++) if(sum[s]){ if(p>=0)S+=(s-p)*(s-p); p=s; }
  if(mode==0? S>=U : S>U) return;
  printf("set S=%d D=%d A=",S,D); for(int i=0;i<k;i++) printf("%d ",A[i]); printf("\n"); fflush(stdout); found++; if(mode==0) U=S; }
static int add(int x){ // try adding mark x; returns 1 if Sidon kept
  int m[40],k=0; for(int i=0;i<na;i++)m[k++]=lo[i]; for(int i=0;i<nb;i++)m[k++]=hi[i];
  int d[40]; for(int i=0;i<k;i++){ d[i]=abs(x-m[i]); if(dif[d[i]]) return 0; for(int j=0;j<i;j++) if(d[j]==d[i]) return 0; }
  for(int i=0;i<k;i++){ dif[d[i]]=1; sum[x+m[i]]=1; } sum[2*x]=1; return 1; }
static void del(int x){ int m[40],k=0; for(int i=0;i<na;i++)m[k++]=lo[i]; for(int i=0;i<nb;i++)m[k++]=hi[i];
  for(int i=0;i<k;i++){ dif[abs(x-m[i])]=0; sum[x+m[i]]=0; } sum[2*x]=0; }
static void go(void){ nodes++;
  int r=n-na-nb, b=bound(); if(mode==0? b>=U : b>U) return;
  if(r==0){ report(); return; }
  int la=lo[na-1], h1=hi[nb-1];
  if(na<=nb){ // place next low mark x in (la, h1), leaving r-1 marks between x and h1
    for(int x=la+1; x<h1; x++){ if(h1-x<OGR[r+1]) break; if(x-la>0 && na==1 && nb>=2 && x>D-hi[1]) break; // reflection: a2-a1 <= an-a_{n-1}
      if(!add(x)) continue; lo[na++]=x; go(); na--; del(x); }
  } else {
    for(int x=h1-1; x>la; x--){ if(x-la<OGR[r+1]) break; if(na>=2 && nb==1 && D-x<lo[1]) continue;
      if(!add(x)) continue; hi[nb++]=x; go(); nb--; del(x); }
  }
}
int main(int c,char**v){ n=atoi(v[1]); int D0=atoi(v[2]),D1=atoi(v[3]); U=atoi(v[4]); mode=c>5?atoi(v[5]):0; t=n*(n+1)/2;
  for(D=D0;D<=D1;D++){ memset(dif,0,sizeof dif); memset(sum,0,sizeof sum); na=nb=1; lo[0]=0; hi[0]=D; dif[D]=1; sum[0]=sum[D]=sum[2*D]=1;
    long long n0=nodes;
    if(c>7){ int l2=atoi(v[6]),h2=atoi(v[7]); if(add(l2)){ lo[na++]=l2; if(D-h2>=l2 && add(h2)){ hi[nb++]=h2; go(); nb--; del(h2);} na--; del(l2);} }
    else go(); printf("D=%d nodes=%lld U=%d\n",D,nodes-n0,U); fflush(stdout); }
  printf("END n=%d nodes=%lld found=%lld U=%d\n",n,nodes,found,U); }
