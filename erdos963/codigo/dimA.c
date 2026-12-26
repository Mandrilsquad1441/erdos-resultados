/* dimA.c -- engine A for Erdos #963 constructions (lane W12-01).
   A set B of positive integers is dissociated iff all 2^|B| subset sums are distinct,
   iff no nonzero eps in {-1,0,1}^B has sum eps_b b = 0.
   D(B) = { sum eps_b b : eps in {-1,0,1}^B }  (symmetric difference set of subset sums).
   B u {y} is dissociated  iff  B dissociated and y not in D(B).
   D(B u {y}) = D(B) u (D(B)+y) u (D(B)-y).
   We keep D(B) as a bitset over [-T,T] (bit v+T) and do a DFS over dissociated subsets,
   elements taken in decreasing order.
   Modes:
     dimA check k file        : is dim(S) <= k ? (no dissociated (k+1)-subset). Prints witness if not.
     dimA count k file        : number of dissociated j-subsets for j=1..k+1 (full enumeration).
     dimA search k N rmax rlo [AW] : S={1..N}\R, R subset of [rlo..N], |R|<=rmax; max E subset of (N,N+64*AW]
                                with dim(S u E)<=k (exact branch and bound over E).
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXW 80          /* max words of the D bitset (5120 bits) */
#define MAXN 400
#define MAXK 12
typedef uint64_t u64;

static int NW, T;                 /* bitset words, offset */
static u64 Dst[MAXK+2][MAXW];     /* D bitsets per depth */
static int A[MAXN], NA;           /* current set, descending */
static int K;                     /* target: dimension <= K */
static long long nodes;

static inline int getbit(const u64 *d, int pos){ return (d[pos>>6]>>(pos&63))&1; }
static inline u64 get64(const u64 *d, int pos){ /* bits pos..pos+63, pos>=0, pos+63 < 64*NW */
  int w=pos>>6, b=pos&63; if(b==0) return d[w];
  u64 lo=d[w]>>b; u64 hi=(w+1<NW)? d[w+1]<<(64-b):0; return lo|hi; }
static void extend(const u64 *d, int y, u64 *out){
  int ws=y>>6, bs=y&63;
  for(int i=0;i<NW;i++){
    u64 v=d[i];
    /* shift left by y (value + y) */
    int j=i-ws; u64 l=0;
    if(j>=0){ l = bs? (d[j]<<bs) | (j-1>=0? d[j-1]>>(64-bs):0) : d[j]; }
    /* shift right by y (value - y) */
    int jj=i+ws; u64 r=0;
    if(jj<NW){ r = bs? (d[jj]>>bs) | (jj+1<NW? d[jj+1]<<(64-bs):0) : d[jj]; }
    out[i]=v|l|r;
  }
}
static void init_T(int maxval, int k){
  T = maxval*(k+1)+64; int bits=2*T+1+128; NW=(bits+63)/64;
  if(NW>MAXW){ fprintf(stderr,"bitset too large\n"); exit(1);} }
static void d_single0(u64 *d){ memset(d,0,sizeof(u64)*NW); d[T>>6]|=1ULL<<(T&63); }

/* ---------- has a dissociated (K+1)-subset? DFS with forced prefix ---------- */
static int wit[MAXK+2];
static int dfs_has(int depth, int start, int need){  /* depth = current |B|, need = target size */
  nodes++;
  u64 *d=Dst[depth];
  if(depth==need-1){
    for(int j=start;j<NA;j++){ int y=A[j]; if(!getbit(d,y+T)){ wit[depth]=y; return 1; } }
    return 0;
  }
  for(int j=start;j<=NA-(need-depth);j++){
    int y=A[j]; if(getbit(d,y+T)) continue;
    extend(d,y,Dst[depth+1]); wit[depth]=y;
    if(dfs_has(depth+1,j+1,need)) return 1;
  }
  return 0;
}
/* ---------- counting ---------- */
static long long cnt[MAXK+3];
static void dfs_count(int depth,int start,int maxd){
  u64 *d=Dst[depth];
  for(int j=start;j<NA;j++){ int y=A[j]; if(getbit(d,y+T)) continue;
    cnt[depth+1]++;
    if(depth+1<maxd){ extend(d,y,Dst[depth+1]); dfs_count(depth+1,j+1,maxd);} }
}
/* ---------- allowed window: AND over dissociated K-subsets B of D(B), window [lo,lo+64*AW) ---------- */
static int AWn, LO; static u64 acc[8];
static int dfs_allow(int depth,int start){ /* returns 1 if acc became all zero (early stop) */
  u64 *d=Dst[depth];
  if(depth==K-1){
    for(int j=start;j<NA;j++){ int y=A[j]; if(getbit(d,y+T)) continue;
      int z=1;
      for(int w=0;w<AWn;w++){ int p=T+LO+64*w;
        acc[w] &= get64(d,p) | get64(d,p-y) | get64(d,p+y); if(acc[w]) z=0; }
      nodes++;
      if(z) return 1; }
    return 0;
  }
  for(int j=start;j<=NA-(K-depth);j++){ int y=A[j]; if(getbit(d,y+T)) continue;
    extend(d,y,Dst[depth+1]); if(dfs_allow(depth+1,j+1)) return 1; }
  return 0;
}
static int cmpdesc(const void*a,const void*b){ return *(int*)b-*(int*)a; }
static void set_A(const int *s,int n){ NA=n; memcpy(A,s,sizeof(int)*n); qsort(A,NA,sizeof(int),cmpdesc); }
/* allowed(S) on window; if forced x>0, only subsets B containing x (x must not be in A) */
static void allowed(int forced, u64 *out){
  for(int w=0;w<AWn;w++) acc[w]=~0ULL;
  d_single0(Dst[0]);
  if(forced){ if(K==1){ /* B={x}: D={-x,0,x} */ u64 t[MAXW]; extend(Dst[0],forced,t);
        for(int w=0;w<AWn;w++){int p=T+LO+64*w; acc[w]&=get64(t,p);} }
    else { extend(Dst[0],forced,Dst[1]);
      /* shift depth: we need K-1 more from A; reuse dfs_allow with depth offset */
      /* emulate: copy Dst[1] to Dst[0] and run with K-1 */
      memcpy(Dst[0],Dst[1],sizeof(u64)*NW); int K0=K; K=K0-1; dfs_allow(0,0); K=K0; } }
  else dfs_allow(0,0);
  for(int w=0;w<AWn;w++) out[w]=acc[w];
}
static int read_set(const char *fn,int *s){ FILE*f=fopen(fn,"r"); if(!f){perror(fn);exit(1);} int n=0,x; while(fscanf(f,"%d",&x)==1) s[n++]=x; fclose(f); return n; }

/* ---------- search ---------- */
static int base[MAXN], nb; static int bestE, bestSet[MAXN], bestN;
static int curE[64], nE;
static int popc(const u64*a){int c=0; for(int w=0;w<AWn;w++) c+=__builtin_popcountll(a[w]); return c;}
static int Nglob;
static void edfs(u64 *cand, int startbit){
  /* current set = base u curE ; cand = allowed(current) restricted to window bits >= startbit */
  int c=0; for(int b=startbit;b<64*AWn;b++) if((cand[b>>6]>>(b&63))&1) c++;
  if(nE>bestE){ bestE=nE; bestN=0; for(int i=0;i<nb;i++) bestSet[bestN++]=base[i]; for(int i=0;i<nE;i++) bestSet[bestN++]=curE[i]; }
  if(nE+c<=bestE) return;
  for(int b=startbit;b<64*AWn;b++){
    if(!((cand[b>>6]>>(b&63))&1)) continue;
    /* remaining count bound */
    int rem=0; for(int bb=b;bb<64*AWn;bb++) if((cand[bb>>6]>>(bb&63))&1) rem++;
    if(nE+rem<=bestE) return;
    int x=LO+b;
    int s[MAXN]; int n=0; for(int i=0;i<nb;i++) s[n++]=base[i]; for(int i=0;i<nE;i++) s[n++]=curE[i];
    set_A(s,n); u64 f[8]; allowed(x,f);
    u64 nc[8]; for(int w=0;w<AWn;w++) nc[w]=cand[w]&f[w];
    curE[nE++]=x; edfs(nc,b+1); nE--;
  }
}
int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"usage\n");return 1;}
  K=atoi(argv[2]);
  if(!strcmp(argv[1],"check")||!strcmp(argv[1],"count")){
    int s[MAXN]; int n=read_set(argv[3],s); int mx=0; for(int i=0;i<n;i++) if(s[i]>mx) mx=s[i];
    for(int i=0;i<n;i++){ if(s[i]<=0){fprintf(stderr,"nonpositive\n");return 1;} for(int j=0;j<i;j++) if(s[i]==s[j]){fprintf(stderr,"dup\n");return 1;} }
    init_T(mx,K+1); set_A(s,n); d_single0(Dst[0]);
    if(!strcmp(argv[1],"check")){
      int h=dfs_has(0,0,K+1);
      printf("n=%d max=%d k=%d : %s  (nodes %lld)\n",n,mx,K,h?"HAS a dissociated (k+1)-subset":"dim <= k",nodes);
      if(h){ printf("witness:"); for(int i=0;i<=K;i++) printf(" %d",wit[i]); printf("\n"); }
      return 0;
    } else {
      memset(cnt,0,sizeof cnt); dfs_count(0,0,K+1);
      printf("n=%d max=%d counts j=1..%d:",n,mx,K+1); for(int j=1;j<=K+1;j++) printf(" %lld",cnt[j]); printf("\n"); return 0;
    }
  }
  if(!strcmp(argv[1],"search")){
    int N=atoi(argv[3]), rmax=atoi(argv[4]), rlo=atoi(argv[5]); AWn= argc>6? atoi(argv[6]):1; LO=N+1; Nglob=N;
    init_T(N+64*AWn,K+1);
    int best_overall=-100;
    /* enumerate R as combinations of [rlo..N] of size 0..rmax */
    int idx[16];
    for(int r=0;r<=rmax;r++){
      int m=N-rlo+1; if(r>m) break;
      for(int i=0;i<r;i++) idx[i]=i;
      while(1){
        int inR[MAXN]={0}; for(int i=0;i<r;i++) inR[rlo+idx[i]]=1;
        nb=0; for(int v=1;v<=N;v++) if(!inR[v]) base[nb++]=v;
        set_A(base,nb); u64 al[8]; nodes=0; allowed(0,al);
        bestE=-1; nE=0; edfs(al,0);
        int gain=bestE-r;
        if(gain>=best_overall-0){ if(gain>best_overall) best_overall=gain;
          printf("k=%d N=%d R={",K,N); for(int i=0;i<r;i++) printf("%s%d",i?",":"",rlo+idx[i]);
          printf("} |allowed|=%d bestE=%d size=%d gain=%d E={",popc(al),bestE,nb+bestE,gain);
          for(int i=nb;i<bestN;i++) printf("%s%d",i>nb?",":"",bestSet[i]); printf("}\n"); fflush(stdout); }
        /* next combination */
        int i=r-1; while(i>=0 && idx[i]==m-r+i) i--; if(i<0) break; idx[i]++; for(int j=i+1;j<r;j++) idx[j]=idx[j-1]+1;
      }
    }
    printf("done best gain %d\n",best_overall); return 0;
  }
  return 1;
}
