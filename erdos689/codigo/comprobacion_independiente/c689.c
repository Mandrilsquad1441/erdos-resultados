/* Independent check of Erdos #689 instances P(n,m): one class a_p mod p for every prime p<=m,
   every x in [1,n] lying in >=2 of the classes.  DFS over primes in increasing order, all classes tried;
   a child is discarded only if D > sum over unfixed primes of g_p (g_p = max over classes b of
   #{x in [1,n]: x = b mod p, need(x)>0}).  Mult r (default 2).  Written without reading bbA.c/bbB.c.
   usage: c689 n m [r]      prints verdict, total nodes, survivors per level (root = level 0)
          c689 brute n m r  exhaustive enumeration of all class tuples (small cases only)          */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,M,R,np,pr[400],cap[400];
static unsigned char need[400][1400];
static int npos[400];
static long long lev[400],tot; static int found,sol[400];
static int isprime(int x){if(x<2)return 0;for(int d=2;d*d<=x;d++)if(x%d==0)return 0;return 1;}
static int cnt[1400];
static int gp(int j,int k){ /* exact g for prime index j given need[k] */
  int p=pr[j],best=0; memset(cnt,0,sizeof(int)*p);
  for(int x=1;x<=N;x++) if(need[k][x]){int c=++cnt[x%p]; if(c>best)best=c;}
  return best;}
static long long suffcap[401];
static int survives(int k,int D){ /* k = number of fixed primes; need[k] current */
  if(D==0) return 1;
  long long b=suffcap[k]; /* sum of cap over unfixed j>=k, capped below by exact values progressively */
  if(b<D) return 0;
  for(int j=k;j<np;j++){ int g=gp(j,k); b-= (cap[j]-g); if(b<D) return 0; }
  return 1;}
static void dfs(int k,int D){
  lev[k]++; tot++;
  if(D==0){ if(!found){found=1; for(int j=0;j<k;j++)sol[j]=sol[j];} found=1; return; }
  if(k==np) return;
  int p=pr[k];
  for(int a=0;a<p && !found;a++){
    memcpy(need[k+1],need[k],N+1); int d=D;
    for(int x=(a==0?p:a);x<=N;x+=p) if(need[k+1][x]){need[k+1][x]--; d--;}
    sol[k]=a;
    if(survives(k+1,d)) dfs(k+1,d);
  }
}
int main(int argc,char**argv){
  int brute = argc>1 && !strcmp(argv[1],"brute"); int o=brute?2:1;
  N=atoi(argv[o]); M=atoi(argv[o+1]); R=argc>o+2?atoi(argv[o+2]):2;
  np=0; for(int x=2;x<=M;x++) if(isprime(x)) pr[np++]=x;
  for(int j=0;j<np;j++) cap[j]=(N+pr[j]-1)/pr[j];
  suffcap[np]=0; for(int j=np-1;j>=0;j--) suffcap[j]=suffcap[j+1]+cap[j];
  if(brute){ /* enumerate all tuples */
    long long total=1; for(int j=0;j<np;j++) total*=pr[j];
    int a[400]={0}; long long nsol=0;
    for(long long t=0;t<total;t++){
      long long u=t; for(int j=0;j<np;j++){a[j]=u%pr[j]; u/=pr[j];}
      int ok=1; for(int x=1;x<=N&&ok;x++){int h=0; for(int j=0;j<np;j++) if(x%pr[j]==a[j]) h++; if(h<R) ok=0;}
      if(ok) nsol++; }
    printf("brute n=%d m=%d r=%d solutions=%lld\n",N,M,R,nsol); return 0; }
  for(int x=1;x<=N;x++) need[0][x]=R;
  int D=R*N;
  if(!survives(0,D)){ printf("%d %d %s 0 (root)\n",M,N,"INFEASIBLE"); return 0; }
  dfs(0,D);
  printf("%d %d %s %lld",M,N,found?"FEASIBLE":"INFEASIBLE",tot);
  for(int k=0;k<=np && lev[k];k++) printf(" %lld",lev[k]);
  if(found){printf("  sol:"); for(int j=0;j<np;j++) printf(" %d",sol[j]);}
  printf("\n"); return 0; }
