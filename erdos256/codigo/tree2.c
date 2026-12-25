// Lower bound for f(n)^2 (Erdos #256) by the torus-tree / moment method.
// Claim certified when it finishes with 0 bad lines: every primitive a in Z_{>0}^n has max_{|z|=1}|prod(1-z^{a_i})|^2 > r.
// Usage: tree n rnum rden Kmax
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef __int128 i128; typedef long long ll;
static int n; static ll RN,RD; static int KMAX;
#ifndef MAXN
#define MAXN 7
#endif
static ll binom[64][64];
static ll cj(int j,int m){ if(m<0)m=-m; if(m>j) return 0; ll v=binom[2*j][j+m]; return (m&1)?-v:v; }
static void die(const char*s){ fprintf(stderr,"FATAL %s\n",s); exit(2); }
static ll gcdll(ll a,ll b){ if(a<0)a=-a; if(b<0)b=-b; while(b){ll t=a%b;a=b;b=t;} return a; }
// ---------- determinant / adjugate (small d) in i128 via cofactor expansion ----------
static i128 det(i128 *A,int d){ // A d x d row-major
  if(d==1) return A[0];
  if(d==2) return A[0]*A[3]-A[1]*A[2];
  i128 s=0; i128 M[MAXN*MAXN];
  for(int c=0;c<d;c++){ if(A[c]==0) continue; int k=0; for(int i=1;i<d;i++) for(int j=0;j<d;j++) if(j!=c) M[k++]=A[i*d+j];
    i128 v=A[c]*det(M,d-1); s+= (c&1)? -v: v; }
  return s;
}
static void adj(i128 *A,int d,i128 *Ad){ // Ad = adjugate: Ad[j][i] = (-1)^{i+j} minor(i,j)
  if(d==1){ Ad[0]=1; return; }
  i128 M[MAXN*MAXN];
  for(int i=0;i<d;i++) for(int j=0;j<d;j++){ int k=0; for(int r=0;r<d;r++) if(r!=i) for(int c=0;c<d;c++) if(c!=j) M[k++]=A[r*d+c];
    i128 v=det(M,d-1); Ad[j*d+i]= ((i+j)&1)? -v: v; }
}
// ---------- nodes ----------
typedef struct { int d; int V[MAXN][MAXN]; } Node;   // n x d
typedef struct { Node *a; long n,cap; } NodeList;
static void push(NodeList*L,Node*x){ if(L->n==L->cap){ L->cap=L->cap?2*L->cap:1024; L->a=realloc(L->a,L->cap*sizeof(Node)); if(!L->a) die("oom"); } L->a[L->n++]=*x; }
// ---------- canonical form of the column lattice of V under signed coordinate permutations ----------
#define KEYLEN (1+MAXN+MAXN*(MAXN-1)/2)
typedef struct { ll k[KEYLEN]; } Key;
static int keylen;
static int uf[MAXN],par[MAXN];
static int findp(int x,int*p){ int q=0; while(uf[x]!=x){ q^=par[x]; x=uf[x]; } *p=q; return x; }
static void canon(Node*N,Key*out){
  int d=N->d; i128 G[MAXN*MAXN],Ad[MAXN*MAXN];
  for(int i=0;i<d;i++) for(int j=0;j<d;j++){ i128 s=0; for(int r=0;r<n;r++) s+=(i128)N->V[r][i]*N->V[r][j]; G[i*d+j]=s; }
  i128 D=det(G,d); adj(G,d,Ad); if(D<=0) die("det G<=0");
  i128 Q[MAXN][MAXN]; i128 W[MAXN][MAXN];
  for(int r=0;r<n;r++) for(int j=0;j<d;j++){ i128 s=0; for(int i=0;i<d;i++) s+=(i128)N->V[r][i]*Ad[i*d+j]; W[r][j]=s; }
  for(int r=0;r<n;r++) for(int c=r;c<n;c++){ i128 s=0; for(int j=0;j<d;j++) s+=W[r][j]*N->V[c][j]; Q[r][c]=Q[c][r]=s; }
  // reduce by gcd
  i128 g=D; for(int r=0;r<n;r++) for(int c=r;c<n;c++){ i128 a=Q[r][c]<0?-Q[r][c]:Q[r][c]; i128 b=g; while(b){i128 t=a%b;a=b;b=t;} g=a; }
  if(g<=0) die("g");
  D/=g; for(int r=0;r<n;r++) for(int c=0;c<n;c++) Q[r][c]/=g;
  const i128 LIM=((i128)1)<<62; if(D>LIM) die("key overflow");
  for(int r=0;r<n;r++) for(int c=0;c<n;c++) if(Q[r][c]>LIM||Q[r][c]<-LIM) die("key overflow");
  // sort coordinates by diag
  int ord[MAXN]; for(int i=0;i<n;i++) ord[i]=i;
  for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(Q[ord[j]][ord[j]]<Q[ord[i]][ord[i]]){int t=ord[i];ord[i]=ord[j];ord[j]=t;}
  // blocks of equal diag: enumerate all perms within blocks
  int blk[MAXN]; int nb=0; int bs[MAXN],bl[MAXN];
  for(int i=0;i<n;){ int j=i; while(j<n && Q[ord[j]][ord[j]]==Q[ord[i]][ord[i]]) j++; bs[nb]=i; bl[nb]=j-i; nb++; i=j; }
  (void)blk;
  Key best; int have=0; int perm[MAXN]; memcpy(perm,ord,sizeof(ord));
  // iterate over product of permutations of blocks using Heap-like lexicographic next_permutation per block
  int cur[MAXN]; for(int i=0;i<n;i++) cur[i]=i; // positions within ord
  while(1){
    for(int i=0;i<n;i++) perm[i]=ord[cur[i]];
    // build key
    Key k; int p=0; k.k[p++]=(ll)D; for(int i=0;i<n;i++) k.k[p++]=(ll)Q[perm[i]][perm[i]];
    for(int i=0;i<n;i++){uf[i]=i;par[i]=0;}
    int s[MAXN];
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ i128 v=Q[perm[i]][perm[j]]; if(v!=0){ int pi,pj; int ri=findp(i,&pi), rj=findp(j,&pj);
        if(ri!=rj){ // choose parity so that s_i s_j v <0 : s_i s_j = -sign(v); relative parity pi^pj^x = (v>0)
          int want = (v>0)?1:0; uf[rj]=ri; par[rj]=pi^pj^want; } } }
    for(int i=0;i<n;i++){ int pp; findp(i,&pp); s[i]=pp?-1:1; }
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) k.k[p++]=(ll)(Q[perm[i]][perm[j]]*s[i]*s[j]);
    if(!have || memcmp(&k,&best,0)==0){}
    if(!have){best=k;have=1;} else { for(int t=0;t<keylen;t++){ if(k.k[t]<best.k[t]){best=k;break;} if(k.k[t]>best.k[t]) break; } }
    // next permutation over blocks
    int b; for(b=nb-1;b>=0;b--){ int st=bs[b],L=bl[b]; if(L<2) continue;
      // next_permutation on cur[st..st+L-1]
      int i=st+L-2; while(i>=st && cur[i]>cur[i+1]) i--; if(i<st){ // reset block to sorted and carry
        for(int x=0;x<L;x++) cur[st+x]=st+x; continue; }
      int j=st+L-1; while(cur[j]<cur[i]) j--; int t=cur[i];cur[i]=cur[j];cur[j]=t;
      for(int x=i+1,y=st+L-1;x<y;x++,y--){t=cur[x];cur[x]=cur[y];cur[y]=t;}
      break; }
    if(b<0) break;
  }
  *out=best;
}
// ---------- hash set of keys ----------
typedef struct { Key *k; char *used; long cap,cnt; } KSet;
static uint64_t hkey(Key*k){ uint64_t h=1469598103934665603ULL; for(int i=0;i<keylen;i++){ h^=(uint64_t)k->k[i]; h*=1099511628211ULL; h^=h>>29; } return h; }
static void kinit(KSet*S,long cap){ S->cap=cap; S->cnt=0; S->k=malloc(cap*sizeof(Key)); S->used=calloc(cap,1); if(!S->k||!S->used) die("oom kset"); }
static int kinsert(KSet*S,Key*k){ // returns 1 if new
  if(2*S->cnt>S->cap) die("kset full");
  uint64_t h=hkey(k)%S->cap; while(S->used[h]){ if(memcmp(S->k[h].k,k->k,keylen*sizeof(ll))==0) return 0; h=(h+1)%S->cap; }
  S->used[h]=1; memcpy(S->k[h].k,k->k,keylen*sizeof(ll)); S->cnt++; return 1;
}
static void kfree(KSet*S){ free(S->k); free(S->used); }
// ---------- moments S_j = mean over T_V of F^j ----------
static i128 Sj(Node*N,int j){
  int d=N->d; if(j==0) return 1;
  { // overflow guard: |S_j| <= (2j+1)^(n-d) * C(2j,j)^n must stay below 2^126
    double b=pow(2*j+1,n-d)*pow((double)binom[2*j][j],n); if(b>8.0e37) die("Sj overflow risk: lower KMAX"); }
  // choose pivot rows with nonzero det
  int piv[MAXN]; i128 A[MAXN*MAXN],Ad[MAXN*MAXN]; i128 Dl=0;
  int idx[MAXN]; for(int i=0;i<d;i++) idx[i]=i;
  while(1){ for(int a=0;a<d;a++) for(int b=0;b<d;b++) A[a*d+b]=N->V[idx[a]][b]; Dl=det(A,d); if(Dl!=0) break;
    int i=d-1; while(i>=0 && idx[i]==n-d+i) i--; if(i<0) die("no pivot"); idx[i]++; for(int t=i+1;t<d;t++) idx[t]=idx[t-1]+1; }
  memcpy(piv,idx,sizeof(int)*d); adj(A,d,Ad);
  int isp[MAXN]={0}; for(int i=0;i<d;i++) isp[piv[i]]=1;
  int fr[MAXN],nf=0; for(int i=0;i<n;i++) if(!isp[i]) fr[nf++]=i;
  // MF[f][c] = sum_b V[fr[f]][b]*Ad[b][c]
  i128 MF[MAXN][MAXN]; for(int f=0;f<nf;f++) for(int c=0;c<d;c++){ i128 s=0; for(int b=0;b<d;b++) s+=(i128)N->V[fr[f]][b]*Ad[b*d+c]; MF[f][c]=s; }
  int m[MAXN]; for(int f=0;f<nf;f++) m[f]=-j;
  i128 tot=0;
  while(1){
    i128 prodF=1; for(int f=0;f<nf;f++) prodF*=cj(j,m[f]);
    if(prodF!=0){
      i128 prod=prodF; int ok=1;
      for(int c=0;c<d && ok;c++){ i128 y=0; for(int f=0;f<nf;f++) y-=(i128)m[f]*MF[f][c]; if(y%Dl!=0){ok=0;break;} i128 mp=y/Dl; if(mp>j||mp<-j){ok=0;break;} prod*=cj(j,(int)mp); }
      if(ok) tot+=prod;
    }
    int f=0; while(f<nf && m[f]==j){ m[f]=-j; f++; } if(f==nf) break; m[f]++;
  }
  return tot;
}
// ---------- line check ----------
static double probes_t[20000]; static int np_; static long long linechecked=0, linebad=0, linezero=0;
static FILE*badf;
static double Fline(int*a,ll p,ll q){ double v=1; for(int i=0;i<n;i++){ ll k=((ll)a[i]%q)*p%q; double s=sin(M_PI*(double)k/(double)q); v*=4*s*s; } return v; }
static void checkline(int*a0){
  int a[MAXN]; for(int i=0;i<n;i++){ a[i]=a0[i]<0?-a0[i]:a0[i]; if(a[i]==0){linezero++;return;} }
  linechecked++;
  double r=(double)RN/(double)RD, thr=r*(1+1e-9);
  // small rational probes p/q
  for(int q=2;q<=60;q++) for(int p=1;2*p<=q;p++){ if(gcdll(p,q)!=1) continue; if(Fline(a,p,q)>thr) return; }
  int mx=0; for(int i=0;i<n;i++) if(a[i]>mx) mx=a[i];
  ll N=(ll)256*mx+1024; for(ll j=1;2*j<=N;j++){ if(Fline(a,j,N)>thr) return; }
  { // refine: golden section around the best grid points
    double bestv=0; ll bj=1; for(ll j=1;2*j<=N;j++){ double v=Fline(a,j,N); if(v>bestv){bestv=v;bj=j;} }
    // fine rational grid around bj/N with denominator N*4096
    ll N2=N*4096; ll c=bj*4096; for(ll j=c-4096;j<=c+4096;j++){ if(j<=0) continue; if(Fline(a,j,N2)>thr) return; }
  }
  linebad++;
  // sort for output
  for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(a[j]<a[i]){int t=a[i];a[i]=a[j];a[j]=t;}
  fprintf(badf,"BAD"); for(int i=0;i<n;i++) fprintf(badf," %d",a[i]); fprintf(badf,"\n"); fflush(badf);
}

// ---------- geometric processing of a 2-torus ----------
static long long t2_count=0, t2_stuck=0, t2_lines_direct=0, t2_lines_cov=0; static double t2_maxR=0; static long long t2_bigR=0;
#define GG 64
#define MAXC 24
static int RCAP=600;
static int add_centers(Node*N,int G,double thr,double*cx,double*cy,double*cr,int nc,double*nrm){
  // grid t=(j1/G, j2/G); sin table of size 2G
  static double Fg[128][128]; static double S4[256]; 
  for(int k=0;k<2*G;k++){ double sn=sin(M_PI*(double)k/(double)G); S4[k]=4*sn*sn; }
  int c0[MAXN],c1[MAXN]; for(int i=0;i<n;i++){ c0[i]=(int)(((ll)N->V[i][0]%(2*G)+2*G)%(2*G)); c1[i]=(int)(((ll)N->V[i][1]%(2*G)+2*G)%(2*G)); }
  for(int j1=0;j1<G;j1++) for(int j2=0;j2<G;j2++){ double v=1; for(int i=0;i<n;i++){ int k=(c0[i]*j1+c1[i]*j2)%(2*G); v*=S4[k]; } Fg[j1][j2]=v; }
  for(int j1=0;j1<G;j1++) for(int j2=0;j2<G;j2++){ double v=Fg[j1][j2]; if(v<=thr) continue; int ismax=1;
      for(int a=-1;a<=1&&ismax;a++) for(int b=-1;b<=1;b++){ if(!a&&!b) continue; if(Fg[(j1+a+G)%G][(j2+b+G)%G]>v){ismax=0;break;} }
      if(!ismax) continue;
      double sv[MAXN]; for(int i=0;i<n;i++){ ll k=((ll)N->V[i][0]*j1+(ll)N->V[i][1]*j2)%(2*G); if(k<0)k+=2*G; sv[i]=fabs(sin(M_PI*(double)k/(double)G)); }
      double lo=0, hi=1.0; for(int it=0;it<50;it++){ double m=0.5*(lo+hi); double p=1; int ok=1; for(int i=0;i<n;i++){ double x=sv[i]-M_PI*nrm[i]*m; if(x<=0){ok=0;break;} p*=4*x*x; } if(ok && p>thr) lo=m; else hi=m; }
      double rho=lo*(1-1e-9); if(rho<=0) continue;
      double X=(double)j1/G, Y=(double)j2/G;
      if(nc<MAXC){ cx[nc]=X; cy[nc]=Y; cr[nc]=rho; nc++; }
      else { int w=0; for(int c=1;c<nc;c++) if(cr[c]<cr[w]) w=c; if(rho>cr[w]){ cx[w]=X; cy[w]=Y; cr[w]=rho; } }
  }
  return nc;
}
static void process2(Node*N){
  t2_count++;
  double r=(double)RN/(double)RD, thr=r*(1+1e-9);
  double cx[MAXC],cy[MAXC],cr[MAXC]; int nc=0;
  double nrm[MAXN]; for(int i=0;i<n;i++) nrm[i]=sqrt((double)N->V[i][0]*N->V[i][0]+(double)N->V[i][1]*N->V[i][1]);
  static const int grids[5]={64,61,59,53,127};
  nc=add_centers(N,64,thr,cx,cy,cr,nc,nrm);
  nc=add_centers(N,61,thr,cx,cy,cr,nc,nrm);
  double rb=0; for(int c=0;c<nc;c++) if(cr[c]>rb) rb=cr[c];
  if(nc==0 || 1.0/(2*rb)>RCAP){ for(int g=2;g<5;g++) nc=add_centers(N,grids[g],thr,cx,cy,cr,nc,nrm); }
  if(nc==0){ t2_stuck++; fprintf(stderr,"STUCK2 node:"); for(int r2=0;r2<n;r2++) fprintf(stderr," [%d %d]",N->V[r2][0],N->V[r2][1]); fprintf(stderr,"\n"); return; }
  rb=0; for(int c=0;c<nc;c++) if(cr[c]>rb) rb=cr[c];
  // sort centers by radius desc
  for(int i=0;i<nc;i++) for(int j=i+1;j<nc;j++) if(cr[j]>cr[i]){ double t; t=cr[i];cr[i]=cr[j];cr[j]=t; t=cx[i];cx[i]=cx[j];cx[j]=t; t=cy[i];cy[i]=cy[j];cy[j]=t; }
  double R=1.0/(2*rb); if(R>t2_maxR) t2_maxR=R;
  if(R>RCAP){ t2_bigR++; fprintf(stderr,"BIGR %.1f node:",R); for(int r2=0;r2<n;r2++) fprintf(stderr," [%d %d]",N->V[r2][0],N->V[r2][1]); fprintf(stderr,"\n"); }
  if(R>20000){ t2_stuck++; fprintf(stderr,"TOOBIG\n"); return; }
  int Ri=(int)ceil(R)+1;
  for(int p=0;p<=Ri;p++) for(int q=-Ri;q<=Ri;q++){
    if(p==0 && q<=0) continue;
    double L=sqrt((double)p*p+(double)q*q); if(L>=R) continue; // covered by best center automatically
    if(gcdll(p,q)!=1) continue;
    int cov=0; for(int c=0;c<nc;c++){ double z=q*cx[c]-p*cy[c]; z-=floor(z+0.5); if(fabs(z)<cr[c]*L*(1-1e-9)){cov=1;break;} }
    if(cov){ t2_lines_cov++; continue; }
    int a[MAXN]; int z0=0; for(int i=0;i<n;i++){ ll v=(ll)N->V[i][0]*p+(ll)N->V[i][1]*q; a[i]=(int)v; if(!v) z0=1; }
    if(z0){ linezero++; continue; }
    t2_lines_direct++;
    { int done=0; for(int c=0;c<nc && !done;c++){
        double z=q*cx[c]-p*cy[c]; double m0=floor(z+0.5); double e=(z-m0)/(L*L); double x1=cx[c]-e*q, x2=cy[c]+e*p;
        double v=1; for(int i=0;i<n;i++){ double arg=N->V[i][0]*x1+N->V[i][1]*x2; arg-=floor(arg); double sn=sin(M_PI*arg); v*=4*sn*sn; }
        if(v>thr*(1+1e-7)) done=1; }
      if(done){ t2_lines_cov++; linechecked++; continue; }
    }
    checkline(a);
  }
}

// ---------- children ----------
typedef struct { int *w; char*used; long cap,cnt; int d; } WSet;
static uint64_t hw(int*w,int d){ uint64_t h=88172645463325252ULL; for(int i=0;i<d;i++){ h^=(uint64_t)(uint32_t)w[i]; h*=0x9E3779B97F4A7C15ULL; h^=h>>31;} return h; }
static void winit(WSet*S,long cap,int d){ S->cap=cap;S->cnt=0;S->d=d; S->w=malloc(cap*d*sizeof(int)); S->used=calloc(cap,1); }
static void wclear(WSet*S){ memset(S->used,0,S->cap); S->cnt=0; }
static void wins(WSet*S,int*w){ int d=S->d; if(2*S->cnt>S->cap){ // grow
    long oc=S->cap; int*ow=S->w; char*ou=S->used; winit(S,oc*2,d); for(long i=0;i<oc;i++) if(ou[i]) wins(S,ow+i*d); free(ow); free(ou); }
  uint64_t h=hw(w,d)%S->cap; while(S->used[h]){ if(memcmp(S->w+h*d,w,d*sizeof(int))==0) return; h=(h+1)%S->cap; }
  S->used[h]=1; memcpy(S->w+h*d,w,d*sizeof(int)); S->cnt++; }
static WSet WS;
static int curd; static ll part[MAXN+1][MAXN];
static Node *curN; static int curK;
static void enum_w(int i){
  int d=curd;
  if(i==n){ int w[MAXN]; ll g=0; int nz=0; for(int c=0;c<d;c++){ g=gcdll(g,part[n][c]); if(part[n][c]) nz=1; }
    if(!nz) return; for(int c=0;c<d;c++){ ll v=part[n][c]/g; if(v>2000000000LL||v<-2000000000LL) die("w big"); w[c]=(int)v; }
    int c0=0; while(w[c0]==0) c0++; if(w[c0]<0) for(int c=0;c<d;c++) w[c]=-w[c];
    wins(&WS,w); return; }
  for(int m=-curK;m<=curK;m++){ for(int c=0;c<d;c++) part[i+1][c]=part[i][c]+(ll)m*curN->V[i][c]; enum_w(i+1); }
}
// basis of w^perp in Z^d : returns d x (d-1) matrix B (column-major in B[c][j])
static void perpbasis(int*w0,int d,ll B[MAXN][MAXN]){
  ll w[MAXN]; for(int i=0;i<d;i++) w[i]=w0[i];
  ll U[MAXN][MAXN]; for(int i=0;i<d;i++) for(int j=0;j<d;j++) U[i][j]=(i==j);
  // column ops to make w = (g,0,...,0)
  for(int c=d-1;c>=1;c--){
    // combine columns c-1 and c: ext gcd of w[c-1], w[c]
    ll a=w[c-1], b=w[c]; if(b==0) continue;
    // find x,y with a x + b y = g
    ll old_r=a, r=b, old_s=1, s=0, old_t=0, t=1;
    while(r!=0){ ll q=old_r/r, tmp; tmp=old_r-q*r; old_r=r; r=tmp; tmp=old_s-q*s; old_s=s; s=tmp; tmp=old_t-q*t; old_t=t; t=tmp; }
    ll g=old_r, x=old_s, y=old_t; // a x + b y = g
    ll p=a/g, q=b/g; // new col c-1 = x*col(c-1)+y*col(c) ; new col c = -q*col(c-1)+p*col(c)
    for(int i=0;i<d;i++){ ll u1=U[i][c-1], u2=U[i][c]; U[i][c-1]=x*u1+y*u2; U[i][c]=-q*u1+p*u2; }
    w[c-1]=g; w[c]=0;
  }
  for(int i=0;i<d;i++) for(int j=1;j<d;j++) B[i][j-1]=U[i][j];
}
static void reduce_basis(Node*N){ // simple size reduction of columns (LLL-lite)
  int d=N->d; int changed=1, it=0;
  while(changed && it<100){ changed=0; it++;
    for(int a=0;a<d;a++) for(int b=0;b<d;b++){ if(a==b) continue; ll ab=0,bb=0; for(int r=0;r<n;r++){ ab+=(ll)N->V[r][a]*N->V[r][b]; bb+=(ll)N->V[r][b]*N->V[r][b]; }
      if(bb==0) continue; double q=(double)ab/(double)bb; ll qi=llround(q); if(qi!=0 && 2*llabs(ab)>bb){ for(int r=0;r<n;r++) N->V[r][a]-=qi*N->V[r][b]; changed=1; } } }
}

static int LEAFMOM=0; static long long t2m_k[20];
static void process2m(Node*N){
  t2_count++;
  int k,ok=0; i128 Sk=Sj(N,0);
  for(k=0;k<=KMAX;k++){ i128 Sk1=Sj(N,k+1); if((i128)RD*Sk1 > (i128)RN*Sk){ ok=1; break; } Sk=Sk1; }
  if(!ok){ t2_stuck++; fprintf(stderr,"STUCK2M node:"); for(int r2=0;r2<n;r2++) fprintf(stderr," [%d %d]",N->V[r2][0],N->V[r2][1]); fprintf(stderr,"\n"); return; }
  t2m_k[k]++;
  // directions w = mV, m in box B_{k+1}; line u = (-w2, w1)
  static WSet W2; static int init=0; if(!init){ winit(&W2,1<<16,2); init=1; }
  wclear(&W2);
  int K1=k+1; int m[MAXN]; ll part0[MAXN+1],part1[MAXN+1];
  // iterative enumeration
  for(int i=0;i<n;i++) m[i]=-K1;
  while(1){ ll w0=0,w1=0; for(int i=0;i<n;i++){ w0+=(ll)m[i]*N->V[i][0]; w1+=(ll)m[i]*N->V[i][1]; }
    if(w0||w1){ ll g=gcdll(w0,w1); int w[2]; w[0]=(int)(w0/g); w[1]=(int)(w1/g); if(w[0]<0||(w[0]==0&&w[1]<0)){w[0]=-w[0];w[1]=-w[1];} wins(&W2,w); }
    int i=0; while(i<n && m[i]==K1){ m[i]=-K1; i++; } if(i==n) break; m[i]++; }
  (void)part0; (void)part1;
  for(long h=0;h<W2.cap;h++){ if(!W2.used[h]) continue; int*w=W2.w+h*2; int a[MAXN];
    for(int r=0;r<n;r++){ ll v=-(ll)N->V[r][0]*w[1]+(ll)N->V[r][1]*w[0]; a[r]=(int)v; }
    t2_lines_direct++; checkline(a); }
}


static int STOPAT=0; static int NPASS=1, PASS=0;
int main(int argc,char**argv){
  if(getenv("STOPAT")) STOPAT=atoi(getenv("STOPAT"));
  if(getenv("NPASS")) NPASS=atoi(getenv("NPASS"));
  if(getenv("PASS")) PASS=atoi(getenv("PASS"));
  if(getenv("RCAP")) RCAP=atoi(getenv("RCAP"));
  if(getenv("LEAFMOM")) LEAFMOM=atoi(getenv("LEAFMOM"));
  n=atoi(argv[1]); RN=atoll(argv[2]); RD=atoll(argv[3]); KMAX=atoi(argv[4]);
  const char* badname = argc>5? argv[5] : "bad.txt";
  badf=fopen(badname,"w");
  keylen=1+n+n*(n-1)/2;
  for(int i=0;i<64;i++){ binom[i][0]=1; for(int j=1;j<=i;j++) binom[i][j]=binom[i-1][j-1]+(j<=i-1?binom[i-1][j]:0); }
  NodeList cur={0}; Node root; root.d=n; memset(root.V,0,sizeof(root.V)); for(int i=0;i<n;i++) root.V[i][i]=1; push(&cur,&root);
  winit(&WS,1<<16,1);
  for(int d=n; d>=2; d--){
    NodeList nxt={0}; KSet ks; long kcap= 1<<20; if(d>3) kinit(&ks,kcap); else kinit(&ks, getenv("KCAP3")? atol(getenv("KCAP3")) : (1L<<24));
    long kh[16]={0}; long stuck=0; long nchild=0;
    WS.d=d; free(WS.w); free(WS.used); winit(&WS,1<<16,d);
    for(long t=0;t<cur.n;t++){
      Node*N=&cur.a[t]; int k; int ok=0; i128 Sk=Sj(N,0);
      for(k=0;k<=KMAX;k++){ i128 Sk1=Sj(N,k+1); if((i128)RD*Sk1 > (i128)RN*Sk){ ok=1; break; } Sk=Sk1; }
      if(!ok){ stuck++; fprintf(stderr,"STUCK d=%d node:",d); for(int r=0;r<n;r++){ fprintf(stderr," ["); for(int c=0;c<d;c++) fprintf(stderr,"%d ",N->V[r][c]); fprintf(stderr,"]"); } fprintf(stderr,"\n"); continue; }
      kh[k]++;
      // children
      wclear(&WS); curd=d; curN=N; curK=k+1; for(int c=0;c<d;c++) part[0][c]=0; enum_w(0);
      for(long h=0;h<WS.cap;h++){ if(!WS.used[h]) continue; int*w=WS.w+h*d; nchild++;
        if(d==STOPAT) continue;
        if(d==2){ int a[MAXN]; for(int r=0;r<n;r++){ ll v=-(ll)N->V[r][0]*w[1]+(ll)N->V[r][1]*w[0]; if(v>2000000000LL||v<-2000000000LL) die("a big"); a[r]=(int)v; } checkline(a); continue; }
        ll B[MAXN][MAXN]; perpbasis(w,d,B);
        Node C; C.d=d-1; int zero=0;
        for(int r=0;r<n;r++){ int allz=1; for(int j=0;j<d-1;j++){ ll s=0; for(int c=0;c<d;c++) s+=(ll)N->V[r][c]*B[c][j]; if(s>1000000000LL||s<-1000000000LL) die("V big"); C.V[r][j]=(int)s; if(s) allz=0; } if(allz) zero=1; }
        if(zero) continue;
        reduce_basis(&C);
        Key key; canon(&C,&key);
        if(d==3){ uint64_t hh=hkey(&key); if((long)((hh>>40)%NPASS)!=PASS) continue; if(kinsert(&ks,&key)){ if(LEAFMOM) process2m(&C); else process2(&C);} continue; }
        if(kinsert(&ks,&key)) push(&nxt,&C);
      }
    }
    fprintf(stderr,"level d=%d: nodes=%ld stuck=%ld children_dirs=%ld next=%ld  k-hist:",d,cur.n,stuck,nchild,nxt.n); for(int i=0;i<=KMAX;i++) fprintf(stderr," %ld",kh[i]); fprintf(stderr,"\n");
    if(d==3) fprintf(stderr,"pass %d/%d: 2-tori processed=%lld stuck2=%lld bigR=%lld maxR=%.1f lines_cov=%lld lines_direct=%lld checked=%lld zero=%lld bad=%lld\n",PASS,NPASS,t2_count,t2_stuck,t2_bigR,t2_maxR,t2_lines_cov,t2_lines_direct,linechecked,linezero,linebad);
    if(d==3 && LEAFMOM){ fprintf(stderr,"leaf k-hist:"); for(int i=0;i<=KMAX;i++) fprintf(stderr," %lld",t2m_k[i]); fprintf(stderr,"\n"); }
    if(stuck){ fprintf(stderr,"RESULT: INCONCLUSIVE (stuck nodes)\n"); }
    free(cur.a); cur=nxt; kfree(&ks);
    if(d==STOPAT || d==3) break;
  }
  fclose(badf);
  return 0;
}
