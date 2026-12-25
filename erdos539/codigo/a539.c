// a539.c -- exhaustive enumeration of realizable "quotient patterns" for Erdos #539.
// Program A (lane Z19).  Exact integer arithmetic only (no floating point).
//
// A pattern on m points is a matrix M[i][j] of labels (M[i][i]=0), label 0 = zero vector.
// Realizable iff there are distinct x_1..x_m in Z^d with (x_i-x_j)^+ = v_{M[i][j]}, v_0=0,
// v_a pairwise distinct.  Criterion (see write-up, Lemmas 2-4):
//   W = { c in Q^{labels>0} : c_{M[i][j]}-c_{M[j][i]} - (c_{M[i][0]}-c_{M[0][i]}) + (c_{M[j][0]}-c_{M[0][j]}) = 0 }
//   C = W cap R_{>=0};  rays = extreme rays of C (nonnegative circuits of W);
//   usable ray = support independent in graph G (edge {M[i][j],M[j][i]} for each pair, label 0 ignored);
//   realizable iff no pair has M[i][j]=M[j][i] and usable rays separate all labels:
//   every label a>0 has a usable ray with r_a>0, every two labels a!=b have a usable ray with r_a!=r_b.
//
// usage: a539 q nmax threads [outprefix]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>

#define MAXN 16
#define MAXQ 12
#define MAXV (MAXQ-1)
typedef long long ll;
typedef __int128 i128;

static int Q, NMAX, NTH, FTFROM=99;

static void die(const char*s){ fprintf(stderr,"FATAL: %s\n",s); exit(2); }
static inline ll mulc(ll a, ll b){ ll r; if(__builtin_mul_overflow(a,b,&r)) die("overflow mul"); return r; }
static inline ll subc(ll a, ll b){ ll r; if(__builtin_sub_overflow(a,b,&r)) die("overflow sub"); return r; }
static inline ll addc(ll a, ll b){ ll r; if(__builtin_add_overflow(a,b,&r)) die("overflow add"); return r; }
static inline ll gcdl(ll a, ll b){ if(a<0)a=-a; if(b<0)b=-b; while(b){ ll t=a%b; a=b; b=t; } return a; }

// ---------------- linear system in RREF (integer primitive rows) ----------------
typedef struct {
  int nv;            // variables = labels 1..nv (index a-1)
  int rank;
  ll R[MAXV][MAXV];
  int pc[MAXV];
  signed char rowof[MAXV]; // -1 if free
} Lin;

static void lin_init(Lin*L){ memset(L,0,sizeof(*L)); for(int i=0;i<MAXV;i++) L->rowof[i]=-1; }
static void normrow(ll*v,int n){ ll g=0; for(int i=0;i<n;i++) g=gcdl(g,v[i]); if(g>1) for(int i=0;i<n;i++) v[i]/=g; }
// insert equation e (length nv); returns 1 if rank increased
static int lin_add(Lin*L, ll*e0){
  int n=L->nv; ll e[MAXV]; memcpy(e,e0,sizeof(ll)*n);
  for(int r=0;r<L->rank;r++){ int p=L->pc[r]; if(e[p]){ ll a=L->R[r][p], b=e[p];
      for(int c=0;c<n;c++) e[c]=subc(mulc(e[c],a),mulc(L->R[r][c],b)); normrow(e,n);} }
  int p=-1; for(int c=0;c<n;c++) if(e[c]){p=c;break;}
  if(p<0) return 0;
  if(e[p]<0) for(int c=0;c<n;c++) e[c]=-e[c];
  normrow(e,n);
  for(int r=0;r<L->rank;r++){ if(L->R[r][p]){ ll a=e[p], b=L->R[r][p];
      for(int c=0;c<n;c++) L->R[r][c]=subc(mulc(L->R[r][c],a),mulc(e[c],b)); normrow(L->R[r],n);} }
  int r=L->rank++; memcpy(L->R[r],e,sizeof(ll)*n); for(int c=n;c<MAXV;c++) L->R[r][c]=0;
  L->pc[r]=p; L->rowof[p]=r; return 1;
}
// linear separation: every variable not forced 0 and no two forced equal (on W)
static int lin_sep(const Lin*L){
  int n=L->nv; int F[MAXV],D=0; for(int c=0;c<n;c++) if(L->rowof[c]<0) F[D++]=c;
  for(int r=0;r<L->rank;r++){
    const ll*u=L->R[r]; int nz=0,last=-1; for(int d=0;d<D;d++) if(u[F[d]]){nz++;last=d;}
    if(!nz) return 0;                       // forced zero
    if(nz==1 && u[F[last]]==-u[L->pc[r]]) return 0; // equals free var F[last]
    for(int s=0;s<r;s++){ const ll*v=L->R[s]; ll pr=u[L->pc[r]], ps=v[L->pc[s]]; int eq=1;
      for(int d=0;d<D;d++) if(mulc(u[F[d]],ps)!=mulc(v[F[d]],pr)){eq=0;break;}
      if(eq) return 0; }
  }
  return 1;
}

// determinant of k x k (k<=MAXV) via Bareiss in int128
static ll det128(i128 A[MAXV][MAXV], int k){
  if(k==0) return 1;
  i128 M[MAXV][MAXV]; memcpy(M,A,sizeof(M)); int sign=1; i128 prev=1;
  for(int i=0;i<k-1;i++){
    if(M[i][i]==0){ int s=-1; for(int t=i+1;t<k;t++) if(M[t][i]!=0){s=t;break;}
      if(s<0) return 0; for(int c=0;c<k;c++){ i128 t=M[i][c]; M[i][c]=M[s][c]; M[s][c]=t; } sign=-sign; }
    for(int r=i+1;r<k;r++){ for(int c=i+1;c<k;c++){ M[r][c]=(M[r][c]*M[i][i]-M[r][i]*M[i][c])/prev;
        if(M[r][c]>((i128)1<<100)||M[r][c]<-((i128)1<<100)) die("overflow bareiss"); }
      M[r][i]=0; }
    prev=M[i][i];
  }
  i128 d=M[k-1][k-1]*sign; if(d>((i128)1<<62)||d<-((i128)1<<62)) die("overflow det");
  return (ll)d;
}

// ---------------- full realizability test ----------------
// adj[a] bitmask over variables (a = label-1)
#define MAXRAYS 512
static int full_test(const Lin*L, const uint32_t*adj){
  int n=L->nv; if(n==0) return 1;
  int F[MAXV],D=0; for(int c=0;c<n;c++) if(L->rowof[c]<0) F[D++]=c;
  if(D==0) return 0;
  ll P=1; for(int r=0;r<L->rank;r++){ ll p=L->R[r][L->pc[r]]; P=mulc(P/gcdl(P,p),p); }
  ll K[MAXV][MAXV]; memset(K,0,sizeof(K));
  for(int d=0;d<D;d++){ K[F[d]][d]=P; for(int r=0;r<L->rank;r++){ ll p=L->R[r][L->pc[r]]; K[L->pc[r]][d]=mulc(-L->R[r][F[d]],P/p);} }
  static __thread ll rays[MAXRAYS][MAXV]; static __thread uint32_t rsup[MAXRAYS]; int nr=0;
  // enumerate subsets of rows of size D-1
  int T[MAXV]; int k=D-1;
  // iterate combinations
  for(int i=0;i<k;i++) T[i]=i;
  while(1){
    // z_c = (-1)^c det(K[T][all cols except c])
    ll z[MAXV];
    for(int c=0;c<D;c++){ i128 A[MAXV][MAXV]; for(int i=0;i<k;i++){ int cc=0; for(int d=0;d<D;d++) if(d!=c) A[i][cc++]=K[T[i]][d]; }
      ll dt=det128(A,k); z[c]=(c&1)?-dt:dt; }
    int nzz=0; for(int c=0;c<D;c++) if(z[c]) nzz=1;
    if(nzz){
      ll w[MAXV]; int pos=0,neg=0;
      for(int a=0;a<n;a++){ i128 s=0; for(int d=0;d<D;d++) s+=(i128)K[a][d]*z[d];
        if(s>((i128)1<<62)||s<-((i128)1<<62)) die("overflow w"); w[a]=(ll)s; if(w[a]>0)pos=1; if(w[a]<0)neg=1; }
      if(!(pos&&neg) && (pos||neg)){
        if(neg) for(int a=0;a<n;a++) w[a]=-w[a];
        normrow(w,n); uint32_t sm=0; for(int a=0;a<n;a++) if(w[a]) sm|=1u<<a;
        int dup=0; for(int t=0;t<nr;t++) if(rsup[t]==sm){ dup=1; break; } // a circuit is determined by its support
        if(!dup){ if(nr>=MAXRAYS) die("too many rays"); memcpy(rays[nr],w,sizeof(ll)*n); rsup[nr]=sm; nr++; }
      }
    }
    // next combination
    if(k==0) break;
    int i=k-1; while(i>=0 && T[i]==n-k+i) i--; if(i<0) break; T[i]++; for(int j=i+1;j<k;j++) T[j]=T[j-1]+1;
  }
  // usable rays
  uint32_t pos=0; int ur[MAXRAYS],nu=0;
  for(int t=0;t<nr;t++){ uint32_t sm=rsup[t]; int ok=1; for(int a=0;a<n&&ok;a++) if((sm>>a&1) && (adj[a]&sm)) ok=0;
    if(ok){ ur[nu++]=t; pos|=sm; } }
  if(pos!=((n==32)?0xffffffffu:((1u<<n)-1))) return 0;
  for(int a=0;a<n;a++) for(int b=a+1;b<n;b++){ int sep=0; for(int u=0;u<nu;u++){ ll*w=rays[ur[u]]; if(w[a]!=w[b]){sep=1;break;} } if(!sep) return 0; }
  return 1;
}

// build equations for a complete pattern
static inline void eqv(ll*e,int lab,int s){ if(lab) e[lab-1]+=s; }
static void build(const unsigned char M[MAXN][MAXN], int m, Lin*L, uint32_t*adj, int*nlab, int*bad){
  int mx=0; for(int i=0;i<m;i++) for(int j=0;j<m;j++) if(M[i][j]>mx) mx=M[i][j];
  lin_init(L); L->nv=mx; *nlab=mx+1; memset(adj,0,sizeof(uint32_t)*MAXV); *bad=0;
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++){ int a=M[i][j],b=M[j][i]; if(a==b) *bad=1; if(a&&b){ adj[a-1]|=1u<<(b-1); adj[b-1]|=1u<<(a-1);} }
  for(int i=1;i<m;i++) for(int j=i+1;j<m;j++){ ll e[MAXV]={0};
    eqv(e,M[i][j],1); eqv(e,M[j][i],-1); eqv(e,M[i][0],-1); eqv(e,M[0][i],1); eqv(e,M[j][0],1); eqv(e,M[0][j],-1);
    lin_add(L,e); }
}
static int realizable(const unsigned char M[MAXN][MAXN], int m){
  Lin L; uint32_t adj[MAXV]; int nl,bad; build(M,m,&L,adj,&nl,&bad); if(bad) return 0; return full_test(&L,adj);
}

// ---------------- triple table ----------------
static volatile signed char TRI[117649]; // 7^6 ; 0 unknown, 1 ok, 2 bad
static int tri_ok(int t0,int t1,int t2,int t3,int t4,int t5){
  int t[6]={t0,t1,t2,t3,t4,t5}; int map[MAXQ+2]; for(int i=0;i<MAXQ+2;i++) map[i]=-1; map[0]=0; int nx=1, code=0, pw=1;
  for(int i=0;i<6;i++){ if(map[t[i]]<0) map[t[i]]=nx++; code+=map[t[i]]*pw; pw*=7; }
  int v=TRI[code]; if(v) return v==1;
  unsigned char M[MAXN][MAXN]; memset(M,0,sizeof(M));
  M[0][1]=map[t0]; M[1][0]=map[t1]; M[2][0]=map[t2]; M[0][2]=map[t3]; M[2][1]=map[t4]; M[1][2]=map[t5];
  int ok=realizable(M,3); TRI[code]=ok?1:2; return ok;
}

// ---------------- canonical form ----------------
// string: for m=1..k-1, t=0..m-1: M[p_m][p_t], M[p_t][p_m], labels renamed by first appearance (0 fixed)
typedef struct { unsigned char perm[MAXN]; unsigned char map[MAXQ+1]; unsigned char nx; uint32_t used; } CState;
#define MAXCS 200000
static void canon1(const unsigned char M[MAXN][MAXN], int k, unsigned char*out){
  // invariants
  int freq[MAXQ+1]={0}; for(int i=0;i<k;i++) for(int j=0;j<k;j++) if(i!=j) freq[M[i][j]]++;
  uint64_t inv[MAXN];
  for(int i=0;i<k;i++){ uint32_t pr[MAXN]; int c=0; for(int j=0;j<k;j++) if(j!=i){ int a=M[i][j],b=M[j][i];
      int sa=a?freq[a]+1:0, sb=b?freq[b]+1:0; pr[c++]=(uint32_t)(sa*1024+sb);}
    // sort
    for(int x=1;x<c;x++){ uint32_t v=pr[x]; int y=x-1; while(y>=0&&pr[y]>v){pr[y+1]=pr[y];y--;} pr[y+1]=v; }
    uint64_t h=1469598103934665603ULL; for(int x=0;x<c;x++){ h^=pr[x]; h*=1099511628211ULL; h^=h>>29; } inv[i]=h; }
  // cell order: sort points by inv
  int ord[MAXN]; for(int i=0;i<k;i++) ord[i]=i;
  for(int x=1;x<k;x++){ int v=ord[x]; int y=x-1; while(y>=0&&inv[ord[y]]>inv[v]){ord[y+1]=ord[y];y--;} ord[y+1]=v; }
  // cell id for depth m: cellstart
  int cellOfDepth[MAXN]; uint32_t cellmask[MAXN]; int cid=-1;
  for(int x=0;x<k;x++){ if(x==0||inv[ord[x]]!=inv[ord[x-1]]){ cid++; cellmask[cid]=0; } cellmask[cid]|=1u<<ord[x]; cellOfDepth[x]=cid; }
  static __thread CState *A=NULL,*B=NULL; static __thread size_t capA=0,capB=0;
  if(!A){ capA=capB=MAXCS; A=malloc(sizeof(CState)*capA); B=malloc(sizeof(CState)*capB); if(!A||!B) die("oom canon"); }
  int na=0;
  // depth 0
  { uint32_t cm=cellmask[cellOfDepth[0]]; for(int p=0;p<k;p++) if(cm>>p&1){ CState s; memset(&s,0,sizeof(s)); s.perm[0]=p; s.used=1u<<p; s.nx=1; s.map[0]=0; for(int z=1;z<=MAXQ;z++) s.map[z]=255; A[na++]=s; } }
  int pos=0; // output position (symbols)
  unsigned char best[2*MAXN], seg[2*MAXN];
  for(int m=1;m<k;m++){
    uint32_t cm=cellmask[cellOfDepth[m]]; int nb=0; int L=2*m; int have=0;
    for(int s=0;s<na;s++){ CState*S=&A[s];
      for(int p=0;p<k;p++) if((cm>>p&1) && !(S->used>>p&1)){
        unsigned char mp[MAXQ+1]; memcpy(mp,S->map,sizeof(mp)); int nx=S->nx; int cmp=0; // compare on the fly
        for(int t=0;t<m;t++){ int q0=S->perm[t]; int l1=M[p][q0], l2=M[q0][p];
          if(mp[l1]==255) mp[l1]=nx++; seg[2*t]=mp[l1]; if(mp[l2]==255) mp[l2]=nx++; seg[2*t+1]=mp[l2];
          if(have && cmp==0){ if(seg[2*t]<best[2*t]) cmp=-1; else if(seg[2*t]>best[2*t]) cmp=1;
            if(cmp==0){ if(seg[2*t+1]<best[2*t+1]) cmp=-1; else if(seg[2*t+1]>best[2*t+1]) cmp=1; } }
          if(cmp==1) break; }
        if(have && cmp==1) continue;
        if(!have || cmp==-1){ memcpy(best,seg,L); have=1; nb=0; }
        if((size_t)nb>=capB){ capB*=2; B=realloc(B,sizeof(CState)*capB); if(!B) die("oom canon grow"); }
        CState*T=&B[nb++]; *T=*S; T->perm[m]=p; T->used|=1u<<p; memcpy(T->map,mp,sizeof(mp)); T->nx=nx;
      }
    }
    for(int t=0;t<L;t++) out[pos++]=best[t];
    CState*tmp=A;A=B;B=tmp; size_t tc=capA;capA=capB;capB=tc; na=nb;
  }
}
static int keylen(int k){ return (k*(k-1)+1)/2; }
static void pack(const unsigned char*sym,int ns,unsigned char*key){ int kl=(ns+1)/2; memset(key,0,kl); for(int i=0;i<ns;i++) key[i>>1]|=(sym[i]&15)<<((i&1)*4); }
static void unpack(const unsigned char*key,int k,unsigned char M[MAXN][MAXN]){
  memset(M,0,sizeof(unsigned char)*MAXN*MAXN); int pos=0;
  for(int m=1;m<k;m++) for(int t=0;t<m;t++){ M[m][t]=(key[pos>>1]>>((pos&1)*4))&15; pos++; M[t][m]=(key[pos>>1]>>((pos&1)*4))&15; pos++; }
}
// canonical key mod transpose; returns selfdual flag
static int canon_key(const unsigned char M[MAXN][MAXN], int k, unsigned char*key){
  unsigned char s1[MAXN*MAXN], s2[MAXN*MAXN]; unsigned char MT[MAXN][MAXN];
  for(int i=0;i<k;i++) for(int j=0;j<k;j++) MT[i][j]=M[j][i];
  canon1(M,k,s1); canon1(MT,k,s2); int ns=k*(k-1); int c=memcmp(s1,s2,ns);
  pack(c<=0?s1:s2,ns,key); return c==0;
}

// ---------------- hash set of keys ----------------
typedef struct { int kl; size_t cap, n; unsigned char*keys; unsigned char*flag; uint32_t*tab; size_t tcap; } KSet;
static uint64_t hkey(const unsigned char*k,int kl){ uint64_t h=1469598103934665603ULL; for(int i=0;i<kl;i++){ h^=k[i]; h*=1099511628211ULL;} h^=h>>31; return h; }
static void ks_init(KSet*S,int kl){ S->kl=kl; S->cap=1024; S->n=0; S->keys=malloc(S->cap*kl); S->flag=malloc(S->cap); S->tcap=4096; S->tab=malloc(sizeof(uint32_t)*S->tcap); memset(S->tab,0xff,sizeof(uint32_t)*S->tcap); }
static void ks_rehash(KSet*S){ S->tcap*=2; free(S->tab); S->tab=malloc(sizeof(uint32_t)*S->tcap); memset(S->tab,0xff,sizeof(uint32_t)*S->tcap);
  for(size_t i=0;i<S->n;i++){ uint64_t h=hkey(S->keys+i*S->kl,S->kl)&(S->tcap-1); while(S->tab[h]!=0xffffffffu) h=(h+1)&(S->tcap-1); S->tab[h]=(uint32_t)i; } }
static int ks_insert(KSet*S,const unsigned char*key,int flag){
  if(2*(S->n+1)>S->tcap) ks_rehash(S);
  uint64_t h=hkey(key,S->kl)&(S->tcap-1);
  while(S->tab[h]!=0xffffffffu){ if(!memcmp(S->keys+(size_t)S->tab[h]*S->kl,key,S->kl)) return 0; h=(h+1)&(S->tcap-1); }
  if(S->n==S->cap){ S->cap*=2; S->keys=realloc(S->keys,S->cap*S->kl); S->flag=realloc(S->flag,S->cap); if(!S->keys||!S->flag) die("oom"); }
  memcpy(S->keys+S->n*S->kl,key,S->kl); S->flag[S->n]=flag; S->tab[h]=(uint32_t)S->n; S->n++; return 1;
}

// ---------------- extension DFS ----------------
typedef struct { KSet out; long long leaves, nodes, fulltests; } TCtx;
static int K_; // current size of base patterns
typedef struct { unsigned char M[MAXN][MAXN]; int k; } Base;

static void dfs(TCtx*C, Base*B, int i, Lin*L, uint32_t*adj, int nlab, unsigned char*ra, unsigned char*rb){
  int k=B->k; C->nodes++;
  if(i==k){
    C->fulltests++;
    if(!full_test(L,adj)) return;
    unsigned char M2[MAXN][MAXN]; memcpy(M2,B->M,sizeof(M2));
    for(int t=0;t<k;t++){ M2[k][t]=ra[t]; M2[t][k]=rb[t]; }
    unsigned char key[128]; int self=canon_key(M2,k+1,key);
    C->leaves++; ks_insert(&C->out,key,self);
    return;
  }
  for(int a=0;a<=nlab && a<Q;a++) for(int b=0;b<=nlab+(a==nlab) && b<Q;b++){
    if(a==b) continue;
    if(b==nlab+1 && a!=nlab) continue;
    int nl2=nlab; if(a==nl2) nl2++; if(b==nl2) nl2++;
    if(nl2>Q) continue;
    // triple checks
    int ok=1;
    for(int j=0;j<i&&ok;j++) if(!tri_ok(B->M[j][i],B->M[i][j],ra[j],rb[j],a,b)) ok=0;
    if(!ok) continue;
    Lin L2=*L; uint32_t adj2[MAXV]; memcpy(adj2,adj,sizeof(adj2));
    L2.nv=nl2-1;
    if(a&&b){ adj2[a-1]|=1u<<(b-1); adj2[b-1]|=1u<<(a-1); }
    if(i>=1){ ll e[MAXV]={0}; eqv(e,a,1); eqv(e,b,-1); eqv(e,ra[0],-1); eqv(e,rb[0],1); eqv(e,B->M[i][0],1); eqv(e,B->M[0][i],-1);
      lin_add(&L2,e); }
    if(!lin_sep(&L2)) continue;
    if(i+1<k && i>=FTFROM){ C->fulltests++; if(!full_test(&L2,adj2)) continue; }
    ra[i]=a; rb[i]=b;
    dfs(C,B,i+1,&L2,adj2,nl2,ra,rb);
  }
}

// ---------------- driver ----------------
static KSet cur; static int curk; static volatile long nextIdx; static pthread_mutex_t mu=PTHREAD_MUTEX_INITIALIZER;
static TCtx ctx[64];
static void* worker(void*arg){
  TCtx*C=(TCtx*)arg; ks_init(&C->out,keylen(curk+1)); C->leaves=C->nodes=C->fulltests=0;
  while(1){ long i; pthread_mutex_lock(&mu); i=nextIdx++; pthread_mutex_unlock(&mu); if(i>=(long)cur.n) break;
    Base B; B.k=curk; unpack(cur.keys+(size_t)i*cur.kl,curk,B.M);
    Lin L; uint32_t adj[MAXV]; int nl,bad; build(B.M,curk,&L,adj,&nl,&bad);
    unsigned char ra[MAXN],rb[MAXN];
    dfs(C,&B,0,&L,adj,nl,ra,rb);
  }
  return NULL;
}
static int nlabels_of_key(const unsigned char*key,int k){ unsigned char M[MAXN][MAXN]; unpack(key,k,M); int mx=0; for(int i=0;i<k;i++) for(int j=0;j<k;j++) if(M[i][j]>mx) mx=M[i][j]; return mx+1; }

#ifndef NO_MAIN
int main(int argc,char**argv){
  if(argc<4){ fprintf(stderr,"usage: q nmax threads [outprefix]\n"); return 1; }
  Q=atoi(argv[1]); NMAX=atoi(argv[2]); NTH=atoi(argv[3]); const char*pre=argc>4?argv[4]:NULL;
  if(Q>MAXQ||NMAX>MAXN) die("limits");
  if(getenv("FTFROM")) FTFROM=atoi(getenv("FTFROM"));
  struct timespec t0; clock_gettime(CLOCK_MONOTONIC,&t0);
  // level 1: single point
  int k0=1;
  if(argc>6){ k0=atoi(argv[5]); curk=k0; ks_init(&cur,keylen(k0)); FILE*f=fopen(argv[6],"rb"); if(!f) die("resume file");
    unsigned char key[128]; while(fread(key,1,keylen(k0),f)==(size_t)keylen(k0)) ks_insert(&cur,key,0); fclose(f);
    printf("q=%d resume from n=%d with %zu patterns (mod T)\n",Q,k0,cur.n); fflush(stdout); }
  else { curk=1; ks_init(&cur,1); { unsigned char key[1]={0}; ks_insert(&cur,key,1); }
  printf("q=%d n=1 types=1 modT=1\n",Q); fflush(stdout); }
  for(int k=k0;k<NMAX;k++){
    nextIdx=0; pthread_t th[64];
    for(int t=0;t<NTH;t++) pthread_create(&th[t],NULL,worker,&ctx[t]);
    for(int t=0;t<NTH;t++) pthread_join(th[t],NULL);
    KSet nxt; ks_init(&nxt,keylen(k+1)); long long leaves=0,nodes=0,ft=0;
    for(int t=0;t<NTH;t++){ for(size_t i=0;i<ctx[t].out.n;i++) ks_insert(&nxt,ctx[t].out.keys+i*ctx[t].out.kl,ctx[t].out.flag[i]);
      leaves+=ctx[t].leaves; nodes+=ctx[t].nodes; ft+=ctx[t].fulltests; free(ctx[t].out.keys); free(ctx[t].out.flag); free(ctx[t].out.tab); }
    long long types=0; long long bylab[MAXQ+2]={0}, bylabT[MAXQ+2]={0};
    for(size_t i=0;i<nxt.n;i++){ int nl=nlabels_of_key(nxt.keys+i*nxt.kl,k+1); int c=nxt.flag[i]?1:2; types+=c; bylab[nl]+=c; bylabT[nl]++; }
    struct timespec t1; clock_gettime(CLOCK_MONOTONIC,&t1); double el=(t1.tv_sec-t0.tv_sec)+1e-9*(t1.tv_nsec-t0.tv_nsec);
    printf("q=%d n=%d types=%lld modT=%zu bylabels:",Q,k+1,types,nxt.n);
    for(int l=1;l<=Q;l++) if(bylab[l]) printf(" %d:%lld/%lld",l,bylab[l],bylabT[l]);
    printf("  [nodes=%lld fulltests=%lld leaves=%lld t=%.1fs]\n",nodes,ft,leaves,el); fflush(stdout);
    if(pre){ char fn[512]; snprintf(fn,sizeof fn,"%s_q%d_n%d.bin",pre,Q,k+1); FILE*f=fopen(fn,"wb"); fwrite(nxt.keys,nxt.kl,nxt.n,f); fclose(f); }
    free(cur.keys); free(cur.flag); free(cur.tab); cur=nxt; curk=k+1;
    if(cur.n==0) break;
  }
  return 0;
}
#endif
