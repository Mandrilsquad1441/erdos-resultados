// blowc: for a base graph H (graph6) and n, maximize over positive integer weights w (sum n)
// D(w) = min over cuts S of sum_{uv in E(H), same side} w_u w_v.
// mode e: exhaustive over all compositions; mode a: simulated annealing (iters restarts)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXH 16
static int h, n, ne, eu[128], ev[128]; static unsigned adj[MAXH];
static int NC; // number of cuts 2^(h-1)
static long *part[MAXH+1]; // partial cut sums per depth
static int w[MAXH], bestw[MAXH]; static long best=-1, cnt=0;
static long evalw(const int *ww){ long mn=-1; for(int S=0;S<NC;S++){ long s=0; for(int k=0;k<ne;k++) if((((S>>eu[k])^(S>>ev[k]))&1)==0) s+=(long)ww[eu[k]]*ww[ev[k]]; if(mn<0||s<mn)mn=s;} return mn; }
static void rec(int k,int rem){
  if(k==h-1){ w[k]=rem; long mn=-1; long *p=part[k];
    for(int S=0;S<NC;S++){ long s=p[S]; unsigned a=adj[k]; int sk=(S>>k)&1; long add=0; for(int j=0;j<k;j++) if((a>>j)&1 && ((S>>j)&1)==sk) add+=w[j]; s+=add*rem; if(mn<0||s<mn)mn=s; }
    if(mn>best){best=mn;cnt=1;memcpy(bestw,w,sizeof w);} else if(mn==best)cnt++;
    return; }
  for(int x=1;x<=rem-(h-1-k);x++){ w[k]=x; long *p=part[k],*q=part[k+1]; unsigned a=adj[k];
    for(int S=0;S<NC;S++){ int sk=(S>>k)&1; long add=0; for(int j=0;j<k;j++) if((a>>j)&1 && ((S>>j)&1)==sk) add+=w[j]; q[S]=p[S]+add*x; }
    rec(k+1,rem-x); }
}
static unsigned long long rs=88172645463325252ULL; static unsigned rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return (unsigned)(rs>>11); }
int main(int argc,char**argv){ if(argc<4){fprintf(stderr,"usage: blowc g6 n e|a [restarts]\n");return 1;}
  const char*s=argv[1]; n=atoi(argv[2]); h=s[0]-63; int k=0; ne=0;
  for(int j=1;j<h;j++)for(int i=0;i<j;i++){ int c=s[1+k/6]-63; if((c>>(5-k%6))&1){adj[i]|=1u<<j;adj[j]|=1u<<i;eu[ne]=i;ev[ne]=j;ne++;} k++; }
  NC=1<<(h-1);
  if(argv[3][0]=='e'){ for(int i=0;i<=h;i++)part[i]=calloc(NC,sizeof(long)); rec(0,n);
    printf("%s n=%d h=%d exhaustive best=%ld count=%ld w=",s,n,h,best,cnt); for(int i=0;i<h;i++)printf("%d ",bestw[i]); printf("\n"); }
  else { int R=argc>4?atoi(argv[4]):20; if(argc>5) rs^=strtoull(argv[5],0,10)*0x9E3779B97F4A7C15ULL;
    for(int r=0;r<R;r++){ for(int i=0;i<h;i++)w[i]=1; for(int i=0;i<n-h;i++)w[rnd()%h]++; long v=evalw(w); double T=3.0;
      for(int it=0;it<20000;it++,T*=0.9997){ int i=rnd()%h,j=rnd()%h; if(i==j||w[i]<=1)continue; int amt=1+(rnd()%3==0?rnd()%3:0); if(w[i]-amt<1)amt=1; w[i]-=amt;w[j]+=amt; long v2=evalw(w);
        if(v2>=v || (double)(rnd()%1000000)/1e6 < __builtin_exp((v2-v)/T)){ v=v2; if(v>best){best=v;memcpy(bestw,w,sizeof w);} } else {w[i]+=amt;w[j]-=amt;} } }
    printf("%s n=%d h=%d anneal best=%ld w=",s,n,h,best); for(int i=0;i<h;i++)printf("%d ",bestw[i]); printf("\n"); }
  return 0; }
