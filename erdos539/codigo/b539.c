// b539.c -- second, separately structured enumerator for Erdos #539 quotient patterns (lane Z19).
// Differences from a539.c: unknowns are potentials f and label values c together; f is eliminated
// by Gaussian elimination; extreme rays of {c>=0 : E c = 0} by the double-description method
// (all pairs + minimal-support filter); no triple table, no linear pre-check: the full criterion is
// applied at every node; new pairs assigned from the LAST old point to the first; patterns are
// stored without the transpose reduction; canonical form uses another reading order and invariant;
// dedup by sorting.  Exact integer arithmetic with overflow traps.
// usage: b539 q nmax threads [dumpprefix]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>

#define MN 16
#define MQ 12
typedef long long ll;
static int Q, NMAX, NTH;
static void fatal(const char*s){ fprintf(stderr,"FATAL %s\n",s); exit(3); }
static ll mul(ll a,ll b){ ll r; if(__builtin_mul_overflow(a,b,&r)) fatal("mul"); return r; }
static ll sub(ll a,ll b){ ll r; if(__builtin_sub_overflow(a,b,&r)) fatal("sub"); return r; }
static ll gabs(ll a){ return a<0?-a:a; }
static ll g2(ll a,ll b){ a=gabs(a); b=gabs(b); while(b){ ll t=a%b; a=b; b=t;} return a; }
static void prim(ll*v,int n){ ll g=0; for(int i=0;i<n;i++) g=g2(g,v[i]); if(g>1) for(int i=0;i<n;i++) v[i]/=g; }

// A (partial) pattern: lab[i][j] for i!=j, 255 = unassigned; m points; labels 0..r-1.
typedef struct { unsigned char lab[MN][MN]; int m; int r; } Pat;

// ---- criterion ----
// variables: f_1..f_{m-1} (f_0 = 0) then c_1..c_{r-1}.  Equation per assigned unordered pair {i,j}
// (both directions assigned): f_i - f_j - c_{L(i,j)} + c_{L(j,i)} = 0.
#define MAXE 160
#define MAXVAR (MN+MQ)
#define MAXG 4096
static __thread ll Gs[2][MAXG][MQ];
static int realizable(const Pat*P){
  int m=P->m, r=P->r, nv=r-1, nf=m-1, NV=nf+nv;
  // loops / coincident points
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++){ int a=P->lab[i][j], b=P->lab[j][i]; if(a==255||b==255) continue; if(a==b) return 0; }
  if(nv==0) return 1;
  ll E[MAXE][MAXVAR]; int ne=0;
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++){ int a=P->lab[i][j], b=P->lab[j][i]; if(a==255||b==255) continue;
    if(ne>=MAXE) fatal("MAXE"); ll*e=E[ne++]; memset(e,0,sizeof(ll)*MAXVAR);
    if(i>0) e[i-1]+=1; if(j>0) e[j-1]-=1; if(a) e[nf+a-1]-=1; if(b) e[nf+b-1]+=1; }
  // eliminate f columns (Gaussian, integer): bring to echelon on first nf columns
  int row=0;
  for(int col=0;col<nf && row<ne;col++){
    int piv=-1; for(int t=row;t<ne;t++) if(E[t][col]){ piv=t; break; }
    if(piv<0) continue;
    if(piv!=row) for(int c=0;c<NV;c++){ ll x=E[row][c]; E[row][c]=E[piv][c]; E[piv][c]=x; }
    for(int t=0;t<ne;t++) if(t!=row && E[t][col]){ ll a=E[row][col], b=E[t][col];
      for(int c=0;c<NV;c++) E[t][c]=sub(mul(E[t][c],a),mul(E[row][c],b)); prim(E[t],NV); }
    row++;
  }
  // rows >= row have zero f-part: these are the equations on c
  int nce=0; ll CE[MAXE][MQ];
  for(int t=row;t<ne;t++){ int nz=0; for(int c=0;c<nf;c++) if(E[t][c]) nz=1; if(nz) fatal("elim");
    int any=0; for(int c=0;c<nv;c++){ CE[nce][c]=E[t][nf+c]; if(CE[nce][c]) any=1; } if(any) nce++; }
  // double description: start with unit vectors
  int cur=0, ng=0;
  for(int a=0;a<nv;a++){ memset(Gs[cur][ng],0,sizeof(ll)*MQ); Gs[cur][ng][a]=1; ng++; }
  for(int t=0;t<nce;t++){
    ll*eq=CE[t]; int nn=0; int nx=1-cur;
    ll dot[MAXG]; for(int g=0;g<ng;g++){ ll s=0; for(int a=0;a<nv;a++) if(Gs[cur][g][a]) s+=mul(eq[a],Gs[cur][g][a]); dot[g]=s; }
    for(int g=0;g<ng;g++) if(dot[g]==0){ if(nn>=MAXG) fatal("MAXG"); memcpy(Gs[nx][nn++],Gs[cur][g],sizeof(ll)*MQ); }
    for(int p=0;p<ng;p++) if(dot[p]>0) for(int q=0;q<ng;q++) if(dot[q]<0){
      if(nn>=MAXG) fatal("MAXG"); ll*w=Gs[nx][nn];
      for(int a=0;a<nv;a++) w[a]=sub(mul(dot[p],Gs[cur][q][a]),mul(dot[q],Gs[cur][p][a]));
      for(int a=nv;a<MQ;a++) w[a]=0; prim(w,nv); nn++; }
    // minimal-support filter
    uint32_t sp[MAXG]; for(int g=0;g<nn;g++){ uint32_t s=0; for(int a=0;a<nv;a++) if(Gs[nx][g][a]) s|=1u<<a; sp[g]=s; }
    int keep=0;
    for(int g=0;g<nn;g++){ int red=0; for(int h=0;h<nn&&!red;h++){ if(h==g) continue;
        if((sp[h]&sp[g])==sp[h] && sp[h]!=sp[g]) red=1;          // strictly smaller support
        else if(sp[h]==sp[g] && h<g) red=1; }                     // same support: keep first
      if(!red){ if(keep!=g) memcpy(Gs[nx][keep],Gs[nx][g],sizeof(ll)*MQ); sp[keep]=sp[g]; keep++; } }
    ng=keep; cur=nx;
    if(ng==0) break;
  }
  // independence graph on labels from assigned pairs
  uint32_t adj[MQ]={0};
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++){ int a=P->lab[i][j], b=P->lab[j][i]; if(a==255||b==255||!a||!b) continue;
    adj[a-1]|=1u<<(b-1); adj[b-1]|=1u<<(a-1); }
  int use[MAXG],nu=0; uint32_t cover=0;
  for(int g=0;g<ng;g++){ uint32_t s=0; for(int a=0;a<nv;a++) if(Gs[cur][g][a]) s|=1u<<a; int ok=1;
    for(int a=0;a<nv;a++) if((s>>a&1)&&(adj[a]&s)) ok=0; if(ok){ use[nu++]=g; cover|=s; } }
  if(cover!=(1u<<nv)-1) return 0;
  for(int a=0;a<nv;a++) for(int b=a+1;b<nv;b++){ int ok=0; for(int u=0;u<nu&&!ok;u++) if(Gs[cur][use[u]][a]!=Gs[cur][use[u]][b]) ok=1; if(!ok) return 0; }
  return 1;
}

// ---- canonical form B: reading order (t<m): L(p_t,p_m), L(p_m,p_t); invariant: zero-counts and distinct-label counts
typedef struct { unsigned char p[MN]; unsigned char mp[MQ+1]; unsigned char nx; uint32_t used; } St;
#define MAXST 300000
static void canonB(const Pat*P, unsigned char*out){
  int k=P->m; ll inv[MN];
  for(int i=0;i<k;i++){ int z1=0,z2=0; uint32_t rs=0,cs=0; for(int j=0;j<k;j++) if(j!=i){ if(!P->lab[i][j]) z1++; if(!P->lab[j][i]) z2++; rs|=1u<<P->lab[i][j]; cs|=1u<<P->lab[j][i]; }
    inv[i]=((ll)z1<<24)|((ll)z2<<16)|((ll)__builtin_popcount(rs)<<8)|__builtin_popcount(cs); }
  int ord[MN]; for(int i=0;i<k;i++) ord[i]=i;
  for(int a=0;a<k;a++) for(int b=a+1;b<k;b++) if(inv[ord[b]]<inv[ord[a]]){ int t=ord[a]; ord[a]=ord[b]; ord[b]=t; }
  uint32_t cellAt[MN]; for(int d=0;d<k;d++){ uint32_t c=0; for(int x=0;x<k;x++) if(inv[ord[x]]==inv[ord[d]]) c|=1u<<ord[x]; cellAt[d]=c; }
  static __thread St*S0=NULL,*S1=NULL; static __thread size_t c0=0,c1=0; if(!S0){ c0=c1=MAXST; S0=malloc(sizeof(St)*c0); S1=malloc(sizeof(St)*c1); if(!S0||!S1) fatal("oom"); }
  int n0=0; for(int x=0;x<k;x++) if(cellAt[0]>>x&1){ St s; memset(&s,0,sizeof s); s.p[0]=x; s.used=1u<<x; memset(s.mp,255,sizeof s.mp); s.mp[0]=0; s.nx=1; S0[n0++]=s; }
  int pos=0; unsigned char best[2*MN], seg[2*MN];
  for(int m=1;m<k;m++){ int n1=0, have=0;
    for(int s=0;s<n0;s++) for(int x=0;x<k;x++){ if(!(cellAt[m]>>x&1) || (S0[s].used>>x&1)) continue;
      St T=S0[s]; T.p[m]=x; T.used|=1u<<x;
      for(int t=0;t<m;t++){ int y=T.p[t]; int l1=P->lab[y][x], l2=P->lab[x][y];
        if(T.mp[l1]==255) T.mp[l1]=T.nx++; seg[2*t]=T.mp[l1]; if(T.mp[l2]==255) T.mp[l2]=T.nx++; seg[2*t+1]=T.mp[l2]; }
      int c= have? memcmp(seg,best,2*m) : -1;
      if(c>0) continue;
      if(c<0){ memcpy(best,seg,2*m); have=1; n1=0; }
      if((size_t)n1>=c1){ c1*=2; S1=realloc(S1,sizeof(St)*c1); if(!S1) fatal("oom grow"); } S1[n1++]=T; }
    memcpy(out+pos,best,2*m); pos+=2*m; St*tt=S0; S0=S1; S1=tt; size_t cc=c0; c0=c1; c1=cc; n0=n1; }
}
static void fromKey(const unsigned char*sym,int k,Pat*P){ memset(P,0,sizeof *P); P->m=k; int pos=0, mx=0;
  for(int m=1;m<k;m++) for(int t=0;t<m;t++){ P->lab[t][m]=sym[pos++]; P->lab[m][t]=sym[pos++]; }
  for(int i=0;i<k;i++) for(int j=0;j<k;j++) if(P->lab[i][j]>mx) mx=P->lab[i][j]; P->r=mx+1; }

// ---- per-thread output vectors ----
typedef struct { unsigned char*buf; size_t n, cap; int kl; long long nodes, tests; char pad[64]; } Out;
static void out_add(Out*O,const unsigned char*k){ if(O->n==O->cap){ O->cap=O->cap?2*O->cap:4096; O->buf=realloc(O->buf,O->cap*O->kl); if(!O->buf) fatal("oom"); } memcpy(O->buf+O->n*O->kl,k,O->kl); O->n++; }

// memo of 3-point sub-pattern validity (necessary condition: sub-patterns of realizable patterns are realizable)
static volatile signed char T3[8*8*8*8*8*8];
static int triple_ok(int lij,int lji,int lyi,int liy,int lyj,int ljy){
  int v[6]={lij,lji,lyi,liy,lyj,ljy}; int mp[MQ+2]; for(int t=0;t<MQ+2;t++) mp[t]=-1; mp[0]=0; int nx=1, code=0;
  for(int t=0;t<6;t++){ if(mp[v[t]]<0) mp[v[t]]=nx++; code=code*8+mp[v[t]]; }
  int c=T3[code]; if(c) return c==1;
  Pat P; memset(&P,0,sizeof P); P.m=3; P.r=nx;
  P.lab[0][1]=mp[lij]; P.lab[1][0]=mp[lji]; P.lab[2][0]=mp[lyi]; P.lab[0][2]=mp[liy]; P.lab[2][1]=mp[lyj]; P.lab[1][2]=mp[ljy];
  int ok=realizable(&P); T3[code]=ok?1:2; return ok; }
static void extend(Out*O, Pat*P, int i){
  // P has m=k+1 points; new point index k = P->m-1; assign pairs (k,i),(i,k) for i = k-1 .. 0
  int k=P->m-1; O->nodes++;
  if(i<0){ unsigned char key[MN*MN]; canonB(P,key); out_add(O,key); return; }
  int r=P->r;
  for(int a=0;a<=r && a<Q;a++) for(int b=0;b<=r+1 && b<Q;b++){
    if(a==b) continue;
    int nr=r; int aa=a, bb=b;
    // new labels must be introduced in order: a new label is r, second new label r+1 (only if a==r)
    if(aa==r) nr=r+1;
    if(bb>=r){ if(bb!=nr) continue; nr=nr+1; }
    if(nr>Q) continue;
    int okt=1; for(int j=i+1;j<k&&okt;j++) if(!triple_ok(P->lab[i][j],P->lab[j][i],aa,bb,P->lab[k][j],P->lab[j][k])) okt=0;
    if(!okt) continue;
    P->lab[k][i]=aa; P->lab[i][k]=bb; int sr=P->r; P->r=nr;
    O->tests++;
    if(realizable(P)) extend(O,P,i-1);
    P->r=sr; P->lab[k][i]=255; P->lab[i][k]=255;
  }
}

static unsigned char*curKeys; static size_t curN; static int curK, curKL; static long nextI; static pthread_mutex_t mx=PTHREAD_MUTEX_INITIALIZER;
static Out outs[64];
static void* work(void*arg){ Out*O=(Out*)arg;
  while(1){ long i; pthread_mutex_lock(&mx); i=nextI++; pthread_mutex_unlock(&mx); if(i>=(long)curN) break;
    Pat P; fromKey(curKeys+(size_t)i*curKL,curK,&P);
    P.m=curK+1; for(int t=0;t<P.m;t++){ P.lab[curK][t]=255; P.lab[t][curK]=255; } P.lab[curK][curK]=0;
    extend(O,&P,curK-1); }
  return NULL; }
static int KL; static int cmpk(const void*a,const void*b){ return memcmp(a,b,KL); }

int main(int argc,char**argv){
  if(argc<4){ fprintf(stderr,"usage\n"); return 1; }
  Q=atoi(argv[1]); NMAX=atoi(argv[2]); NTH=atoi(argv[3]); const char*dump=argc>4?argv[4]:NULL;
  struct timespec t0; clock_gettime(CLOCK_MONOTONIC,&t0);
  curK=1; curKL=0; curN=1; curKeys=malloc(1);
  printf("B q=%d n=1 types=1\n",Q);
  for(int k=1;k<NMAX;k++){
    int kl=(k+1)*k; for(int t=0;t<NTH;t++){ memset(&outs[t],0,sizeof(Out)); outs[t].kl=kl; }
    nextI=0; pthread_t th[64]; for(int t=0;t<NTH;t++) pthread_create(&th[t],NULL,work,&outs[t]); for(int t=0;t<NTH;t++) pthread_join(th[t],NULL);
    size_t tot=0; long long nodes=0,tests=0; for(int t=0;t<NTH;t++){ tot+=outs[t].n; nodes+=outs[t].nodes; tests+=outs[t].tests; }
    unsigned char*all=malloc(tot*kl+1); size_t p=0; for(int t=0;t<NTH;t++){ memcpy(all+p*kl,outs[t].buf,outs[t].n*kl); p+=outs[t].n; free(outs[t].buf); }
    KL=kl; qsort(all,tot,kl,cmpk); size_t u=0; for(size_t i=0;i<tot;i++) if(u==0||memcmp(all+i*kl,all+(u-1)*kl,kl)){ if(u!=i) memcpy(all+u*kl,all+i*kl,kl); u++; }
    long long byl[MQ+2]={0}; for(size_t i=0;i<u;i++){ int mxl=0; for(int c=0;c<kl;c++) if(all[i*kl+c]>mxl) mxl=all[i*kl+c]; byl[mxl+1]++; }
    struct timespec t1; clock_gettime(CLOCK_MONOTONIC,&t1); double el=(t1.tv_sec-t0.tv_sec)+1e-9*(t1.tv_nsec-t0.tv_nsec);
    printf("B q=%d n=%d types=%zu bylabels:",Q,k+1,u); for(int l=1;l<=Q;l++) if(byl[l]) printf(" %d:%lld",l,byl[l]);
    printf("  [nodes=%lld tests=%lld raw=%zu t=%.1fs]\n",nodes,tests,tot,el); fflush(stdout);
    if(dump){ char fn[512]; snprintf(fn,sizeof fn,"%s_q%d_n%d.bin",dump,Q,k+1); FILE*f=fopen(fn,"wb"); fwrite(all,kl,u,f); fclose(f); }
    free(curKeys); curKeys=all; curN=u; curK=k+1; curKL=kl;
    if(u==0) break;
  }
  return 0;
}
