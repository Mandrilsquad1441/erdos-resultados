// coordinator's own upper-bound check for #1157 (written without reading gen1157.c / second1157.c).
// good: every set of min(k,n) points spans <= s-1 edges. Level by level: every good system on n points with
// >= T(n) edges, minus a minimum-degree point v (degree <= floor(r m / n)), is a good system on n-1 points with
// >= T(n-1) edges. Isomorphic copies are merged by a canonical form (min over permutations inside refined cells);
// when that would be too costly the system is kept under a non-canonical labelling: duplicates cost time, never correctness.
// usage: u1157 r k s N M   -> prints, per level, the number of systems kept, and at the end how many have >= M edges
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define ME 80
typedef struct { int m; uint16_t e[ME]; } Sys;
static int R,K,S,N,M; static long T[32];
static int cmpu16(const void*a,const void*b){return (int)*(uint16_t*)a-(int)*(uint16_t*)b;}
static int cmpsys(const void*a,const void*b){const Sys*x=a,*y=b; if(x->m!=y->m) return x->m-y->m; return memcmp(x->e,y->e,x->m*2);}
static uint16_t mapmask(uint16_t e,const int*p){uint16_t o=0; while(e){int i=__builtin_ctz(e); e&=e-1; o|=1u<<p[i];} return o;}
static int nn; static Sys cur, bestS; static int cellOf[16], order[16], perm[16], used[16]; static int ncell, cellStart[17];
static void relabel(Sys*o,const int*p){o->m=cur.m; for(int i=0;i<cur.m;i++) o->e[i]=mapmask(cur.e[i],p); qsort(o->e,o->m,2,cmpu16);}
static void permrec(int pos){ // assign positions cell by cell; vertices of cell c get positions cellStart[c]..
  if(pos==nn){ Sys t; relabel(&t,perm); if(cmpsys(&t,&bestS)<0) bestS=t; return; }
  int c=0; while(cellStart[c+1]<=pos) c++;
  for(int v=0;v<nn;v++) if(!used[v] && cellOf[v]==c){ used[v]=1; perm[v]=pos; permrec(pos+1); used[v]=0; } }
static void canon(Sys*s,int n){
  nn=n; cur=*s; uint64_t inv[16],ni[16];
  for(int v=0;v<n;v++){ inv[v]=0; for(int i=0;i<s->m;i++) if(s->e[i]>>v&1) inv[v]++; }
  for(int it=0;it<n;it++){
    for(int v=0;v<n;v++){ uint64_t acc[ME]; int na=0;
      for(int i=0;i<s->m;i++) if(s->e[i]>>v&1){ uint64_t h=0; uint16_t e=s->e[i]&~(1u<<v); uint64_t parts[8]; int np=0;
        while(e){int u=__builtin_ctz(e); e&=e-1; parts[np++]=inv[u];}
        for(int a=1;a<np;a++){uint64_t x=parts[a];int b=a-1;while(b>=0&&parts[b]>x){parts[b+1]=parts[b];b--;}parts[b+1]=x;}
        for(int a=0;a<np;a++) h=h*1000003ULL+parts[a]+1; acc[na++]=h; }
      for(int a=1;a<na;a++){uint64_t x=acc[a];int b=a-1;while(b>=0&&acc[b]>x){acc[b+1]=acc[b];b--;}acc[b+1]=x;}
      uint64_t h=inv[v]*0x9E3779B97F4A7C15ULL+7; for(int a=0;a<na;a++) h=(h^acc[a])*0x100000001B3ULL+a; ni[v]=h; }
    memcpy(inv,ni,sizeof(inv)); }
  // cells ordered by invariant value
  uint64_t vals[16]; int nv=0; for(int v=0;v<n;v++){int f=0;for(int j=0;j<nv;j++) if(vals[j]==inv[v]) f=1; if(!f) vals[nv++]=inv[v];}
  for(int a=1;a<nv;a++){uint64_t x=vals[a];int b=a-1;while(b>=0&&vals[b]>x){vals[b+1]=vals[b];b--;}vals[b+1]=x;}
  ncell=nv; double cost=1; int start=0;
  for(int c=0;c<nv;c++){ int sz=0; for(int v=0;v<n;v++) if(inv[v]==vals[c]){cellOf[v]=c;sz++;} cellStart[c]=start; start+=sz; for(int f=2;f<=sz;f++) cost*=f; }
  cellStart[nv]=n;
  if(cost>20000){ // non-canonical but deterministic labelling: cell order, ties by old label
    int pos=0; for(int c=0;c<nv;c++) for(int v=0;v<n;v++) if(cellOf[v]==c) perm[v]=pos++;
    relabel(s,perm); return; }
  bestS.m=s->m; memset(bestS.e,0xff,sizeof(bestS.e)); memset(used,0,sizeof(used)); permrec(0); *s=bestS; }
// ---- goodness
static uint16_t ksets[20000]; static int nks;
static int good_with(const Sys*s,uint16_t e,int n){ // s plus e; e contains the new point; check sets of size min(K,n) containing e
  int kk=K<n?K:n;
  for(int i=0;i<nks;i++){ uint16_t Kset=ksets[i]; if((Kset&e)!=e) continue; int c=1; for(int j=0;j<s->m;j++) if((s->e[j]&Kset)==s->e[j]) c++; if(c>S-1) return 0; }
  (void)kk; return 1; }
static void build_ksets(int n){ int kk=K<n?K:n; nks=0; for(uint32_t x=0;x<(1u<<n);x++) if(__builtin_popcount(x)==kk) ksets[nks++]=x; }
static Sys *out; static long nout,capout; static uint16_t cand[2000]; static int ncand;
static void emit(Sys*s,int n){ // keep only if the new point n-1 has minimum degree
  int dv=0; for(int i=0;i<s->m;i++) if(s->e[i]>>(n-1)&1) dv++;
  for(int u=0;u<n-1;u++){int d=0; for(int i=0;i<s->m;i++) if(s->e[i]>>u&1) d++; if(d<dv) return;}
  Sys t=*s; qsort(t.e,t.m,2,cmpu16); canon(&t,n);
  if(nout==capout){capout=capout?2*capout:1024; out=realloc(out,capout*sizeof(Sys));} out[nout++]=t; }
static void dfs(Sys*s,int n,int idx,int d,int need,int dmax){
  if(d>=need) emit(s,n);
  if(d==dmax) return;
  for(int i=idx;i<ncand;i++){ if(d+(ncand-i)<need) return;
    if(good_with(s,cand[i],n)){ s->e[s->m++]=cand[i]; dfs(s,n,i+1,d+1,need,dmax); s->m--; } } }
int main(int argc,char**argv){ R=atoi(argv[1]);K=atoi(argv[2]);S=atoi(argv[3]);N=atoi(argv[4]);M=atoi(argv[5]);
  T[N]=M; for(int n=N;n>R;n--){ long t=T[n]-(R*T[n])/n; T[n-1]=t>0?t:0; } for(int n=R;n>=0;n--) if(n<R) T[n]=0;
  Sys *lev=malloc(sizeof(Sys)); lev[0].m=0; long nl=1;
  for(int n=R;n<=N;n++){ build_ksets(n); ncand=0;
    for(uint32_t x=0;x<(1u<<(n-1));x++) if(__builtin_popcount(x)==R-1) cand[ncand++]=(uint16_t)(x|(1u<<(n-1)));
    nout=0;
    for(long i=0;i<nl;i++){ Sys s=lev[i]; long need=T[n]-s.m; if(need<0) need=0;
      int dmax=(n>R)? (int)((R*(long)s.m)/(n-R)) : ncand; if(dmax>ncand) dmax=ncand; if(need>dmax) continue;
      dfs(&s,n,0,0,(int)need,dmax); }
    qsort(out,nout,sizeof(Sys),cmpsys); long u=0; for(long i=0;i<nout;i++) if(u==0||cmpsys(&out[i],&out[u-1])) out[u++]=out[i];
    int mx=0; for(long i=0;i<u;i++) if(out[i].m>mx) mx=out[i].m;
    printf("n=%d >=%ld: %ld systems kept (max edges %d)\n",n,T[n],u,mx); fflush(stdout);
    free(lev); lev=malloc((u?u:1)*sizeof(Sys)); memcpy(lev,out,u*sizeof(Sys)); nl=u; }
  long hit=0; for(long i=0;i<nl;i++) if(lev[i].m>=M) hit++;
  printf("RESULT r=%d k=%d s=%d N=%d: systems with >= %d edges: %ld\n",R,K,S,N,M,hit); return 0; }
