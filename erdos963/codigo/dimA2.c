/* dimA2.c -- engine A (optimized) for Erdos #963 constructions (lane W12-01).
   Same mathematics as dimA.c:
   B dissociated <=> no nonzero eps in {-1,0,1}^B with sum eps_b b = 0.
   D(B) = { sum eps_b b }.  B u {y} dissociated <=> B dissociated and y notin D(B).
   D(B u {y}) = D(B) u (D(B)+y) u (D(B)-y).  D kept as bitset over [-T,T].
   Optimization: at depth d only the part of D(B) that later levels can read is computed.
   Modes:
     check k file        : dim(S) <= k ?  (prints witness (k+1)-subset if not)
     count k file        : number of dissociated j-subsets, j=1..k+1
     allowed k file LO AW: x in [LO,LO+64AW) (x notin S) with dim(S u {x}) <= k
     search k N rmax rlo rhi AW : S={1..N}\R, R subset [rlo..rhi], |R|<=rmax; exact max E in (N,N+64AW]
     extend k file AW    : exact max E in (max S, max S+64AW] with dim(S u E) <= k
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXW 96
#define MAXN 512
#define MAXK 12
typedef uint64_t u64;
static int NW, T, W;               /* words, offset, max value considered */
static u64 Dst[MAXK+2][MAXW];
static int A[MAXN], NA, K;
static long long nodes;
static int LO, AWn;
static int wlo[MAXK+2], whi[MAXK+2]; /* word range valid at each depth */
static int SWn; static u64 LE[MAXN][8]; /* LE[j] = bitset of values A[j..NA-1] (values <= A[j]) over [0,64*SWn) */

static inline int getbit(const u64 *d,int pos){ return (d[pos>>6]>>(pos&63))&1; }
static inline u64 get64(const u64 *d,int pos){ int w=pos>>6,b=pos&63; if(!b) return d[w]; return (d[w]>>b)|(d[w+1]<<(64-b)); }
static void extend(const u64 *d,int y,u64 *out,int lo,int hi){
  int ws=y>>6, bs=y&63;
  if(bs){ for(int i=lo;i<=hi;i++){ int j=i-ws, jj=i+ws;
      out[i]=d[i] | (d[j]<<bs) | (d[j-1]>>(64-bs)) | (d[jj]>>bs) | (d[jj+1]<<(64-bs)); } }
  else { for(int i=lo;i<=hi;i++) out[i]=d[i]|d[i-ws]|d[i+ws]; }
}
static void setup(int maxval,int k,int mode_allow){
  W=maxval;
  /* r[d]: radius of positions needed at depth d */
  int r[MAXK+2];
  if(mode_allow){ r[k-1]= LO+64*AWn+W+64; for(int d=k-2;d>=0;d--) r[d]=r[d+1]+W+64; }
  else { r[k]=W+64; for(int d=k-1;d>=0;d--) r[d]=r[d+1]+W+64; }
  T=r[0]+128; NW=(2*T+256)/64+2; if(NW>MAXW){fprintf(stderr,"NW too big %d\n",NW);exit(1);}
  int top=mode_allow? k-1:k;
  for(int d=0;d<=top;d++){ wlo[d]=(T-r[d])>>6; whi[d]=((T+r[d])>>6)+1; if(wlo[d]<1) wlo[d]=1; if(whi[d]>NW-2) whi[d]=NW-2; }
  SWn=(W+1+63)/64; if(SWn>8){fprintf(stderr,"W too big\n");exit(1);}
}
static int cmpdesc(const void*a,const void*b){ return *(int*)b-*(int*)a; }
static void set_A(const int*s,int n){ NA=n; memcpy(A,s,sizeof(int)*n); qsort(A,NA,sizeof(int),cmpdesc);
  u64 cur[8]={0}; for(int j=NA-1;j>=0;j--){ cur[A[j]>>6]|=1ULL<<(A[j]&63); memcpy(LE[j],cur,sizeof cur);} memset(LE[NA],0,sizeof(u64)*8); }
static void d0(u64*d){ memset(d,0,sizeof(u64)*NW); d[T>>6]|=1ULL<<(T&63); }

static int wit[MAXK+2];
static int dfs_has(int depth,int start){ /* look for dissociated (K+1)-subset */
  nodes++; u64*d=Dst[depth];
  if(depth==K){ if(start>=NA) return 0;
    for(int w=0;w<SWn;w++){ u64 c=LE[start][w] & ~get64(d,T+64*w); if(c){ wit[depth]=64*w+__builtin_ctzll(c); return 1; } }
    return 0; }
  for(int j=start;j<=NA-(K+1-depth);j++){ int y=A[j]; if(getbit(d,T+y)) continue;
    extend(d,y,Dst[depth+1],wlo[depth+1],whi[depth+1]); wit[depth]=y;
    if(dfs_has(depth+1,j+1)) return 1; }
  return 0;
}
static long long cnt[MAXK+3];
static void dfs_count(int depth,int start){ u64*d=Dst[depth];
  if(depth==K){ for(int w=0;w<SWn;w++) cnt[K+1]+=__builtin_popcountll(LE[start][w] & ~get64(d,T+64*w)); return; }
  for(int j=start;j<NA;j++){ int y=A[j]; if(getbit(d,T+y)) continue; cnt[depth+1]++;
    extend(d,y,Dst[depth+1],wlo[depth+1],whi[depth+1]); dfs_count(depth+1,j+1); } }
static u64 acc[8];
static int dfs_allow(int depth,int start,int last){ /* last = depth at which final element is chosen */
  u64*d=Dst[depth];
  if(depth==last){
    for(int w=0;w<SWn;w++){ u64 c=LE[start][w] & ~get64(d,T+64*w);
      while(c){ int y=64*w+__builtin_ctzll(c); c&=c-1; nodes++;
        int z=1; for(int v=0;v<AWn;v++){ int p=T+LO+64*v; acc[v]&= get64(d,p)|get64(d,p-y)|get64(d,p+y); if(acc[v]) z=0; }
        if(z) return 1; } }
    return 0; }
  for(int j=start;j<NA;j++){ int y=A[j]; if(getbit(d,T+y)) continue;
    extend(d,y,Dst[depth+1],wlo[depth+1],whi[depth+1]); if(dfs_allow(depth+1,j+1,last)) return 1; }
  return 0;
}
/* allowed(S) in window, over dissociated K-subsets; if forced>0, only those containing forced */
static void allowed(int forced,u64*out){
  for(int v=0;v<AWn;v++) acc[v]=~0ULL;
  d0(Dst[0]);
  if(!forced){ if(K>=1) dfs_allow(0,0,K-1); }
  else { if(K==1){ u64 t[MAXW]; memset(t,0,sizeof t); extend(Dst[0],forced,t,1,NW-2); for(int v=0;v<AWn;v++){int p=T+LO+64*v; acc[v]&=get64(t,p);} }
         else { extend(Dst[0],forced,Dst[1],wlo[1],whi[1]); dfs_allow(1,0,K-1); } }
  for(int v=0;v<AWn;v++) out[v]=acc[v];
}
static int read_set(const char*fn,int*s){ FILE*f=fopen(fn,"r"); if(!f){perror(fn);exit(1);} int n=0,x; while(fscanf(f,"%d",&x)==1) s[n++]=x; fclose(f); return n; }
static void validate(int*s,int n){ for(int i=0;i<n;i++){ if(s[i]<=0){fprintf(stderr,"nonpositive\n");exit(1);} for(int j=0;j<i;j++) if(s[i]==s[j]){fprintf(stderr,"dup %d\n",s[i]);exit(1);} } }

static int base[MAXN],nb,bestE,bestSet[MAXN],bestN,curE[128],nE;
static long long edfs_nodes;
static void edfs(u64*cand,int startbit){
  edfs_nodes++;
  if(nE>bestE){ bestE=nE; bestN=0; for(int i=0;i<nb;i++) bestSet[bestN++]=base[i]; for(int i=0;i<nE;i++) bestSet[bestN++]=curE[i]; }
  for(int b=startbit;b<64*AWn;b++){
    if(!((cand[b>>6]>>(b&63))&1)) continue;
    int rem=0; for(int bb=b;bb<64*AWn;bb++) if((cand[bb>>6]>>(bb&63))&1) rem++;
    if(nE+rem<=bestE) return;
    int x=LO+b; int s[MAXN],n=0; for(int i=0;i<nb;i++) s[n++]=base[i]; for(int i=0;i<nE;i++) s[n++]=curE[i];
    set_A(s,n); u64 f[8]; allowed(x,f); u64 nc[8]; for(int v=0;v<AWn;v++) nc[v]=cand[v]&f[v];
    curE[nE++]=x; edfs(nc,b+1); nE--;
  }
}
/* ---------- profile: for window x, list of dissociated K-subsets B with B u {x} dissociated ---------- */
typedef struct { u64 m[4]; } msk;   /* bitmask over element indices (NA <= 256) */
static msk *lst[64*8]; static long long lcnt[64*8]; static int CAP; static msk inter[64*8];
static int stk[MAXK+2]; static u64 cmaskW[8];
static void dfs_prof(int depth,int start){
  u64*d=Dst[depth];
  if(depth==K-1){
    for(int w=0;w<SWn;w++){ u64 c=LE[start][w] & ~get64(d,T+64*w);
      while(c){ int y=64*w+__builtin_ctzll(c); c&=c-1; nodes++;
        /* index of y in A: A descending; find via lookup */
        extern int idxof[]; stk[depth]=idxof[y];
        for(int v=0;v<AWn;v++){ int p=T+LO+64*v; u64 nd= ~(get64(d,p)|get64(d,p-y)|get64(d,p+y)) & cmaskW[v];
          while(nd){ int b=64*v+__builtin_ctzll(nd); nd&=nd-1;
            msk mm={{0,0,0,0}}; for(int t=0;t<K;t++) mm.m[stk[t]>>6]|=1ULL<<(stk[t]&63);
            if(lcnt[b]<CAP) lst[b][lcnt[b]]=mm;
            if(lcnt[b]==0) inter[b]=mm; else for(int q=0;q<4;q++) inter[b].m[q]&=mm.m[q];
            lcnt[b]++; } } } }
    return; }
  for(int j=start;j<NA;j++){ int y=A[j]; if(getbit(d,T+y)) continue; stk[depth]=j;
    extend(d,y,Dst[depth+1],wlo[depth+1],whi[depth+1]); dfs_prof(depth+1,j+1); }
}
int idxof[4096];
static inline int inm(const msk*m,int i){ return (m->m[i>>6]>>(i&63))&1; }
int main(int argc,char**argv){
  if(argc<3) return 1; K=atoi(argv[2]);
  const char*m=argv[1];
  if(!strcmp(m,"check")||!strcmp(m,"count")){
    int s[MAXN]; int n=read_set(argv[3],s); validate(s,n); int mx=0; for(int i=0;i<n;i++) if(s[i]>mx) mx=s[i];
    setup(mx,K,0); set_A(s,n); d0(Dst[0]);
    if(!strcmp(m,"check")){ int h=dfs_has(0,0);
      printf("n=%d max=%d k=%d : %s (nodes %lld)\n",n,mx,K,h?"HAS a dissociated (k+1)-subset":"dim <= k",nodes);
      if(h){printf("witness:"); for(int i=0;i<=K;i++) printf(" %d",wit[i]); printf("\n");} }
    else { memset(cnt,0,sizeof cnt); dfs_count(0,0); printf("n=%d max=%d counts j=1..%d:",n,mx,K+1); for(int j=1;j<=K+1;j++) printf(" %lld",cnt[j]); printf("\n"); }
    return 0; }
  if(!strcmp(m,"fcheck")||!strcmp(m,"fcount")){ /* fcheck k file e : dissociated (k+1)-subset of S containing e? */
    int s[MAXN]; int n=read_set(argv[3],s); validate(s,n); int e=atoi(argv[4]); int mx=0,ine=0;
    for(int i=0;i<n;i++){ if(s[i]>mx) mx=s[i]; if(s[i]==e) ine=1; } if(!ine){fprintf(stderr,"e not in set\n");return 1;}
    int t[MAXN],nt=0; for(int i=0;i<n;i++) if(s[i]!=e) t[nt++]=s[i];
    setup(mx,K,0); set_A(t,nt); d0(Dst[0]); extend(Dst[0],e,Dst[1],wlo[1],whi[1]);
    if(!strcmp(m,"fcheck")){ wit[0]=e; int h=dfs_has(1,0);
      printf("n=%d max=%d k=%d forced e=%d : %s (nodes %lld)\n",n,mx,K,e,h?"HAS a dissociated (k+1)-subset containing e":"no dissociated (k+1)-subset contains e",nodes);
      if(h){printf("witness:"); for(int i=0;i<=K;i++) printf(" %d",wit[i]); printf("\n");} }
    else { memset(cnt,0,sizeof cnt); dfs_count(1,0); printf("n=%d max=%d forced e=%d counts of dissociated j-subsets containing e, j=2..%d:",n,mx,e,K+1); for(int j=2;j<=K+1;j++) printf(" %lld",cnt[j]); printf("\n"); }
    return 0; }
  if(!strcmp(m,"fallowed")){ /* fallowed k file x LO AW : window values z such that no dissociated (k+1)-subset of S u {x} u {z} contains both x and z */
    int s[MAXN]; int n=read_set(argv[3],s); validate(s,n); int x=atoi(argv[4]); LO=atoi(argv[5]); AWn=atoi(argv[6]);
    int mx=0; for(int i=0;i<n;i++){ if(s[i]>mx) mx=s[i]; if(s[i]==x){fprintf(stderr,"x in set\n");return 1;} } if(x>mx) mx=x; if(LO+64*AWn-1>mx) mx=LO+64*AWn-1;
    setup(mx,K,1); set_A(s,n); u64 al[8]; allowed(x,al);
    printf("x=%d F:",x); for(int b=0;b<64*AWn;b++) if((al[b>>6]>>(b&63))&1){ int z=LO+b; int in=0; for(int i=0;i<n;i++) if(s[i]==z) in=1; if(!in&&z!=x) printf(" %d",z);} printf("  (nodes %lld)\n",nodes); return 0; }
  if(!strcmp(m,"allowed")){ int s[MAXN]; int n=read_set(argv[3],s); validate(s,n); LO=atoi(argv[4]); AWn=atoi(argv[5]);
    int mx=0; for(int i=0;i<n;i++) if(s[i]>mx) mx=s[i]; if(LO+64*AWn-1>mx) mx=LO+64*AWn-1;
    setup(mx,K,1); set_A(s,n); u64 al[8]; allowed(0,al);
    printf("allowed in [%d,%d]:",LO,LO+64*AWn-1); for(int b=0;b<64*AWn;b++) if((al[b>>6]>>(b&63))&1){ int x=LO+b; int in=0; for(int i=0;i<n;i++) if(s[i]==x) in=1; if(!in) printf(" %d",x);} printf("  (nodes %lld)\n",nodes); return 0; }
  if(!strcmp(m,"extend")){ int s[MAXN]; int n=read_set(argv[3],s); validate(s,n); AWn=atoi(argv[4]);
    int mx=0; for(int i=0;i<n;i++) if(s[i]>mx) mx=s[i]; LO=mx+1; setup(LO+64*AWn-1,K,1);
    nb=n; memcpy(base,s,sizeof(int)*n); set_A(base,nb); u64 al[8]; allowed(0,al); bestE=-1; nE=0; edfs(al,0);
    printf("extend k=%d n=%d: bestE=%d size=%d E={",K,n,bestE,nb+bestE); for(int i=nb;i<bestN;i++) printf("%s%d",i>nb?",":"",bestSet[i]); printf("} edfs_nodes=%lld\n",edfs_nodes); return 0; }
  if(!strcmp(m,"profile")){ /* profile k file LO AW cap */
    int S[MAXN]; int n=read_set(argv[3],S); validate(S,n); LO=atoi(argv[4]); AWn=atoi(argv[5]); CAP=atoi(argv[6]);
    int mx=0; for(int i=0;i<n;i++) if(S[i]>mx) mx=S[i]; if(LO+64*AWn-1>mx) mx=LO+64*AWn-1; setup(mx,K,1);
    if(n>256){fprintf(stderr,"n>256\n");return 1;}
    set_A(S,n); for(int j=0;j<NA;j++) idxof[A[j]]=j;
    for(int v=0;v<AWn;v++) cmaskW[v]=~0ULL; for(int i=0;i<n;i++){int b=S[i]-LO; if(b>=0&&b<64*AWn) cmaskW[b>>6]&=~(1ULL<<(b&63));}
    for(int b=0;b<64*AWn;b++){ lst[b]=malloc(sizeof(msk)*(size_t)CAP); lcnt[b]=0; }
    d0(Dst[0]); dfs_prof(0,0);
    fprintf(stderr,"enumerated %lld dissociated %d-subsets\n",nodes,K);
    /* singles and pairs */
    static int sc1[256]; static int sc2[256][256]; int free0=0;
    for(int b=0;b<64*AWn;b++){ if(!((cmaskW[b>>6]>>(b&63))&1)) continue; int x=LO+b;
      if(lcnt[b]==0){ free0++; printf("x=%d free\n",x); continue; }
      int h1[256],nh1=0; for(int i=0;i<NA;i++) if(inm(&inter[b],i)){ h1[nh1++]=i; sc1[i]++; }
      printf("x=%d |Bad|=%lld single-hitters:",x,lcnt[b]); for(int i=0;i<nh1;i++) printf(" %d",A[h1[i]]);
      if(lcnt[b]<=CAP){ /* minimal pairs */
        static char pairok[256][256]; memset(pairok,0,sizeof pairok); int np=0;
        msk *L=lst[b]; long long nL=lcnt[b];
        for(int e=0;e<NA;e++){ if(!inm(&L[0],e)) continue; if(inm(&inter[b],e)) continue;
          msk I; int first=1; for(long long t=0;t<nL;t++){ if(inm(&L[t],e)) continue; if(first){I=L[t];first=0;} else for(int q=0;q<4;q++) I.m[q]&=L[t].m[q]; }
          if(first) continue;
          for(int f=0;f<NA;f++) if(inm(&I,f) && !inm(&inter[b],f)){ int a=e<f?e:f, c=e<f?f:e; if(!pairok[a][c]){pairok[a][c]=1; sc2[a][c]++; np++;} } }
        printf(" | minimal pairs: %d",np);
        int shown=0; for(int a=0;a<NA&&shown<12;a++) for(int c=a+1;c<NA&&shown<12;c++) if(pairok[a][c]){ printf(" {%d,%d}",A[a],A[c]); shown++; }
      } else printf(" | (list capped)");
      printf("\n"); }
    /* score pairs: allowed(S\{a,c}) = free + #x with a or c single hitter + #x with {a,c} minimal pair */
    printf("free=%d\n",free0);
    for(int i=0;i<NA;i++) if(sc1[i]) printf("single r=%d allows %d (+free %d) -> bound gain %d\n",A[i],sc1[i],free0,sc1[i]+free0-1);
    /* pairs: need per-x single sets to avoid double count: recompute */
    typedef struct{int a,c,val;} PR; static PR pr[70000]; int npr=0;
    for(int a=0;a<NA;a++) for(int c=a+1;c<NA;c++){
      int val=0; for(int b=0;b<64*AWn;b++){ if(!((cmaskW[b>>6]>>(b&63))&1)) continue; if(lcnt[b]==0) continue;
          if(inm(&inter[b],a)||inm(&inter[b],c)) val++; }
      val+=sc2[a][c]; if(val+free0-2>=1 && npr<70000){ pr[npr].a=a; pr[npr].c=c; pr[npr].val=val+free0; npr++; } }
    for(int i=0;i<npr;i++) for(int j=i+1;j<npr;j++) if(pr[j].val>pr[i].val){PR t=pr[i];pr[i]=pr[j];pr[j]=t;}
    for(int i=0;i<npr&&i<40;i++) printf("pair R={%d,%d} allowed=%d bound gain %d\n",A[pr[i].a],A[pr[i].c],pr[i].val,pr[i].val-2);
    return 0; }
  if(!strcmp(m,"improve")){ /* improve k file LO AW rmax rlo rhi [report] */
    int S[MAXN]; int n=read_set(argv[3],S); validate(S,n); LO=atoi(argv[4]); AWn=atoi(argv[5]); int rmax=atoi(argv[6]),rlo=atoi(argv[7]),rhi=atoi(argv[8]); int report=argc>9?atoi(argv[9]):-100;
    int mx=0; for(int i=0;i<n;i++) if(S[i]>mx) mx=S[i]; if(LO+64*AWn-1>mx) mx=LO+64*AWn-1; setup(mx,K,1);
    int cand[MAXN],nc=0; for(int i=0;i<n;i++) if(S[i]>=rlo&&S[i]<=rhi) cand[nc++]=S[i];
    int best=-100,idx[16];
    for(int r=0;r<=rmax;r++){ if(r>nc) break; for(int i=0;i<r;i++) idx[i]=i;
      while(1){ nb=0; for(int i=0;i<n;i++){ int inR=0; for(int t=0;t<r;t++) if(S[i]==cand[idx[t]]) inR=1; if(!inR) base[nb++]=S[i]; }
        set_A(base,nb); u64 al[8]; allowed(0,al);
        for(int i=0;i<nb;i++){ int b=base[i]-LO; if(b>=0&&b<64*AWn) al[b>>6]&=~(1ULL<<(b&63)); }
        bestE=-1; nE=0; edfs_nodes=0; edfs(al,0); int gain=bestE-r;
        if(gain>best||gain>=report){ if(gain>best) best=gain;
          printf("k=%d n=%d R={",K,n); for(int i=0;i<r;i++) printf("%s%d",i?",":"",cand[idx[i]]);
          int pc=0; for(int v=0;v<AWn;v++) pc+=__builtin_popcountll(al[v]);
          printf("} |allowed|=%d bestE=%d size=%d gain=%d E={",pc,bestE,nb+bestE,gain); for(int i=nb;i<bestN;i++) printf("%s%d",i>nb?",":"",bestSet[i]); printf("}\n"); fflush(stdout); }
        int i=r-1; while(i>=0&&idx[i]==nc-r+i) i--; if(i<0) break; idx[i]++; for(int j=i+1;j<r;j++) idx[j]=idx[j-1]+1; } }
    printf("done best gain %d\n",best); return 0; }
  if(!strcmp(m,"search")){
    int N=atoi(argv[3]),rmax=atoi(argv[4]),rlo=atoi(argv[5]),rhi=atoi(argv[6]); AWn=atoi(argv[7]); int report=argc>8?atoi(argv[8]):-100;
    LO=N+1; setup(N+64*AWn,K,1);
    int best=-100,idx[16];
    for(int r=0;r<=rmax;r++){ int mm=rhi-rlo+1; if(r>mm) break; for(int i=0;i<r;i++) idx[i]=i;
      while(1){ int inR[MAXN]={0}; for(int i=0;i<r;i++) inR[rlo+idx[i]]=1;
        nb=0; for(int v=1;v<=N;v++) if(!inR[v]) base[nb++]=v;
        set_A(base,nb); u64 al[8]; allowed(0,al); bestE=-1; nE=0; edfs(al,0);
        int gain=bestE-r;
        if(gain>best||gain>=report){ if(gain>best) best=gain;
          printf("k=%d N=%d R={",K,N); for(int i=0;i<r;i++) printf("%s%d",i?",":"",rlo+idx[i]);
          int pc=0; for(int v=0;v<AWn;v++) pc+=__builtin_popcountll(al[v]);
          printf("} |allowed|=%d bestE=%d size=%d gain=%d E={",pc,bestE,nb+bestE,gain); for(int i=nb;i<bestN;i++) printf("%s%d",i>nb?",":"",bestSet[i]); printf("}\n"); fflush(stdout); }
        int i=r-1; while(i>=0&&idx[i]==mm-r+i) i--; if(i<0) break; idx[i]++; for(int j=i+1;j<r;j++) idx[j]=idx[j-1]+1; } }
    printf("done best gain %d\n",best); return 0; }
  return 1;
}
