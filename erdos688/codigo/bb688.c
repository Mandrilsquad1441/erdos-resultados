// bb688: exact decision "do the primes q<=p<=P (one residue class each) cover [1,n]?"
// Branch and bound over primes in increasing order; leaves are pruned by an
// exact integer weighted-union certificate:  sum_{p in R} max_a W(U ∩ (a mod p)) < W(U).
// Weights are found with a revised simplex on the fractional covering LP (floating point
// is used only to FIND weights; every leaf inequality is re-checked in exact integers here
// and again by the independent verifier).
// usage: bb688 n q P certfile [prefix "p:a,p:a,..."]  (P = largest prime used)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <time.h>

#define MAXN 400
#define MAXP 100
#define MAXM (MAXN+MAXP)
#define MAXY 20000

static int n,q,P,np,pr[MAXP];
static FILE *cf;
static long long nodes=0,lpleaves=0,unleaves=0,inhleaves=0,lpcalls=0,lpiters=0,lpfail=0;
static int maxdepth=0;
static int assign_[MAXP];
static double t0;
static double now(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec+1e-9*ts.tv_nsec;}

/* ---------- exact check of an integer certificate ---------- */
// U given as list ux[0..nu-1]; primes pr[k..np-1]; weights W[0..nu-1] (>=0)
static int exact_check(const int*ux,int nu,int k,const long long*W){
  long long tot=0; for(int i=0;i<nu;i++) tot+=W[i];
  if(tot<=0) return 0;
  long long s=0; static long long cs[MAXN+1];
  for(int j=k;j<np;j++){int p=pr[j];
    for(int a=0;a<p;a++) cs[a]=0;
    for(int i=0;i<nu;i++) cs[ux[i]%p]+=W[i];
    long long mx=0; for(int a=0;a<p;a++) if(cs[a]>mx) mx=cs[a];
    s+=mx; if(s>=tot) return 0;
  }
  return s<tot;
}

/* ---------- revised simplex for  max z : c_x(y) >= z (x in U), sum_a y_{p,a} = 1 ---------- */
static int ny; static int ycol_p[MAXY], ycol_a[MAXY];
static int ycls_start[MAXY], ycls_len[MAXY]; static int ycls_idx[MAXN*MAXP];
static int yidx_buf_len;
static double Binv[MAXM*MAXM];
static int basis[MAXM]; static double xB[MAXM];
static unsigned char isb[MAXY+1+MAXN];
static double lam[MAXM];

// column accessor: returns nnz, rows[], vals[]
static int getcol(int c,int nu,int*rows,double*vals){
  if(c<ny){int L=ycls_len[c]; for(int t=0;t<L;t++){rows[t]=ycls_idx[ycls_start[c]+t];vals[t]=1.0;}
    rows[L]=nu+ycol_p[c]; vals[L]=1.0; return L+1;}
  if(c==ny){for(int i=0;i<nu;i++){rows[i]=i;vals[i]=-1.0;} return nu;}
  rows[0]=c-ny-1; vals[0]=-1.0; return 1;
}
static int invert_basis(int m,int nu){
  // build B (dense) then Gauss-Jordan
  static double A[MAXM*MAXM]; static int rows[MAXM]; static double vals[MAXM];
  memset(A,0,sizeof(double)*m*m);
  for(int r=0;r<m;r++){int L=getcol(basis[r],nu,rows,vals); for(int t=0;t<L;t++) A[rows[t]*m+r]=vals[t];}
  // Binv = I
  for(int i=0;i<m;i++) for(int j=0;j<m;j++) Binv[i*m+j]=(i==j);
  for(int col=0;col<m;col++){
    int piv=-1; double best=1e-12;
    for(int i=col;i<m;i++){double v=fabs(A[i*m+col]); if(v>best){best=v;piv=i;}}
    if(piv<0) return 0;
    if(piv!=col){ for(int j=0;j<m;j++){double t=A[col*m+j];A[col*m+j]=A[piv*m+j];A[piv*m+j]=t; t=Binv[col*m+j];Binv[col*m+j]=Binv[piv*m+j];Binv[piv*m+j]=t;} }
    double d=A[col*m+col];
    for(int j=0;j<m;j++){A[col*m+j]/=d;Binv[col*m+j]/=d;}
    for(int i=0;i<m;i++) if(i!=col){double f=A[i*m+col]; if(f!=0.0){ for(int j=0;j<m;j++){A[i*m+j]-=f*A[col*m+j];Binv[i*m+j]-=f*Binv[col*m+j];} }}
  }
  // A was B with rows = constraint rows, cols = basis positions; we computed (B)^{-1} where B[i][r]
  // Gauss-Jordan on A gives Binv = A^{-1} with A[i][r]; Binv[r][i] indexing: Binv row = basis pos r, col = constraint row i.
  return 1;
}
static void compute_xB(int m,int nu,const double*b){
  for(int r=0;r<m;r++){double s=0; for(int i=0;i<m;i++) s+=Binv[r*m+i]*b[i]; xB[r]=s;}
}
// returns LP value estimate; fills w[0..nu-1] (dual weights, >=0). status: 1 optimal, 2 early stop (z>=1), 0 fail
static int to_int_cert(const int*ux,int nu,int k,const double*w,long long*W);
static long long earlyW[MAXN]; static long long earlyhits=0;
static int lastbest[MAXP];
static double lp_solve(const int*ux,int nu,int k,double*w,int*status,const int*init_a){
  int nr=np-k, m=nu+nr;
  lpcalls++;
  // build y columns
  ny=0; int pos=0;
  static int cnt[MAXN+1];
  for(int j=k;j<np;j++){int p=pr[j];
    for(int a=0;a<p;a++) cnt[a]=0;
    for(int i=0;i<nu;i++) cnt[ux[i]%p]++;
    static int start[MAXN+1]; int s=pos;
    for(int a=0;a<p;a++){ start[a]=s; s+=cnt[a]; }
    for(int a=0;a<p;a++) if(cnt[a]>0){ ycol_p[ny]=j-k; ycol_a[ny]=a; ycls_start[ny]=start[a]; ycls_len[ny]=0; ny++; }
    // fill
    static int fill[MAXN+1]; for(int a=0;a<p;a++) fill[a]=start[a];
    for(int i=0;i<nu;i++){int a=ux[i]%p; ycls_idx[fill[a]++]=i;}
    for(int c=ny-1;c>=0 && ycol_p[c]==j-k;c--) ycls_len[c]=cnt[ycol_a[c]];
    pos=s;
  }
  int ncols=ny+1+nu;
  memset(isb,0,ncols);
  // initial basis: for each prime choose class (init_a if given else largest)
  static double cov[MAXN];
  for(int i=0;i<nu;i++) cov[i]=0;
  int c=0;
  for(int jj=0;jj<nr;jj++){
    int bestc=-1,bl=-1;
    for(;c<ny && ycol_p[c]==jj;c++){int L=ycls_len[c]; double sc=L+ ((double)(rand()%1000))*1e-4;
      if(init_a){ if(ycol_a[c]==init_a[jj]) sc+=1e6; }
      if(sc>bl){bl=sc;bestc=c;}}
    basis[nu+jj]=bestc; isb[bestc]=1;
    for(int t=0;t<ycls_len[bestc];t++) cov[ycls_idx[ycls_start[bestc]+t]]+=1;
  }
  static double b[MAXM];
  for(int i=0;i<nu;i++) b[i]=1e-7*((rand()%1000)/1000.0); // tiny perturbation against degeneracy
  for(int jj=0;jj<nr;jj++) b[nu+jj]=1.0;
  int xs=0; for(int i=1;i<nu;i++) if(cov[i]-b[i]<cov[xs]-b[xs]) xs=i;
  // rows 0..nu-1: basis position i holds s_i except position xs holds z
  for(int i=0;i<nu;i++){ if(i==xs){basis[i]=ny;isb[ny]=1;} else {basis[i]=ny+1+i; isb[ny+1+i]=1;} }
  if(!invert_basis(m,nu)){*status=0;lpfail++;return 9;}
  compute_xB(m,nu,b);
  static int rows[MAXM]; static double vals[MAXM]; static double u[MAXM];
  static double clsum[MAXN+1];
  int it, maxit=30*m;
  *status=0;
  double z=0;
  for(it=0;it<maxit;it++){
    // lambda = c_B^T Binv ; only z has cost 1
    int rz=-1; for(int r=0;r<m;r++) if(basis[r]==ny){rz=r;break;}
    if(rz<0){ for(int i=0;i<m;i++) lam[i]=0; z=0; } else { for(int i=0;i<m;i++) lam[i]=Binv[rz*m+i]; z=xB[rz]; }
    if(z>1.0+1e-7){ *status=2; break; }
    if(it>0 && it%40==0 && z<1.0-1e-6){ // try the current duals as a certificate
      for(int i=0;i<nu;i++){ double v=-lam[i]; w[i]= v>0? v:0; }
      if(to_int_cert(ux,nu,k,w,earlyW)){ *status=3; earlyhits++; break; } }
    // pricing
    int enter=-1; double bestd=1e-9;
    // z column
    if(!isb[ny]){ double d=1; for(int i=0;i<nu;i++) d+=lam[i]; if(d>bestd){bestd=d;enter=ny;} }
    for(int i=0;i<nu;i++){ int cc=ny+1+i; if(!isb[cc] && lam[i]>bestd){bestd=lam[i];enter=cc;} }
    for(int cc=0;cc<ny;cc++){ if(isb[cc]) continue; double d=-lam[nu+ycol_p[cc]];
      int L=ycls_len[cc]; const int*ix=&ycls_idx[ycls_start[cc]]; for(int t=0;t<L;t++) d-=lam[ix[t]];
      if(d>bestd){bestd=d;enter=cc;} }
    if(enter<0){ *status=1; break; }
    int L=getcol(enter,nu,rows,vals);
    for(int r=0;r<m;r++){double s=0; const double*Br=&Binv[r*m]; for(int t=0;t<L;t++) s+=Br[rows[t]]*vals[t]; u[r]=s;}
    int leave=-1; double bt=1e300, bu=0;
    for(int r=0;r<m;r++) if(u[r]>1e-9){ double th=xB[r]/u[r]; if(th<bt-1e-12 || (th<bt+1e-12 && u[r]>bu)){bt=th;bu=u[r];leave=r;} }
    if(leave<0){ *status=0; break; }
    if(bt<0) bt=0;
    for(int r=0;r<m;r++) xB[r]-=bt*u[r];
    xB[leave]=bt;
    double pv=u[leave]; double*Bl=&Binv[leave*m];
    for(int j=0;j<m;j++) Bl[j]/=pv;
    for(int r=0;r<m;r++) if(r!=leave && u[r]!=0.0){ double f=u[r]; double*Br=&Binv[r*m]; for(int j=0;j<m;j++) Br[j]-=f*Bl[j]; }
    isb[basis[leave]]=0; basis[leave]=enter; isb[enter]=1;
    if((it+1)%150==0){ if(!invert_basis(m,nu)){*status=0;break;} compute_xB(m,nu,b); for(int r=0;r<m;r++) if(xB[r]<0) xB[r]=0; }
  }
  lpiters+=it;
  // dual weights
  {int rz=-1; for(int r=0;r<m;r++) if(basis[r]==ny){rz=r;break;}
   if(rz>=0) for(int i=0;i<m;i++) lam[i]=Binv[rz*m+i]; else for(int i=0;i<m;i++) lam[i]=0;}
  if(*status!=3) for(int i=0;i<nu;i++){ double v=-lam[i]; w[i]= v>0? v:0; }
  { static double by[MAXP]; for(int jj=0;jj<nr;jj++){by[jj]=-1; lastbest[jj]=-1;}
    for(int r=0;r<m;r++){int cc=basis[r]; if(cc<ny){int jj=ycol_p[cc]; if(xB[r]>by[jj]){by[jj]=xB[r]; lastbest[jj]=ycol_a[cc];}}} }
  if(*status==0) lpfail++;
  return z;
}

static int to_int_cert(const int*ux,int nu,int k,const double*w,long long*W){
  double mx=0; for(int i=0;i<nu;i++) if(w[i]>mx) mx=w[i];
  if(mx<=0) return 0;
  static const double Ds[4]={1e5,1e6,1e7,1e8};
  for(int t=0;t<4;t++){ for(int i=0;i<nu;i++) W[i]=llround(w[i]/mx*Ds[t]);
    if(exact_check(ux,nu,k,W)) return 1; }
  return 0;
}

static void write_leaf_lp(const int*ux,int nu,const long long*W){
  int cnt=0; for(int i=0;i<nu;i++) if(W[i]>0) cnt++;
  fprintf(cf,"L %d",cnt); for(int i=0;i<nu;i++) if(W[i]>0) fprintf(cf," %d %lld",ux[i],W[i]); fputc('\n',cf);
}

static int found_cover=0; static int warm=1; static double tlim=0;
// returns 1 if a cover exists (found), 0 if proven impossible
static int solve(const int*ux,int nu,int k,int depth,const double*pw /*parent weights aligned to ux or NULL*/,const int*pinit){
  nodes++; if(depth>maxdepth) maxdepth=depth;
  if(tlim>0 && (nodes&63)==0 && now()-t0>tlim){ printf("TIMEOUT n=%d q=%d P=%d nodes=%lld time=%.1fs\n",n,q,P,nodes,now()-t0); fflush(stdout); exit(3); }
  if(nu==0){ found_cover=1; fprintf(cf,"COVER\n"); printf("COVER found:"); for(int j=0;j<k;j++) printf(" %d:%d",pr[j],assign_[j]); printf(" (rest arbitrary)\n"); return 1; }
  if(k==np){ fprintf(cf,"X\n"); return 0; } // cannot happen when nu>0 and returns no-cover trivially? (no primes left, U nonempty)
  static long long Wbuf[64][MAXN];
  long long*W=Wbuf[depth];
  // union bound
  { for(int i=0;i<nu;i++) W[i]=1; if(exact_check(ux,nu,k,W)){ unleaves++; fprintf(cf,"U\n"); return 0; } }
  // inherited weights
  if(pw){ if(to_int_cert(ux,nu,k,pw,W)){ inhleaves++; write_leaf_lp(ux,nu,W); return 0; } }
  static double wbuf[64][MAXN]; double*w=wbuf[depth];
  int st; double z=lp_solve(ux,nu,k,w,&st,pinit);
  if(st==3){ lpleaves++; write_leaf_lp(ux,nu,earlyW); return 0; }
  if(st==1 && z<1.0-1e-9){ if(to_int_cert(ux,nu,k,w,W)){ lpleaves++; write_leaf_lp(ux,nu,W); return 0; } }
  int myinit[MAXP]; for(int jj=1;jj<np-k;jj++) myinit[jj-1]=lastbest[jj];
  // branch on pr[k]
  int p=pr[k];
  int cntc[MAXN+1]; for(int a=0;a<p;a++) cntc[a]=0; for(int i=0;i<nu;i++) cntc[ux[i]%p]++;
  int root = (depth==0);
  fprintf(cf,"B %d %d\n",p,root);
  // order residues by gain descending
  int ord[MAXN+1]; for(int a=0;a<p;a++) ord[a]=a;
  for(int i=1;i<p;i++){int t=ord[i],j=i; while(j>0 && cntc[ord[j-1]]<cntc[t]){ord[j]=ord[j-1];j--;} ord[j]=t;}
  int child[MAXN]; double cw[MAXN];
  for(int oi=0;oi<p;oi++){ int a=ord[oi];
    if(cntc[a]==0) continue;              // dominated (empty gain): verifier accepts if some positive-gain child exists
    if(root){ int ar=((n+1-a)%p+p)%p; if(ar<a) continue; } // mirror representative
    int m2=0; for(int i=0;i<nu;i++) if(ux[i]%p!=a){ cw[m2]=w[i]; child[m2++]=ux[i]; }
    fprintf(cf,"C %d\n",a);
    assign_[k]=a;
    double el=now()-t0;
    if(depth<=2){ printf("  depth %d prefix",depth); for(int j=0;j<=k;j++) printf(" %d:%d",pr[j],assign_[j]); printf("  nodes=%lld t=%.1fs\n",nodes,el); fflush(stdout);}
    if(solve(child,m2,k+1,depth+1,cw,warm?myinit:NULL)) return 1;
  }
  fprintf(cf,"E\n");
  return 0;
}

int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: bb688 n q P certfile [prefix]\n");return 2;}
  n=atoi(argv[1]); q=atoi(argv[2]); P=atoi(argv[3]); cf=fopen(argv[4],"w");
  srand(12345); if(getenv("NOWARM")) warm=0; if(getenv("TLIM")) tlim=atof(getenv("TLIM"));
  for(int p=q;p<=P;p++){int ok=p>1;for(int d=2;d*d<=p;d++)if(p%d==0){ok=0;break;} if(ok)pr[np++]=p;}
  int ux[MAXN],nu=0; for(int x=1;x<=n;x++) ux[nu++]=x;
  int k=0, depth=0;
  fprintf(cf,"N %d %d %d\n",n,q,P);
  if(argc>5 && strlen(argv[5])>0){ // prefix: fixed residues of the first primes, in order
    char*s=strdup(argv[5]); char*tok=strtok(s,",");
    fprintf(cf,"PREFIX %s\n",argv[5]);
    while(tok){int p,a; sscanf(tok,"%d:%d",&p,&a); if(p!=pr[k]){fprintf(stderr,"prefix must follow prime order\n");return 2;}
      int m2=0; for(int i=0;i<nu;i++) if(ux[i]%p!=a) ux[m2++]=ux[i]; nu=m2; assign_[k]=a; k++; depth++; tok=strtok(NULL,",");}
  }
  t0=now();
  int r=solve(ux,nu,k,depth,NULL,NULL);
  double el=now()-t0;
  printf("RESULT n=%d q=%d P=%d cover=%s nodes=%lld union=%lld inherited=%lld lpleaves=%lld lpcalls=%lld lpiters=%lld lpfail=%lld early=%lld maxdepth=%d time=%.2fs\n",
    n,q,P,r?"YES":"NO",nodes,unleaves,inhleaves,lpleaves,lpcalls,lpiters,lpfail,earlyhits,maxdepth,el);
  fclose(cf);
  return r?1:0;
}
