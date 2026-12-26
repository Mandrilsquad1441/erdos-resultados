// Local search: K4-free graph on n vertices with no triangle-free induced k-set.
// usage: ls n k seconds seed [initfile(edge list)] 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
typedef uint64_t u32;
static int n,K; static u32 adj[64];
static uint64_t s[2];
static inline uint64_t rnd(void){uint64_t s1=s[0],s0=s[1];s[0]=s0;s1^=s1<<23;s[1]=s1^s0^(s1>>17)^(s0>>26);return s[1]+s0;}
static inline double urand(void){return (rnd()>>11)*(1.0/9007199254740992.0);}
static long cnt, cap;
// count triangle-free K-sets; cand = vertices > last allowed and not forbidden
static void dfs(u32 S,int size,u32 cand){
  if(size==K){cnt++;return;}
  if(cnt>cap) return;
  while(cand){ if(size+__builtin_popcountll(cand)<K) return;
    int v=__builtin_ctzll(cand); cand&=cand-1;
    // adding v: new forbidden = union over a in S&adj[v] of adj[v]&adj[a]
    u32 f=0, t=S&adj[v]; while(t){int a=__builtin_ctzll(t); t&=t-1; f|=adj[a];} f&=adj[v];
    // also must ensure v itself not forming triangle: guaranteed since cand excludes forbidden
    dfs(S|(1ULL<<v),size+1,cand&~f);
    if(cnt>cap) return;
  }
}
static long count(long c){cnt=0;cap=c; dfs(0,0,(n==64)?~0ULL:((1ULL<<n)-1)); return cnt;}
// NOTE: forbidden set must persist: cand passed down already has earlier forbidden removed. OK.
static int makesK4(int u,int v){ u32 c=adj[u]&adj[v]; u32 t=c; while(t){int a=__builtin_ctzll(t); t&=t-1; if(adj[a]&c) return 1;} return 0;}
static void pr(long sc){ printf("score=%ld edges:",sc); for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(adj[i]>>j&1)printf(" %d-%d",i,j); printf("\n"); fflush(stdout);}
int main(int argc,char**argv){ n=atoi(argv[1]);K=atoi(argv[2]);double secs=atof(argv[3]);uint64_t seed=strtoull(argv[4],0,10);
  s[0]=seed*0x9E3779B97F4A7C15ULL+1; s[1]=seed^0xD1B54A32D192ED03ULL; for(int i=0;i<20;i++)rnd();
  memset(adj,0,sizeof adj);
  if(argc>5&&argv[5][0]!=0&&argv[5][0]!=45){FILE*f=fopen(argv[5],"r");int a,b;while(fscanf(f,"%d %d",&a,&b)==2){adj[a]|=1ULL<<b;adj[b]|=1ULL<<a;}fclose(f);}
  else { // random K4-free start
    for(int t=0;t<n*n*2;t++){int u=rnd()%n,v=rnd()%n; if(u==v||(adj[u]>>v&1))continue; if(__builtin_popcountll(adj[u])>=7||__builtin_popcountll(adj[v])>=7)continue; if(!makesK4(u,v)){adj[u]|=1ULL<<v;adj[v]|=1ULL<<u;}}
  }
  long cur=count(1L<<40); long best=cur; fprintf(stderr,"start score %ld\n",cur); pr(cur);
  clock_t t0=clock(); double T=argc>6?atof(argv[6]):1.5; long it=0;
  while(cur>0 && (double)(clock()-t0)/CLOCKS_PER_SEC<secs){ it++;
    int u=rnd()%n,v=rnd()%n; if(u==v)continue;
    int had=adj[u]>>v&1;
    int u2=-1,v2=-1;
    if(!had){ if(makesK4(u,v)) { // try swap: remove an edge inside common nbhd to allow? skip
        continue; } adj[u]|=1ULL<<v;adj[v]|=1ULL<<u; }
    else { adj[u]&=~(1ULL<<v);adj[v]&=~(1ULL<<u); }
    // allow uphill limited: cap at cur + 12*T
    long c=count(cur+(long)(20*T)+1);
    double d=(double)(c-cur);
    if(c<=cur || urand()<exp(-d/T)){ cur=c; if(cur<best){best=cur; fprintf(stderr,"it=%ld t=%.0f best=%ld\n",it,(double)(clock()-t0)/CLOCKS_PER_SEC,best); if(best<20||it%7==0) pr(best);} }
    else { if(!had){adj[u]&=~(1ULL<<v);adj[v]&=~(1ULL<<u);} else {adj[u]|=1ULL<<v;adj[v]|=1ULL<<u;} }
    (void)u2;(void)v2;
  }
  fprintf(stderr,"end cur=%ld best=%ld it=%ld\n",cur,best,it); if(cur==0){printf("FOUND\n");pr(0);} return 0; }
