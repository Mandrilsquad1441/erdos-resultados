// Erdos #32, finite problem.  SOLVER program (Claude Fable 5.2), TEAM-32.  See ../proof.md, Lemmas 2-4.
// Half enumeration.  side=1: targets = odd n in [2,N], main shifts = even a.  side=0: targets = even n, main shifts = odd a.
// A main shift a covers the targets a+p, p an ODD prime.  Enumerates "leaves" (X,H): X a set of at most CAP main shifts,
// H a set of targets ("holes") with |X|+|H| <= K, such that every target of the side is in C(X) or in H.
// Completeness property proved in proof.md (Lemma 3): for every cover A of [2,N] with |A| <= K whose main part has at most
// CAP elements, some leaf (X,H) has X ⊆ A and H-2 ⊆ A.
// Usage: half N K side CAP threads splitdepth [outfile]      (leaves are written as text lines "L x1 x2 .. | h1 h2 ..")
// env XCHECK=0 disables the cross-check of Lemma 4 (used to test that it does not change the final answer)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>
#define MAXN 2000
#define NC 30
#define MAXD 40
typedef struct { int nc; uint8_t cls[12]; uint64_t msk[12]; } Shift;
static int N, K, SIDE, CAP, NS, ROUNDS=4, XCHECK=1;
static Shift sh[MAXN];            // coverage of shift a by odd primes only
static uint8_t isprime[MAXN+1];
static int oprimes[MAXN], nop;

typedef struct {
  uint8_t forb[MAXN];
  int X[MAXD], nx; int H[MAXD], nh;
  uint64_t V[NC];                 // targets of the other parity not covered (odd primes) by the shifts H-2
  unsigned long long nodes[MAXD+1], leaves[MAXD+1][MAXD+1], nleaves;
  int splitdepth;
  FILE *out;
} Ctx;
typedef struct { uint64_t U[NC], V[NC]; uint8_t forb[MAXN]; int X[MAXD], nx, H[MAXD], nh; } Job;
static Job *jobs; static int njobs, capjobs;

static inline int minU(const uint64_t *U){
  int best = 1<<30;
  for(int c=0;c<NC;c++) if(U[c]){ int n = 30*__builtin_ctzll(U[c])+c; if(n<best) best=n; }
  return best;
}
// Can the target set U possibly be covered by at most e allowed shifts of parity par plus at most h holes?
// Returns 0 only if this is impossible (weighted counting, valid for any non-negative class weights).
// If T is non-NULL it receives the total gain of every shift (0 for shifts that are not allowed).
static int feasible(const uint64_t *U, int par, const uint8_t *forb, int e, int h, uint16_t *T){
  int ucnt[NC], utot=0;
  for(int c=0;c<NC;c++){ ucnt[c]=__builtin_popcountll(U[c]); utot+=ucnt[c]; }
  if(utot<=h && !T) return 1;
  static __thread uint8_t G[MAXN][12];
  static __thread uint16_t TT[MAXN];
  if(!T) T=TT;
  int M[NC]; memset(M,0,sizeof M);
  for(int a=par;a<NS;a+=2){
    if(forb && forb[a]){ T[a]=0; continue; }
    const Shift *s=&sh[a]; int t=0;
    for(int j=0;j<s->nc;j++){ int g=__builtin_popcountll(U[s->cls[j]] & s->msk[j]); G[a][j]=g; t+=g; if(g>M[s->cls[j]]) M[s->cls[j]]=g; }
    T[a]=t;
  }
  if(utot<=h) return 1;
  if(e<=0) return 0;
  { int z=0; for(int c=0;c<NC;c++) if(ucnt[c] && M[c]==0) z+=ucnt[c]; if(z>h) return 0; }
  for(int mode=0; mode<2; mode++){
    long long w[NC];
    for(int c=0;c<NC;c++){ if(ucnt[c]==0) w[c]=0; else w[c] = mode==0 ? 1 : (M[c]? (1LL<<20)/M[c] : (1LL<<20)); }
    int rounds = mode==0 ? 1 : ROUNDS;
    for(int round=0; round<rounds; round++){
      long long tgt=0; for(int c=0;c<NC;c++) tgt+=w[c]*ucnt[c];
      // holes: at most h targets, so at most the h largest target weights
      { int left=h; int done[NC]; memset(done,0,sizeof done);
        while(left>0){ int bc=-1; for(int c=0;c<NC;c++) if(ucnt[c]&&!done[c]&&(bc<0||w[c]>w[bc])) bc=c; if(bc<0) break; int t=ucnt[bc]<left?ucnt[bc]:left; tgt-=w[bc]*t; left-=t; done[bc]=1; } }
      long long top[MAXD]; int nt=0; long long wmaxv=0; int wmaxa=-1;
      for(int a=par;a<NS;a+=2){
        if(T[a]==0) continue;
        const Shift *s=&sh[a]; long long W=0;
        for(int j=0;j<s->nc;j++) W+=w[s->cls[j]]*G[a][j];
        if(W>wmaxv){wmaxv=W;wmaxa=a;}
        if(nt<e){ int i=nt++; while(i>0&&top[i-1]<W){top[i]=top[i-1];i--;} top[i]=W; }
        else if(W>top[e-1]){ int i=e-1; while(i>0&&top[i-1]<W){top[i]=top[i-1];i--;} top[i]=W; }
      }
      long long sum=0; for(int i=0;i<nt;i++) sum+=top[i];
      if(sum<tgt) return 0;
      if(round+1<rounds && wmaxa>=0){ const Shift *s=&sh[wmaxa]; for(int j=0;j<s->nc;j++) if(G[wmaxa][j]) w[s->cls[j]] -= w[s->cls[j]]>>3; }
    }
  }
  return 1;
}

static void leaf(Ctx *X, const uint64_t *U){
  // remaining targets in U (if any) all become holes; caller guarantees the count fits
  int nh=X->nh; int H[MAXD]; memcpy(H,X->H,sizeof(int)*nh);
  for(int c=0;c<NC;c++){ uint64_t b=U[c]; while(b){ H[nh++]=30*__builtin_ctzll(b)+c; b&=b-1; } }
  X->leaves[X->nx][nh]++; X->nleaves++;
  if(X->out){ char buf[1024]; int o=0; o+=snprintf(buf+o,sizeof buf-o,"L"); for(int i=0;i<X->nx;i++) o+=snprintf(buf+o,sizeof buf-o," %d",X->X[i]); o+=snprintf(buf+o,sizeof buf-o," |"); for(int i=0;i<nh;i++) o+=snprintf(buf+o,sizeof buf-o," %d",H[i]); buf[o++]='\n'; fwrite(buf,1,o,X->out); }
}

static void dfs(Ctx *X, const uint64_t *U){
  int depth=X->nx+X->nh;
  X->nodes[depth]++;
  int e=CAP-X->nx, h=K-X->nx-X->nh;
  if(h<0) return;   // |X|+|H| <= K is necessary (Lemma 3)
  static __thread uint16_t Ts[MAXD+1][MAXN];
  uint16_t *T=Ts[depth];
  int utot=0; for(int c=0;c<NC;c++) utot+=__builtin_popcountll(U[c]);
  if(utot==0){ leaf(X,U); return; }
  if(e==0){ if(utot<=h){
      // all remaining targets are holes; cross-check them too
      if(XCHECK){ uint64_t V[NC]; memcpy(V,X->V,sizeof V); int cnt=X->nh;
        for(int c=0;c<NC;c++){ uint64_t b=U[c]; while(b){ int n=30*__builtin_ctzll(b)+c; b&=b-1; const Shift *s=&sh[n-2]; for(int j=0;j<s->nc;j++) V[s->cls[j]]&=~s->msk[j]; cnt++; } }
        if(!feasible(V,SIDE,NULL,K-X->nx-cnt,CAP,NULL)) return; }
      leaf(X,U); }
    return; }
  if(!feasible(U,1-SIDE,X->forb,e,h,T)) return;
  if(X->splitdepth>=0 && depth>=X->splitdepth){
    if(njobs==capjobs){ capjobs=capjobs?capjobs*2:1024; jobs=realloc(jobs,sizeof(Job)*capjobs); }
    Job *J=&jobs[njobs++]; memcpy(J->U,U,sizeof(uint64_t)*NC); memcpy(J->V,X->V,sizeof(uint64_t)*NC); memcpy(J->forb,X->forb,MAXN);
    memcpy(J->X,X->X,sizeof X->X); J->nx=X->nx; memcpy(J->H,X->H,sizeof X->H); J->nh=X->nh;
    return; }
  int n=minU(U);
  int cand[400], nc=0;
  for(int i=0;i<nop && oprimes[i]<=n;i++){ int a=n-oprimes[i]; if(!X->forb[a]) cand[nc++]=a; }
  for(int i=1;i<nc;i++){ int a=cand[i], j=i; while(j>0 && T[cand[j-1]]<T[a]){cand[j]=cand[j-1];j--;} cand[j]=a; }
  for(int i=0;i<nc;i++){
    int a=cand[i];
    uint64_t W[NC]; memcpy(W,U,sizeof W);
    const Shift *s=&sh[a];
    for(int j=0;j<s->nc;j++) W[s->cls[j]] &= ~s->msk[j];
    X->X[X->nx++]=a;
    dfs(X,W);
    X->nx--;
    X->forb[a]=1;
  }
  // hole branch: no main shift of the cover hits n; all candidates stay forbidden below; the shift n-2 is in the other part
  if(h>0){
    uint64_t W[NC]; memcpy(W,U,sizeof W); W[n%30] &= ~(1ULL<<(n/30));
    uint64_t Vsave[NC]; memcpy(Vsave,X->V,sizeof Vsave);
    const Shift *s=&sh[n-2];
    for(int j=0;j<s->nc;j++) X->V[s->cls[j]] &= ~s->msk[j];
    X->H[X->nh++]=n;
    if(!XCHECK || feasible(X->V,SIDE,NULL,K-X->nx-X->nh,CAP,NULL)) dfs(X,W);
    X->nh--;
    memcpy(X->V,Vsave,sizeof Vsave);
  }
  for(int i=0;i<nc;i++) X->forb[cand[i]]=0;
}

static void setup(void){
  memset(isprime,1,sizeof isprime); isprime[0]=isprime[1]=0;
  for(int i=2;i<=MAXN;i++) if(isprime[i]) for(int j=2*i;j<=MAXN;j+=i) isprime[j]=0;
  nop=0; for(int i=3;i<=N;i++) if(isprime[i]) oprimes[nop++]=i;
  NS=N-1;
  for(int a=0;a<NS;a++){
    Shift *s=&sh[a]; s->nc=0;
    for(int i=0;i<nop;i++){ int n=a+oprimes[i]; if(n>N) break; int c=n%30, j;
      for(j=0;j<s->nc;j++) if(s->cls[j]==c) break;
      if(j==s->nc){ if(j>=12){fprintf(stderr,"class overflow\n");exit(1);} s->cls[j]=c; s->msk[j]=0; s->nc++; }
      s->msk[j] |= 1ULL<<(n/30); }
  }
}
static pthread_mutex_t mu=PTHREAD_MUTEX_INITIALIZER;
static int nextjob; static const char *outname;
static unsigned long long gnodes[MAXD+1], gleaves[MAXD+1][MAXD+1], gn;
static void *worker(void *arg){
  int id=(int)(intptr_t)arg;
  Ctx *X=calloc(1,sizeof(Ctx)); X->splitdepth=-1;
  if(outname){ char fn[1024]; snprintf(fn,sizeof fn,"%s.%d",outname,id); X->out=fopen(fn,"w"); if(!X->out){perror(fn);exit(1);} }
  for(;;){
    pthread_mutex_lock(&mu); int j = nextjob<njobs ? nextjob++ : -1; pthread_mutex_unlock(&mu);
    if(j<0) break;
    Job *J=&jobs[j];
    memcpy(X->forb,J->forb,MAXN); memcpy(X->V,J->V,sizeof X->V); memcpy(X->X,J->X,sizeof X->X); X->nx=J->nx; memcpy(X->H,J->H,sizeof X->H); X->nh=J->nh;
    X->splitdepth=-1;
    X->nodes[J->nx+J->nh]--;
    dfs(X,J->U);
  }
  if(X->out) fclose(X->out);
  pthread_mutex_lock(&mu);
  for(int d=0;d<=MAXD;d++) gnodes[d]+=X->nodes[d];
  for(int a=0;a<=MAXD;a++) for(int b=0;b<=MAXD;b++) gleaves[a][b]+=X->leaves[a][b];
  gn+=X->nleaves;
  pthread_mutex_unlock(&mu);
  free(X); return NULL;
}
int main(int argc,char**argv){
  if(argc<7){ fprintf(stderr,"usage: half N K side CAP threads splitdepth [outfile]\n"); return 2; }
  N=atoi(argv[1]); K=atoi(argv[2]); SIDE=atoi(argv[3]); CAP=atoi(argv[4]);
  int nth=atoi(argv[5]), sd=atoi(argv[6]); outname = argc>7?argv[7]:NULL;
  if(getenv("XCHECK")) XCHECK=atoi(getenv("XCHECK"));
  if(getenv("ROUNDS")) ROUNDS=atoi(getenv("ROUNDS"));
  if(N<4||N>MAXN-2||CAP<0||K<1||K>=MAXD-1||CAP>K||(SIDE!=0&&SIDE!=1)){ fprintf(stderr,"bad args\n"); return 2; }
  setup();
  struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
  Ctx *X=calloc(1,sizeof(Ctx)); X->splitdepth=sd;
  uint64_t U[NC]; memset(U,0,sizeof U);
  for(int n=2;n<=N;n++){ if((n&1)==SIDE) U[n%30] |= 1ULL<<(n/30); else X->V[n%30] |= 1ULL<<(n/30); }
  if(outname){ char fn[1024]; snprintf(fn,sizeof fn,"%s.split",outname); X->out=fopen(fn,"wb"); }
  dfs(X,U);
  if(X->out) fclose(X->out);
  memcpy(gnodes,X->nodes,sizeof gnodes); memcpy(gleaves,X->leaves,sizeof gleaves); gn=X->nleaves;
  fprintf(stderr,"frontier jobs=%d\n",njobs);
  pthread_t th[64]; if(nth>64) nth=64;
  for(int i=0;i<nth;i++) pthread_create(&th[i],NULL,worker,(void*)(intptr_t)i);
  for(int i=0;i<nth;i++) pthread_join(th[i],NULL);
  clock_gettime(CLOCK_MONOTONIC,&t1);
  unsigned long long tot=0; for(int d=0;d<=MAXD;d++) tot+=gnodes[d];
  printf("HALF N=%d K=%d side=%d CAP=%d XCHECK=%d nodes=%llu leaves=%llu wall=%.2fs jobs=%d threads=%d\n",N,K,SIDE,CAP,XCHECK,tot,gn,(t1.tv_sec-t0.tv_sec)+(t1.tv_nsec-t0.tv_nsec)*1e-9,njobs,nth);
  for(int a=0;a<=MAXD;a++) for(int b=0;b<=MAXD;b++) if(gleaves[a][b]) printf("  leaves with %d shifts, %d holes: %llu\n",a,b,gleaves[a][b]);
  if(getenv("DEPTHS")) for(int d=0;d<=MAXD;d++) if(gnodes[d]) printf("  depth %d: %llu\n",d,gnodes[d]);
  return 0;
}
