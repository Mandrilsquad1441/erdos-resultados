// Erdos #32 finite problem: is there a set A of at most K non-negative integers
// such that every n in [2,N] is p+a, p prime, a in A?  Exhaustive branch and bound.
// SOLVER program (Claude Fable 5.2), TEAM-32.  See ../proof.md for the correctness argument.
// Usage: bb2 N K capE capO PF [threads] [split_depth] [logfile]
//   capE / capO: only covers with at most capE even shifts and at most capO odd shifts are searched
//   PF: 1 = branch on odd targets first, 0 = even targets first, -1 = smallest uncovered target
// env: SEED="a,b,c" start from these shifts already chosen (they count towards K and the caps);
//      TP=0/1 restrict the universe to even/odd targets; COUNT=1 enumerate all leaves instead of stopping
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>
#define MAXN 2000
#define NC 30
#define MAXK 20
typedef struct { int nc; uint8_t cls[12]; uint64_t msk[12]; } Shift;
static int N, K, NS, CAP[2], PF, TP=-1, COUNT=0, ROUNDS=4;
static Shift sh[MAXN];
static uint8_t isprime[MAXN+1];
static int primes[MAXN], np;

typedef struct {
  uint8_t forb[MAXN];
  int chosen[MAXK]; int nch; int used[2];
  unsigned long long nodes[MAXK+2];
  unsigned long long leaves[MAXK+1][MAXK+1];
  int found; int sol[MAXK];
  int splitdepth;
} Ctx;
typedef struct { uint64_t U[NC]; uint8_t forb[MAXN]; int chosen[MAXK]; int nch; int used[2]; } Job;
static Job *jobs; static int njobs, capjobs;

static inline int minUpar(const uint64_t *U, int par){ // par: 0/1 restrict to that parity, -1 any
  int best = 1<<30;
  for(int c=0;c<NC;c++) if(U[c] && (par<0 || (c&1)==par)){ int n = 30*__builtin_ctzll(U[c])+c; if(n<best) best=n; }
  return best;
}
// largest total of at most r values, at most c0 of them from even shifts and c1 from odd shifts
typedef struct { long long v[2][MAXK]; int n[2]; int c[2]; } Top;
static inline void top_add(Top *t, int par, long long W){
  int c=t->c[par]; if(c<=0) return; long long *v=t->v[par]; int n=t->n[par];
  if(n<c){ int i=n; t->n[par]=n+1; while(i>0&&v[i-1]<W){v[i]=v[i-1];i--;} v[i]=W; }
  else if(W>v[c-1]){ int i=c-1; while(i>0&&v[i-1]<W){v[i]=v[i-1];i--;} v[i]=W; }
}
static inline long long top_sum(const Top *t, int r){
  int i=0,j=0; long long s=0;
  while(r>0){ long long x = i<t->n[0]?t->v[0][i]:-1, y = j<t->n[1]?t->v[1][j]:-1; if(x<0&&y<0) break; if(x>=y){s+=x;i++;} else {s+=y;j++;} r--; }
  return s;
}

static int dfs(Ctx *X, const uint64_t *U, int r){
  int depth = X->nch;
  X->nodes[depth]++;
  int ucnt[NC], utot=0, upar[2]={0,0};
  for(int c=0;c<NC;c++){ ucnt[c]=__builtin_popcountll(U[c]); utot+=ucnt[c]; upar[c&1]+=ucnt[c]; }
  if(utot==0){
    X->leaves[X->used[0]][X->used[1]]++;
    if(COUNT) return 0;
    X->found=1; memcpy(X->sol,X->chosen,sizeof(int)*X->nch); for(int i=X->nch;i<MAXK;i++) X->sol[i]=-1; return 1; }
  if(r==0) return 0;
  int cl[2]={CAP[0]-X->used[0], CAP[1]-X->used[1]};
  if(cl[0]>r) cl[0]=r; if(cl[1]>r) cl[1]=r;
  static __thread uint8_t Gs[MAXK+1][MAXN][12];
  static __thread uint16_t Ts[MAXK+1][MAXN];
  uint8_t (*G)[12] = Gs[depth]; uint16_t *T = Ts[depth];
  int M[NC]; memset(M,0,sizeof M);
  for(int a=0;a<NS;a++){
    if(X->forb[a] || cl[a&1]<=0){ T[a]=0; continue; }
    const Shift *s=&sh[a]; int t=0;
    for(int j=0;j<s->nc;j++){ int g=__builtin_popcountll(U[s->cls[j]] & s->msk[j]); G[a][j]=g; t+=g; if(g>M[s->cls[j]]) M[s->cls[j]]=g; }
    T[a]=t;
  }
  for(int c=0;c<NC;c++) if(ucnt[c] && M[c]==0) return 0;   // some uncovered target has no allowed shift
  // Weighted counting bounds.  For ANY weights w_c >= 0 on the classes mod 30: if a set B of at most r allowed
  // shifts (respecting the caps) covers U then sum_{a in B} W(a) >= sum_c w_c |U_c|, W(a) = sum_c w_c |S_a ∩ U_c|.
  for(int mode=0; mode<6; mode++){
    int par = mode%3-1;              // -1: all classes, 0: even classes only, 1: odd classes only
    if(par>=0 && (upar[par]==0 || upar[1-par]==0)) continue;  // same as the "all" bound, or empty
    long long w[NC], tgt=0;
    for(int c=0;c<NC;c++){
      if(ucnt[c]==0 || (par>=0 && (c&1)!=par)) w[c]=0;
      else w[c] = mode<3 ? 1 : (1LL<<20)/M[c];
      tgt+=w[c]*ucnt[c]; }
    int rounds = mode<3 ? 1 : ROUNDS;
    for(int round=0; round<rounds; round++){
      Top tp; tp.n[0]=tp.n[1]=0; tp.c[0]=cl[0]; tp.c[1]=cl[1];
      long long wmaxv=0; int wmaxa=-1;
      for(int a=0;a<NS;a++){
        if(T[a]==0) continue;
        const Shift *s=&sh[a]; long long W=0;
        for(int j=0;j<s->nc;j++) W+=w[s->cls[j]]*G[a][j];
        if(W>wmaxv){wmaxv=W;wmaxa=a;}
        top_add(&tp,a&1,W);
      }
      if(top_sum(&tp,r)<tgt) return 0;
      if(round+1<rounds && wmaxa>=0){
        const Shift *s=&sh[wmaxa];
        for(int j=0;j<s->nc;j++) if(G[wmaxa][j]) { w[s->cls[j]] -= w[s->cls[j]]>>3; }
        tgt=0; for(int c=0;c<NC;c++) tgt+=w[c]*ucnt[c];
      }
    }
  }
  if(X->splitdepth>=0 && depth>=X->splitdepth){
    if(njobs==capjobs){ capjobs=capjobs?capjobs*2:1024; jobs=realloc(jobs,sizeof(Job)*capjobs); }
    Job *J=&jobs[njobs++]; memcpy(J->U,U,sizeof(uint64_t)*NC); memcpy(J->forb,X->forb,MAXN); memcpy(J->chosen,X->chosen,sizeof X->chosen); J->nch=X->nch; J->used[0]=X->used[0]; J->used[1]=X->used[1];
    return 0;
  }
  // branching target: smallest uncovered target of the preferred parity if there is one, else smallest uncovered
  int n;
  if(PF>=0 && upar[PF]>0) n=minUpar(U,PF); else n=minUpar(U,-1);
  if(cl[1-(n&1)]<=0){
    // No shift of the opposite parity may be added any more.  A target m with the parity of n can then only be
    // covered by the shift m-2 (m-a must be the prime 2).  So every uncovered target of this parity forces its shift.
    int q=n&1, cnt=0, fa[MAXK];
    for(int c=q;c<NC;c+=2){ uint64_t b=U[c]; while(b){ int m=30*__builtin_ctzll(b)+c; b&=b-1; int a=m-2;
        if(a<0 || X->forb[a] || cnt>=r || cnt>=cl[q]) return 0;
        fa[cnt++]=a; } }
    uint64_t V[NC]; memcpy(V,U,sizeof V);
    for(int i=0;i<cnt;i++){ const Shift *s=&sh[fa[i]]; for(int j=0;j<s->nc;j++) V[s->cls[j]] &= ~s->msk[j]; X->chosen[X->nch++]=fa[i]; }
    X->used[q]+=cnt;
    int res=dfs(X,V,r-cnt);
    X->nch-=cnt; X->used[q]-=cnt;
    return res;
  }
  int cand[400], nc=0;
  for(int i=0;i<np && primes[i]<=n;i++){ int a=n-primes[i]; if(!X->forb[a] && cl[a&1]>0) cand[nc++]=a; }
  for(int i=1;i<nc;i++){ int a=cand[i], j=i; while(j>0 && T[cand[j-1]]<T[a]){cand[j]=cand[j-1];j--;} cand[j]=a; }
  int res=0, done=0;
  for(int i=0;i<nc;i++){
    int a=cand[i];
    if(r==1 && T[a]<utot) break;  // sorted by gain: no later candidate covers everything either
    uint64_t V[NC]; memcpy(V,U,sizeof V);
    const Shift *s=&sh[a];
    for(int j=0;j<s->nc;j++) V[s->cls[j]] &= ~s->msk[j];
    X->chosen[X->nch++]=a; X->used[a&1]++;
    res=dfs(X,V,r-1);
    X->nch--; X->used[a&1]--;
    if(res) break;
    X->forb[a]=1; done=i+1;   // a is finished here: exclude it in the later siblings' subtrees
  }
  for(int i=0;i<done;i++) X->forb[cand[i]]=0;
  return res;
}

static void setup(void){
  memset(isprime,1,sizeof isprime); isprime[0]=isprime[1]=0;
  for(int i=2;i<=MAXN;i++) if(isprime[i]) for(int j=2*i;j<=MAXN;j+=i) isprime[j]=0;
  np=0; for(int i=2;i<=N;i++) if(isprime[i]) primes[np++]=i;
  NS=N-1;
  for(int a=0;a<NS;a++){
    Shift *s=&sh[a]; s->nc=0;
    for(int i=0;i<np;i++){ int n=a+primes[i]; if(n>N) break; int c=n%30, j;
      for(j=0;j<s->nc;j++) if(s->cls[j]==c) break;
      if(j==s->nc){ if(j>=12){fprintf(stderr,"class overflow\n");exit(1);} s->cls[j]=c; s->msk[j]=0; s->nc++; }
      s->msk[j] |= 1ULL<<(n/30); }
  }
}

static pthread_mutex_t mu=PTHREAD_MUTEX_INITIALIZER;
static int nextjob; static uint8_t *jobdone; static FILE *logf;
static int gfound; static int gsol[MAXK]; static unsigned long long gnodes[MAXK+2], gleaves[MAXK+1][MAXK+1];
static void *worker(void *arg){
  (void)arg;
  Ctx *X=calloc(1,sizeof(Ctx));
  for(;;){
    pthread_mutex_lock(&mu);
    while(nextjob<njobs && jobdone[nextjob]) nextjob++;
    int j = (nextjob<njobs && !gfound) ? nextjob++ : -1;
    pthread_mutex_unlock(&mu);
    if(j<0) break;
    Job *J=&jobs[j];
    memcpy(X->forb,J->forb,MAXN); memcpy(X->chosen,J->chosen,sizeof X->chosen); X->nch=J->nch; X->used[0]=J->used[0]; X->used[1]=J->used[1];
    memset(X->nodes,0,sizeof X->nodes); memset(X->leaves,0,sizeof X->leaves); X->found=0; X->splitdepth=-1;
    struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
    int res=dfs(X,J->U,K-J->nch);
    X->nodes[J->nch]--; // the root of the job was already counted in the split pass
    clock_gettime(CLOCK_MONOTONIC,&t1);
    unsigned long long tot=0, lv=0; for(int d=0;d<=MAXK;d++) tot+=X->nodes[d];
    for(int a=0;a<=MAXK;a++) for(int b=0;b<=MAXK;b++) lv+=X->leaves[a][b];
    pthread_mutex_lock(&mu);
    for(int d=0;d<=MAXK;d++) gnodes[d]+=X->nodes[d];
    for(int a=0;a<=MAXK;a++) for(int b=0;b<=MAXK;b++) gleaves[a][b]+=X->leaves[a][b];
    if(logf){
      fprintf(logf,"JOB %d of %d N=%d K=%d capE=%d capO=%d PF=%d prefix",j,njobs,N,K,CAP[0],CAP[1],PF);
      for(int i=0;i<J->nch;i++) fprintf(logf," %d",J->chosen[i]);
      fprintf(logf," result %s nodes %llu leaves %llu sec %.2f",res?"COVER":"NONE",tot,lv,(t1.tv_sec-t0.tv_sec)+(t1.tv_nsec-t0.tv_nsec)*1e-9);
      if(res){ fprintf(logf," sol"); for(int i=0;i<K&&X->sol[i]>=0;i++) fprintf(logf," %d",X->sol[i]); }
      fprintf(logf,"\n"); fflush(logf);
    }
    if(res && !gfound){ gfound=1; memcpy(gsol,X->sol,sizeof gsol); }
    pthread_mutex_unlock(&mu);
  }
  free(X); return NULL;
}

// ---- batch mode: SEEDFILE=<leaf file of half.c>.  Every line "L x1 x2 .. | h1 h2 .." is one completion with seed
// {x_i} ∪ {h_j - 2}.  Same dfs as the single-seed mode; several threads; one summary line at the end.
static char **blines; static long nbl, bnext; static long bcover, bnone; static unsigned long long bnodes; static char bfirst[1024];
static FILE *bprog;
static void *bworker(void *arg){
  (void)arg; Ctx *X=malloc(sizeof(Ctx));
  for(;;){
    pthread_mutex_lock(&mu); long j = bnext<nbl ? bnext++ : -1; pthread_mutex_unlock(&mu);
    if(j<0) break;
    memset(X,0,sizeof(Ctx)); X->splitdepth=-1;
    uint64_t U[NC]; memset(U,0,sizeof U); for(int n=2;n<=N;n++) U[n%30] |= 1ULL<<(n/30);
    char *p=blines[j]+1; int hole=0, bad=0;
    while(*p){ while(*p==' ') p++; if(*p=='|'){hole=1;p++;continue;} if(*p=='\n'||!*p) break; char *q; long a=strtol(p,&q,10); if(q==p){bad=1;break;} p=q;
      if(hole) a-=2;
      if(a<0||a>=NS||X->nch>=K){bad=1;break;}
      int dup=0; for(int i=0;i<X->nch;i++) if(X->chosen[i]==a) dup=1;
      if(!dup){ const Shift *s=&sh[a]; for(int t=0;t<s->nc;t++) U[s->cls[t]] &= ~s->msk[t]; X->chosen[X->nch++]=a; X->used[a&1]++; } }
    if(bad || X->used[0]>CAP[0] || X->used[1]>CAP[1]){ fprintf(stderr,"bad seed line %ld\n",j); exit(3); }
    int res=dfs(X,U,K-X->nch);
    unsigned long long tot=0; for(int d=0;d<=MAXK;d++) tot+=X->nodes[d];
    pthread_mutex_lock(&mu);
    bnodes+=tot; if(res){ if(!bcover){ int o=0; for(int i=0;i<K&&X->sol[i]>=0;i++) o+=snprintf(bfirst+o,sizeof bfirst-o,"%d ",X->sol[i]); } bcover++; } else bnone++;
    if(bprog && (bcover+bnone)%100000==0){ fprintf(bprog,"progress %ld of %ld done, covers %ld\n",bcover+bnone,nbl,bcover); fflush(bprog); }
    pthread_mutex_unlock(&mu);
  }
  free(X); return NULL;
}
static int batch(const char *fn,int nth){
  FILE *f=fopen(fn,"r"); if(!f){perror(fn);return 2;}
  char line[2048]; long cap=0;
  while(fgets(line,sizeof line,f)){ if(line[0]!='L') { fprintf(stderr,"bad line\n"); return 2; } if(!strchr(line,'\n')){ fprintf(stderr,"truncated line\n"); return 2; }
    if(nbl==cap){ cap=cap?cap*2:4096; blines=realloc(blines,cap*sizeof(char*)); } blines[nbl++]=strdup(line); }
  fclose(f);
  struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
  if(getenv("PROGRESS")) bprog=fopen(getenv("PROGRESS"),"w");
  pthread_t th[64]; if(nth>64) nth=64; if(nth<1) nth=1;
  for(int i=0;i<nth;i++) pthread_create(&th[i],NULL,bworker,NULL);
  for(int i=0;i<nth;i++) pthread_join(th[i],NULL);
  clock_gettime(CLOCK_MONOTONIC,&t1);
  printf("BATCH N=%d K=%d capE=%d capO=%d seeds=%ld completed=%ld covers=%ld none=%ld nodes=%llu wall=%.2fs threads=%d",N,K,CAP[0],CAP[1],nbl,bcover+bnone,bcover,bnone,bnodes,(t1.tv_sec-t0.tv_sec)+(t1.tv_nsec-t0.tv_nsec)*1e-9,nth);
  if(bcover) printf(" first_cover= %s",bfirst);
  printf("\n");
  return 0;
}

int main(int argc,char**argv){
  if(argc<6){ fprintf(stderr,"usage: bb2 N K capE capO PF [threads] [split_depth] [logfile]\n"); return 2; }
  N=atoi(argv[1]); K=atoi(argv[2]); CAP[0]=atoi(argv[3]); CAP[1]=atoi(argv[4]); PF=atoi(argv[5]);
  int nth = argc>6?atoi(argv[6]):1, sd = argc>7?atoi(argv[7]):0;
  const char *lf = argc>8?argv[8]:NULL;
  if(getenv("TP")) TP=atoi(getenv("TP"));
  if(getenv("COUNT")) COUNT=atoi(getenv("COUNT"));
  if(getenv("ROUNDS")) ROUNDS=atoi(getenv("ROUNDS"));
  if(N<2||N>MAXN-2||K<1||K>MAXK-1){ fprintf(stderr,"bad args\n"); return 2; }
  setup();
  if(getenv("SEEDFILE")) return batch(getenv("SEEDFILE"),nth);
  struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
  uint64_t U[NC]; memset(U,0,sizeof U); for(int n=2;n<=N;n++) if(TP<0 || (n&1)==TP) U[n%30] |= 1ULL<<(n/30);
  Ctx *X=calloc(1,sizeof(Ctx)); X->splitdepth = sd<K?sd:K-1;
  if(getenv("SEED")){ char *p=getenv("SEED"); while(*p){ char *q; long a=strtol(p,&q,10); if(q==p) break;
      if(a<0||a>=NS||X->nch>=K){ fprintf(stderr,"bad seed\n"); return 2; }
      int dup=0; for(int i=0;i<X->nch;i++) if(X->chosen[i]==a) dup=1;
      if(!dup){ const Shift *s=&sh[a]; for(int j=0;j<s->nc;j++) U[s->cls[j]] &= ~s->msk[j]; X->chosen[X->nch++]=a; X->used[a&1]++; }
      p=q; while(*p==','||*p==' ') p++; }
    if(X->used[0]>CAP[0]||X->used[1]>CAP[1]){ fprintf(stderr,"seed exceeds caps\n"); return 2; }
    X->splitdepth += X->nch; if(X->splitdepth>K-1) X->splitdepth=K-1; }
  int seedn=X->nch;
  int res=dfs(X,U,K-seedn);
  memcpy(gnodes,X->nodes,sizeof gnodes); memcpy(gleaves,X->leaves,sizeof gleaves);
  if(res){ gfound=1; memcpy(gsol,X->sol,sizeof gsol); }
  int resumed=0;
  jobdone=calloc(njobs+1,1);
  if(lf && !COUNT){
    FILE *f=fopen(lf,"r"); if(f){ char line[4096]; int j,nj,n,k,ce,co,pf; char rs[16]; unsigned long long nd;
      while(fgets(line,sizeof line,f)){ char *p=strstr(line," result "); if(!p) continue;
        if(sscanf(line,"JOB %d of %d N=%d K=%d capE=%d capO=%d PF=%d",&j,&nj,&n,&k,&ce,&co,&pf)==7 && nj==njobs && n==N && k==K && ce==CAP[0] && co==CAP[1] && pf==PF && sscanf(p," result %15s nodes %llu",rs,&nd)==2 && !strcmp(rs,"NONE") && j>=0 && j<njobs && !jobdone[j]){
          char buf[512]; int o=0; for(int i=0;i<jobs[j].nch;i++) o+=snprintf(buf+o,sizeof buf-o," %d",jobs[j].chosen[i]);
          char *q=strstr(line,"prefix"); if(q && !strncmp(q+6,buf,o) && !strncmp(q+6+o," result",7)){ jobdone[j]=1; resumed++; gnodes[MAXK+1]+=nd; }
        } }
      fclose(f); } }
  if(lf) logf=fopen(lf,"a");
  fprintf(stderr,"N=%d K=%d frontier jobs=%d (resumed %d) threads=%d\n",N,K,njobs,resumed,nth);
  pthread_t th[64]; if(nth>64) nth=64;
  for(int i=0;i<nth;i++) pthread_create(&th[i],NULL,worker,NULL);
  for(int i=0;i<nth;i++) pthread_join(th[i],NULL);
  clock_gettime(CLOCK_MONOTONIC,&t1);
  unsigned long long tot=0; for(int d=0;d<=MAXK+1;d++) tot+=gnodes[d];
  char out[2048]; int o=0;
  o+=snprintf(out+o,sizeof out-o,"N=%d K=%d capE=%d capO=%d PF=%d TP=%d result=%s nodes=%llu wall=%.2fs jobs=%d resumed=%d",N,K,CAP[0],CAP[1],PF,TP,gfound?"COVER":"NONE",tot,(t1.tv_sec-t0.tv_sec)+(t1.tv_nsec-t0.tv_nsec)*1e-9,njobs,resumed);
  if(gfound){ o+=snprintf(out+o,sizeof out-o," A="); for(int i=0;i<K&&gsol[i]>=0;i++) o+=snprintf(out+o,sizeof out-o,"%d ",gsol[i]); }
  printf("%s\n",out);
  if(COUNT){ for(int a=0;a<=MAXK;a++) for(int b=0;b<=MAXK;b++) if(gleaves[a][b]) printf("  leaves with %d even shifts, %d odd shifts: %llu\n",a,b,gleaves[a][b]); }
  if(getenv("DEPTHS")){ for(int d=0;d<=K;d++) printf("  depth %d: %llu\n",d,gnodes[d]); }
  if(logf){ fprintf(logf,"DONE %s\n",out); fclose(logf); }
  return 0;
}
