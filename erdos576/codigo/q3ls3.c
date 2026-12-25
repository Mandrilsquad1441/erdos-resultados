// q3ls3.c : simulated annealing over Q3-free graphs.
// Move: add a random non-edge e, then delete a hitting set H of all Q3 copies through e
// (so the graph stays Q3-free). Gain = 1 - |H|; accepted if >= 0, else with prob exp(gain/T).
// The allowed |H| is drawn before the copies are enumerated, so most moves abort early.
// Usage: q3ls3 n seedfile|- outprefix seconds rngseed T0 T1 cycle
// Build: cc -O3 -march=native -o q3ls3 q3ls3.c -lm ; add -DBIG for n <= 128.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#ifndef BIG
typedef uint64_t bs;
#define MAXN 64
static inline int POP(bs x){return __builtin_popcountll(x);}
static inline int CTZ(bs x){return __builtin_ctzll(x);}
#else
typedef unsigned __int128 bs;
#define MAXN 128
static inline int POP(bs x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
static inline int CTZ(bs x){uint64_t lo=(uint64_t)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((uint64_t)(x>>64));}
#endif
#define BIT(i) (((bs)1)<<(i))

static int n, m;
static bs adj[MAXN];
static uint64_t rs[2];
static inline uint64_t rnd(void){ uint64_t s1=rs[0]; const uint64_t s0=rs[1]; rs[0]=s0; s1^=s1<<23; rs[1]=s1^s0^(s1>>17)^(s0>>26); return rs[1]+s0; }
static inline double urand(void){ return (rnd()>>11)*(1.0/9007199254740992.0); }
static inline void addE(int u,int v){ adj[u]|=BIT(v); adj[v]|=BIT(u); m++; }
static inline void delE(int u,int v){ adj[u]&=~BIT(v); adj[v]&=~BIT(u); m--; }
static inline int isE(int u,int v){ return (int)((adj[u]>>v)&1); }

#define CAP 300
static int cop[CAP][12][2];
static int ncop;
static long long mv;
static long long last_add[MAXN][MAXN], last_del[MAXN][MAXN];
static int tabu;
// intersection mode
static int icand[12][2], nic;
static int mode; // 1: intersection only (abort when empty); 2: collect copies

static inline int prot(int x,int y){ if(x>y){int t=x;x=y;y=t;} return mv - last_add[x][y] < tabu; }

// returns 0 = continue, 1 = abort
static inline int report(int u,int v,int x2,int x3,int x4,int y1,int y3,int y4){
  int e[12][2]={{u,v},{u,y3},{u,y4},{x2,y1},{x2,y3},{x2,y4},{x3,y1},{x3,v},{x3,y4},{x4,y1},{x4,v},{x4,y3}};
  if(mode==1){
    if(ncop==0){
      nic=0;
      for(int k=1;k<12;k++){ int x=e[k][0],y=e[k][1]; if(x>y){int t=x;x=y;y=t;} if(!prot(x,y)){icand[nic][0]=x;icand[nic][1]=y;nic++;} }
    } else {
      int w=0;
      for(int c=0;c<nic;c++){
        int keep=0;
        for(int k=1;k<12;k++){ int x=e[k][0],y=e[k][1]; if(x>y){int t=x;x=y;y=t;} if(x==icand[c][0]&&y==icand[c][1]){keep=1;break;} }
        if(keep){icand[w][0]=icand[c][0];icand[w][1]=icand[c][1];w++;}
      }
      nic=w;
    }
    ncop++;
    return nic==0;
  } else {
    if(ncop>=CAP) return 1;
    memcpy(cop[ncop],e,sizeof e); ncop++;
    return 0;
  }
}

// enumerate copies through uv (present). return 1 if aborted
static int enum_copies(int u,int v){
  ncop=0;
  bs Nv = adj[v] & ~BIT(u);
  for(bs t3=Nv; t3; t3&=t3-1){
    int x3=CTZ(t3);
    for(bs t4=t3&(t3-1); t4; t4&=t4-1){
      int x4=CTZ(t4);
      bs A = adj[u] & adj[x4] & ~(BIT(v)|BIT(x3)); if(!A) continue;
      bs B = adj[u] & adj[x3] & ~(BIT(v)|BIT(x4)); if(!B) continue;
      bs C = adj[x3] & adj[x4] & ~(BIT(u)|BIT(v)); if(!C) continue;
      for(bs a=A; a; a&=a-1){ int y3=CTZ(a);
        for(bs b=B&~BIT(y3); b; b&=b-1){ int y4=CTZ(b);
          bs D = adj[y3] & adj[y4] & ~(BIT(u)|BIT(v)|BIT(x3)|BIT(x4));
          for(bs d=D; d; d&=d-1){ int x2=CTZ(d);
            bs E = C & adj[x2] & ~(BIT(y3)|BIT(y4));
            for(bs ee=E; ee; ee&=ee-1){ int y1=CTZ(ee);
              if(report(u,v,x2,x3,x4,y1,y3,y4)) return 1;
            }}}}}}
  return 0;
}

static int has_q3_edge(int u,int v){
  bs Nv = adj[v] & ~BIT(u);
  for(bs t3=Nv; t3; t3&=t3-1){ int x3=CTZ(t3);
    for(bs t4=t3&(t3-1); t4; t4&=t4-1){ int x4=CTZ(t4);
      bs A = adj[u] & adj[x4] & ~(BIT(v)|BIT(x3)); if(!A) continue;
      bs B = adj[u] & adj[x3] & ~(BIT(v)|BIT(x4)); if(!B) continue;
      bs C = adj[x3] & adj[x4] & ~(BIT(u)|BIT(v)); if(!C) continue;
      for(bs a=A; a; a&=a-1){ int y3=CTZ(a);
        for(bs b=B&~BIT(y3); b; b&=b-1){ int y4=CTZ(b);
          bs D = adj[y3] & adj[y4] & ~(BIT(u)|BIT(v)|BIT(x3)|BIT(x4));
          for(bs d=D; d; d&=d-1){ int x2=CTZ(d);
            if(C & adj[x2] & ~(BIT(y3)|BIT(y4))) return 1; }}}}}
  return 0;
}
static int full_check(void){
  for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(isE(i,j)) if(has_q3_edge(i,j)) return 0;
  return 1;
}

static bs bestadj[MAXN]; static int bestm;
static const char* prefix;
static void save(void){
  char fn[512]; sprintf(fn,"%s_n%d_m%d.txt",prefix,n,bestm);
  FILE*f=fopen(fn,"w"); fprintf(f,"%d %d\n",n,bestm);
  for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if((bestadj[i]>>j)&1) fprintf(f,"%d %d\n",i,j);
  fclose(f);
}
static int cnt[MAXN*MAXN];
static int covered[CAP];

int main(int argc,char**argv){
  if(argc<9){fprintf(stderr,"usage: q3ls3 n seed|- prefix secs rng T0 T1 cycle\n");return 1;}
  n=atoi(argv[1]); const char* seedf=argv[2]; prefix=argv[3]; double secs=atof(argv[4]);
  uint64_t seed=strtoull(argv[5],0,10); double T0=atof(argv[6]), T1=atof(argv[7]); long long cycle=atoll(argv[8]);
  int maxh = getenv("MAXH")? atoi(getenv("MAXH")) : 3;
  tabu = getenv("TABU")? atoi(getenv("TABU")) : 0;
  int restart = getenv("RESTART")? atoi(getenv("RESTART")) : 0;
  rs[0]=seed*0x9E3779B97F4A7C15ULL+12345; rs[1]=(seed+7)^0xD1B54A32D192ED03ULL; for(int i=0;i<50;i++) rnd();
  memset(adj,0,sizeof adj); m=0;
  if(strcmp(seedf,"-")){
    FILE*f=fopen(seedf,"r"); if(!f){perror("seed");return 2;} int nn,mm; if(fscanf(f,"%d %d",&nn,&mm)!=2) return 2;
    for(int k=0;k<mm;k++){int a,b; if(fscanf(f,"%d %d",&a,&b)!=2) return 3; if(a<n&&b<n&&a!=b&&!isE(a,b)) addE(a,b);} fclose(f);
    if(!full_check()){fprintf(stderr,"seed has Q3!\n"); return 4;}
  }
  { static int order[MAXN*MAXN][2]; int no=0;
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(!isE(i,j)){order[no][0]=i;order[no][1]=j;no++;}
    for(int k=no-1;k>0;k--){int r=rnd()%(k+1); int t0=order[k][0],t1=order[k][1]; order[k][0]=order[r][0];order[k][1]=order[r][1];order[r][0]=t0;order[r][1]=t1;}
    for(int k=0;k<no;k++){int a=order[k][0],b=order[k][1]; addE(a,b); if(has_q3_edge(a,b)) delE(a,b);} }
  memcpy(bestadj,adj,sizeof adj); bestm=m; save();
  fprintf(stderr,"n=%d start m=%d\n",n,m);
  for(int i=0;i<MAXN;i++)for(int j=0;j<MAXN;j++){last_add[i][j]=-(1LL<<40);last_del[i][j]=-(1LL<<40);}
  clock_t c0=clock(); long long it=0; mv=0;
  long long st[6]={0};
  while(1){
    it++;
    if((it&0xffff)==0){ double el=(double)(clock()-c0)/CLOCKS_PER_SEC; if(el>secs) break; }
    if(it%cycle==0){
      fprintf(stderr,"cycle it=%lld t=%.0f m=%d best=%d mv=%lld h0=%lld h1=%lld h2=%lld h3=%lld\n",it,(double)(clock()-c0)/CLOCKS_PER_SEC,m,bestm,mv,st[0],st[1],st[2],st[3]);
      if(restart){ memcpy(adj,bestadj,sizeof adj); m=bestm; }
    }
    double T = T0*pow(T1/T0,(double)(it%cycle)/cycle);
    int a,b;
    do{ a=rnd()%n; b=rnd()%n; } while(a==b || isE(a,b));
    if(a>b){int t=a;a=b;b=t;}
    if(mv - last_del[a][b] < tabu) continue;
    // allowed hitting-set size
    int allow=1; double p1=exp(-1.0/T);
    while(allow<maxh && urand()<p1) allow++;
    addE(a,b);
    if(allow==1){
      mode=1;
      int ab=enum_copies(a,b);
      if(ab){ delE(a,b); continue; }
      if(ncop==0){ mv++; last_add[a][b]=mv; st[0]++; }
      else { // plateau: remove a random common edge
        int c=rnd()%nic; delE(icand[c][0],icand[c][1]); mv++; last_del[icand[c][0]][icand[c][1]]=mv; last_add[a][b]=mv; st[1]++; }
    } else {
      mode=2;
      int ab=enum_copies(a,b);
      if(ab){ delE(a,b); continue; }
      if(ncop==0){ mv++; last_add[a][b]=mv; st[0]++; }
      else {
        int H[8][2]; int nh=0, ok=1, left=ncop;
        for(int k=0;k<ncop;k++) covered[k]=0;
        while(left>0){
          int bc=0,b0=-1,b1=-1,ties=0;
          for(int k=0;k<ncop;k++) if(!covered[k]) for(int e=1;e<12;e++){
            int x=cop[k][e][0],y=cop[k][e][1]; if(x>y){int t=x;x=y;y=t;}
            if(prot(x,y)) continue;
            int c=++cnt[x*MAXN+y];
            if(c>bc){bc=c;b0=x;b1=y;ties=1;} else if(c==bc){ties++; if(rnd()%ties==0){b0=x;b1=y;}}
          }
          for(int k=0;k<ncop;k++) if(!covered[k]) for(int e=1;e<12;e++){
            int x=cop[k][e][0],y=cop[k][e][1]; if(x>y){int t=x;x=y;y=t;} cnt[x*MAXN+y]=0; }
          if(bc==0){ok=0;break;}
          H[nh][0]=b0;H[nh][1]=b1;nh++;
          if(nh>allow){ok=0;break;}
          for(int k=0;k<ncop;k++) if(!covered[k]) for(int e=1;e<12;e++){
            int x=cop[k][e][0],y=cop[k][e][1]; if(x>y){int t=x;x=y;y=t;}
            if(x==b0&&y==b1){covered[k]=1;left--;break;} }
        }
        if(!ok){ delE(a,b); continue; }
        mv++;
        for(int h=0;h<nh;h++){ delE(H[h][0],H[h][1]); last_del[H[h][0]][H[h][1]]=mv; }
        last_add[a][b]=mv; st[nh]++;
      }
    }
    if(m>bestm){ bestm=m; memcpy(bestadj,adj,sizeof adj); save();
      fprintf(stderr,"it=%lld t=%.1fs m=%d\n",it,(double)(clock()-c0)/CLOCKS_PER_SEC,m); }
  }
  memcpy(adj,bestadj,sizeof adj); m=bestm;
  int ok=full_check();
  fprintf(stderr,"done it=%lld best=%d verify=%d\n",it,bestm,ok);
  printf("%d %d %d\n",n,bestm,ok);
  return 0;
}
