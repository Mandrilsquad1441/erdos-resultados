/* Iterated local search for a large vertex set S with alpha(G[S]) <= t (G given, n<=256).
   Exact oracle: branch and bound for an independent set of a given size.
   usage: ls edges.txt t iters seed [initKeepFile]  -> prints best |S| found and the deleted set. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#define W 4
typedef struct { uint64_t w[W]; } bs;
static int n,T; static bs adj[256], nadj[256];
static inline int isempty(const bs*a){for(int i=0;i<W;i++) if(a->w[i]) return 0; return 1;}
static inline int pc(const bs*a){int c=0;for(int i=0;i<W;i++)c+=__builtin_popcountll(a->w[i]);return c;}
static inline int has(const bs*a,int v){return (a->w[v>>6]>>(v&63))&1;}
static inline void setb(bs*a,int v){a->w[v>>6]|=1ull<<(v&63);}
static inline void clrb(bs*a,int v){a->w[v>>6]&=~(1ull<<(v&63));}
static int target, found[256], cur[256];
static int findis(int depth, bs P){
  int order[256], col[256], k=0, c=0; bs U=P;
  while(!isempty(&U)){ c++; bs Q=U;
    while(!isempty(&Q)){ int i=0; while(!Q.w[i]) i++; int v=i*64+__builtin_ctzll(Q.w[i]);
      clrb(&U,v); clrb(&Q,v);
      for(int j=0;j<W;j++) Q.w[j]&=adj[v].w[j];
      order[k]=v; col[k]=c; k++; } }
  for(int t=k-1;t>=0;t--){
    if(depth+col[t]<target) return 0;
    int v=order[t]; cur[depth]=v;
    if(depth+1>=target){ memcpy(found,cur,sizeof(int)*(depth+1)); return 1; }
    bs NP; for(int j=0;j<W;j++) NP.w[j]=P.w[j]&nadj[v].w[j];
    if(findis(depth+1,NP)) return 1;
    clrb(&P,v);
  }
  return 0;
}
static uint64_t rs=88172645463325252ull; static uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static double freq[256];
/* make alpha(S)<=T by removing vertices; returns new S */
static bs repair(bs S){
  target=T+1;
  while(findis(0,S)){
    /* choose vertex of found set with max freq (+ random tiebreak) */
    for(int i=0;i<T+1;i++) freq[found[i]]+=1.0;
    int bv=-1; double bf=-1;
    for(int i=0;i<T+1;i++){ int v=found[i]; double f=freq[v]+ (rnd()%1000)*1e-6; if(f>bf){bf=f;bv=v;} }
    clrb(&S,bv);
  }
  return S;
}
/* can v be added to S keeping alpha<=T ? i.e. no independent T-set in S \ N[v] */
static int canadd(bs S,int v){
  bs P; for(int j=0;j<W;j++) P.w[j]=S.w[j]&nadj[v].w[j];
  if(pc(&P)<T) return 1;
  target=T; return !findis(0,P);
}
static bs augment(bs S){
  int perm[256]; int k=0; for(int v=0;v<n;v++) if(!has(&S,v)) perm[k++]=v;
  for(int i=k-1;i>0;i--){int j=rnd()%(i+1); int x=perm[i];perm[i]=perm[j];perm[j]=x;}
  for(int i=0;i<k;i++) if(canadd(S,perm[i])) setb(&S,perm[i]);
  return S;
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int m; if(fscanf(f,"%d %d",&n,&m)!=2) return 1;
  T=atoi(argv[2]); double tlim=atof(argv[3]); long iters=1L<<60; time_t t0=time(0); rs ^= (uint64_t)atol(argv[4])*0x9E3779B97F4A7C15ull; rnd();rnd();
  for(int e=0;e<m;e++){int a,b; if(fscanf(f,"%d %d",&a,&b)!=2) return 1; setb(&adj[a],b); setb(&adj[b],a);}
  for(int v=0;v<n;v++){ for(int j=0;j<W;j++) nadj[v].w[j]=~adj[v].w[j]; clrb(&nadj[v],v); }
  bs S; memset(&S,0,sizeof S);
  if(argc>5){ FILE*g=fopen(argv[5],"r"); int v; while(fscanf(g,"%d",&v)==1) setb(&S,v); fclose(g);} else for(int v=0;v<n;v++) setb(&S,v);
  S=repair(S); S=augment(S);
  bs best=S; int bsz=pc(&S);
  printf("init %d KEEP:",bsz); for(int v=0;v<n;v++) if(has(&best,v)) printf(" %d",v); printf("\n"); fflush(stdout);
  for(long it=0; it<iters && difftime(time(0),t0)<tlim; it++){
    bs X=S;
    /* perturb: remove k random vertices of X, then add 1..k random outside vertices, repair, augment */
    int kk=1+rnd()%3;
    for(int r=0;r<kk;r++){ int v; do v=rnd()%n; while(!has(&X,v)); clrb(&X,v); }
    int ka=1+rnd()%(kk+1);
    for(int r=0;r<ka;r++){ int v; int tries=0; do {v=rnd()%n; tries++;} while(has(&X,v) && tries<1000); setb(&X,v); }
    X=repair(X); X=augment(X);
    int sz=pc(&X);
    if(sz>=pc(&S) || rnd()%100<2){ S=X; }
    if(sz>bsz){ bsz=sz; best=X; printf("it %ld best %d t=%.0f KEEP:",it,bsz,difftime(time(0),t0)); for(int v=0;v<n;v++) if(has(&best,v)) printf(" %d",v); printf("\n"); fflush(stdout); }
    if(it%2000==0) for(int v=0;v<n;v++) freq[v]*=0.5;
  }
  printf("FINAL n=%d t=%d kept=%d\nKEEP:",n,T,bsz); for(int v=0;v<n;v++) if(has(&best,v)) printf(" %d",v); printf("\n");
  return 0; }
