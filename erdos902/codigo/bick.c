// Exhaustive search for S_4 among "bicirculant" tournaments on 2m vertices (m odd):
// vertices (i,0),(i,1), i in Z_m;  (i,0)->(j,0) iff j-i in A;  (i,1)->(j,1) iff j-i in B;
// (i,0)->(j,1) iff j-i in C, otherwise (j,1)->(i,0).  A,B: circulant tournament sets (exactly one of s,-s), C: any subset.
// Mode "fp": add a vertex oo with oo->(i,0) for all i and (i,1)->oo for all i  (2m+1 vertices).
// Symmetries used (exact isomorphisms): (A,B,C) ~ (uA,uB,uC+t) for u in Z_m^*, t in Z_m; so C runs over one
// representative of each affine class, while A and B run over ALL 2^((m-1)/2) values.
// Filter (necessary conditions, exact): every 4-subset of orbit 0 / orbit 1 must have a common dominator.
// fp mode: the 4-sets {oo} + 3 orbit-0 vertices constrain C; orbit-1 4-sets and {oo} + 3 orbit-1 vertices constrain B
// (B must be an S_3 circulant); for K=4 the mixed 4-sets containing (0,0) and some orbit-1 vertex constrain A (afilter).
// Every candidate surviving the filters gets a full S_k test: all k-sets containing (0,0), (0,1) or oo.
// usage: bick m k [fp] [allC] [onlyC=hex] [adm=Bhex,Chex]
//   k = property S_k, 2..4; allC: no symmetry reduction on C, for cross-checks; onlyC: test this single C;
//   adm: print the A admitted by afilter for the given B, C (used by check_afilter.py) and exit.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int m,h,nA,fp,K,allC; static long long onlyC=-1; static uint64_t FULL;
static uint64_t Amask[1<<17];
static int ncls; static uint64_t cls[4096]; static uint64_t trX[4096][64], trnegX[4096][64];
static uint64_t *Fail; static int fw; // Fail[c*fw + w]: bit a set iff A_a contains no translate of class c
static int ord[4096];
static uint64_t S3ok[1<<11]; // fp mode: bit a set iff the circulant on Z_m with set A_a has S_{K-1}
static uint64_t *Lit; // Lit[r*fw+w]: bit a set iff residue r lies in A_a
static long long nfiltA=0; // number of afilter() calls
static inline uint64_t rot(uint64_t x,int t){ t%=m; if(!t) return x; return ((x<<t)|(x>>(m-t)))&FULL; } // translate set by +t
static int cmpdesc(const void*a,const void*b){ int x=*(int*)a,y=*(int*)b;
  int px=0,py=0; for(int w=0;w<fw;w++){ px+=__builtin_popcountll(Fail[x*fw+w]); py+=__builtin_popcountll(Fail[y*fw+w]); } return py-px; }
static uint64_t negset(uint64_t X){ uint64_t r=0; for(int j=0;j<m;j++) if(X>>j&1) r|=1ULL<<((m-j)%m); return r; }
static uint64_t mulset(uint64_t X,int u){ uint64_t r=0; for(int j=0;j<m;j++) if(X>>j&1) r|=1ULL<<((long)u*j%m); return r; }
static uint64_t minrot(uint64_t X){ uint64_t b=X; for(int t=1;t<m;t++){ uint64_t y=rot(X,t); if(y<b) b=y; } return b; }
// ---------- full S_4 test on N vertices given in-neighbour masks ----------
static int N; static u128 In[200];
static int ordv[200];   // visiting order of vertices (any permutation; only affects speed)
static int rec(int depth,int last,int a,u128 msk){
  if(!msk) return 0; if(depth==K) return 1;
  // all k-sets {a} u {ordv[p_1], ordv[p_2], ...} with p_1 > p_2 > ... are visited
  for(int p=last-1;p>=0;p--){ int x=ordv[p]; if(x==a) continue; if(!rec(depth+1,p,a,msk&In[x])) return 0; }
  return 1;
}
static int full_s4(int nstart, const int*starts){
  // all k-sets containing at least one of the 'starts' vertices (one per vertex orbit of Z_m)
  for(int si=0;si<nstart;si++){ int a=starts[si]; if(!rec(1,N,a,In[a])) return 0; }
  return 1;
}
static void build(uint64_t A,uint64_t B,uint64_t C){
  N=2*m+fp; for(int v=0;v<N;v++) In[v]=0;
  // visiting order: oo (if any) last, then orbit 1, orbit 0 visited first
  { int p=0; if(fp) ordv[p++]=2*m; for(int i=0;i<m;i++) ordv[p++]=m+i; for(int i=0;i<m;i++) ordv[p++]=i; }
  // index: (i,0)->i, (i,1)->m+i, oo->2m
  for(int i=0;i<m;i++) for(int j=0;j<m;j++){ if(i==j) continue; int dlt=((j-i)%m+m)%m;
    if(A>>dlt&1) In[j]|=(u128)1<<i;          // (i,0)->(j,0)
    if(B>>dlt&1) In[m+j]|=(u128)1<<(m+i); }  // (i,1)->(j,1)
  for(int i=0;i<m;i++) for(int j=0;j<m;j++){ int dlt=((j-i)%m+m)%m;
    if(C>>dlt&1) In[m+j]|=(u128)1<<i; else In[i]|=(u128)1<<(m+j); }
  if(fp){ for(int i=0;i<m;i++){ In[i]|=(u128)1<<(2*m); In[2*m]|=(u128)1<<(m+i); } }
}
static long long nfull=0, nfound=0;
static int candidate(uint64_t A,uint64_t B,uint64_t C){
  build(A,B,C); int st[3]={m,0,2*m}; if(fp){ st[0]=m; st[1]=2*m; st[2]=0; } nfull++;
  if(full_s4(fp?3:2,st)){ nfound++; printf("FOUND m=%d k=%d fp=%d A=%llx B=%llx C=%llx\n",m,K,fp,(unsigned long long)A,(unsigned long long)B,(unsigned long long)C); fflush(stdout); return 1; }
  return 0;
}
// S_3 test for a circulant (fp mode necessary condition on B)
static uint64_t Dm[64];
static int recc(int depth,int last,uint64_t q){ if(!q) return 0; if(depth==K-1) return 1;
  for(int x=last+1;x<m;x++) if(!recc(depth+1,x,q&Dm[x])) return 0; return 1; }
static int circ_sk1(uint64_t S){ // circulant on Z_m with set S has property S_{K-1}
  for(int x=0;x<m;x++){ Dm[x]=0; for(int v=0;v<m;v++){ int dl=((x-v)%m+m)%m; if(dl && (S>>dl&1)) Dm[x]|=1ULL<<v; } }
  return recc(1,0,Dm[0]); }

// fp mode, K==4: necessary conditions on A from the mixed 4-sets that contain (0,0) and at least one orbit-1 vertex.
// Such a set X0 x {0} u Y1 x {1} (0 in X0) is dominated by some (w,1) iff w is in  /\_{x in X0} (x + C^c)  /\_{y in Y1} (y - B)
// (independent of A). Otherwise it needs some (v,0) with y-v in C for all y in Y1 and x-v in A for all x in X0.
static int afilter(uint64_t B,uint64_t C,uint64_t*adm){
  uint64_t Cc=(~C)&FULL, nB=negset(B), nC=negset(C);
  uint64_t lastmask = (nA%64)? ((1ULL<<(nA%64))-1) : ~0ULL;
  for(int w=0;w<fw;w++) adm[w]=~0ULL; adm[fw-1]&=lastmask;
  uint64_t tbl[1024];
  for(int j=1;j<=3;j++){
    int x[3]={0,0,0}; int y[3];
    // enumerate X0 = {0} u (j-1 further residues), Y1 = (4-j) residues
    int nx=j-1, ny=4-j;
    int xi[2]={0,0};
    for(xi[0]=(nx>=1?1:0); xi[0]<(nx>=1?m:1); xi[0]++) for(xi[1]=(nx>=2?xi[0]+1:0); xi[1]<(nx>=2?m:1); xi[1]++){
      x[0]=0; if(nx>=1) x[1]=xi[0]; if(nx>=2) x[2]=xi[1];
      uint64_t Wx=Cc; for(int q=1;q<=nx;q++) Wx&=rot(Cc,x[q]);
      int yi[3];
      for(yi[0]=0;yi[0]<m;yi[0]++) for(yi[1]=(ny>=2?yi[0]+1:0);yi[1]<(ny>=2?m:1);yi[1]++) for(yi[2]=(ny>=3?yi[1]+1:0);yi[2]<(ny>=3?m:1);yi[2]++){
        y[0]=yi[0]; if(ny>=2) y[1]=yi[1]; if(ny>=3) y[2]=yi[2];
        uint64_t W=Wx, R=FULL; for(int q=0;q<ny;q++){ W&=rot(nB,y[q]); R&=rot(nC,y[q]); }
        if(W) continue;
        for(int w=0;w<fw;w++) tbl[w]=0;
        for(uint64_t t=R;t;t&=t-1){ int v=__builtin_ctzll(t); int bad=0; for(int q=0;q<=nx;q++) if(x[q]==v) bad=1; if(bad) continue;
          uint64_t*L0=Lit+(size_t)((m-v)%m)*fw;
          if(nx==0){ for(int w=0;w<fw;w++) tbl[w]|=L0[w]; }
          else if(nx==1){ uint64_t*L1=Lit+(size_t)(((x[1]-v)%m+m)%m)*fw; for(int w=0;w<fw;w++) tbl[w]|=L0[w]&L1[w]; }
          else { uint64_t*L1=Lit+(size_t)(((x[1]-v)%m+m)%m)*fw, *L2=Lit+(size_t)(((x[2]-v)%m+m)%m)*fw; for(int w=0;w<fw;w++) tbl[w]|=L0[w]&L1[w]&L2[w]; } }
        uint64_t any=0; for(int w=0;w<fw;w++){ adm[w]&=tbl[w]; any|=adm[w]; }
        if(!any) return 0;
      } }
  }
  return 1;
}
int main(int argc,char**argv){
  m=atoi(argv[1]); K=atoi(argv[2]); fp=0; allC=0; for(int q=3;q<argc;q++){ if(!strcmp(argv[q],"fp")) fp=1; if(!strcmp(argv[q],"allC")) allC=1; if(!strncmp(argv[q],"onlyC=",6)) onlyC=strtoll(argv[q]+6,0,16); } h=(m-1)/2; nA=1<<h; FULL=(m==64)?~0ULL:((1ULL<<m)-1);
  if(m%2==0||m>33||m<3){fprintf(stderr,"m must be odd, 5..33\n");return 1;}
  for(int a=0;a<nA;a++){ uint64_t S=0; for(int s=1;s<=h;s++){ if(a>>(s-1)&1) S|=1ULL<<s; else S|=1ULL<<(m-s);} Amask[a]=S; }
  // classes of K-subsets under translation (one representative = the numerically smallest translate)
  ncls=0; { long long tot=0; int idx[8];
    for(idx[0]=0;idx[0]<m;idx[0]++) for(idx[1]=idx[0]+1;idx[1]<m;idx[1]++){
      if(K==2){ uint64_t X=(1ULL<<idx[0])|(1ULL<<idx[1]); if(minrot(X)==X){ cls[ncls++]=X; } continue; }
      for(idx[2]=idx[1]+1;idx[2]<m;idx[2]++){
        if(K==3){ uint64_t X=(1ULL<<idx[0])|(1ULL<<idx[1])|(1ULL<<idx[2]); if(minrot(X)==X){ cls[ncls++]=X; } continue; }
        for(idx[3]=idx[2]+1;idx[3]<m;idx[3]++){ uint64_t X=(1ULL<<idx[0])|(1ULL<<idx[1])|(1ULL<<idx[2])|(1ULL<<idx[3]); if(minrot(X)==X) cls[ncls++]=X; } } }
    for(int c=0;c<ncls;c++){ int o=m; for(int t=1;t<m;t++){ if(rot(cls[c],t)==cls[c]){ o=t; break; } } tot+=o; }
    long long cmk=1; for(int j=0;j<K;j++) cmk=cmk*(m-j)/(j+1);
    if(tot!=cmk){fprintf(stderr,"class count mismatch %lld %lld\n",tot,cmk);return 3;} }
  for(int c=0;c<ncls;c++){ uint64_t nX=negset(cls[c]); for(int t=0;t<m;t++){ trX[c][t]=rot(cls[c],t); trnegX[c][t]=rot(nX,t);} }
  fw=(nA+63)/64; Fail=calloc((size_t)ncls*fw,8);
  for(int c=0;c<ncls;c++) for(int a=0;a<nA;a++){ int ok=0; for(int t=0;t<m;t++) if((trX[c][t]&Amask[a])==trX[c][t]){ok=1;break;}
      if(!ok) Fail[(size_t)c*fw+(a>>6)]|=1ULL<<(a&63); }
  for(int c=0;c<ncls;c++) ord[c]=c; qsort(ord,ncls,sizeof(int),cmpdesc);
  uint64_t lastmask = (nA%64)? ((1ULL<<(nA%64))-1) : ~0ULL;
  Lit=calloc((size_t)m*fw,8); for(int a=0;a<nA;a++) for(int r=1;r<m;r++) if(Amask[a]>>r&1) Lit[(size_t)r*fw+(a>>6)]|=1ULL<<(a&63);
  for(int q=3;q<argc;q++) if(!strncmp(argv[q],"adm=",4)){ unsigned long long Bq,Cq; sscanf(argv[q]+4,"%llx,%llx",&Bq,&Cq); uint64_t adm[1024];
      int r=afilter(Bq,Cq,adm); printf("ADM"); for(int aa=0;aa<nA;aa++) if(r && (adm[aa>>6]>>(aa&63)&1)) printf(" %llx",(unsigned long long)Amask[aa]); printf("\n"); return 0; }
  if(fp){ memset(S3ok,0,sizeof S3ok); int ns3=0; for(int a=0;a<nA;a++) if(circ_sk1(Amask[a])){ S3ok[a>>6]|=1ULL<<(a&63); ns3++; }
    fprintf(stderr,"m=%d: %d circulant S_%d tournaments on Z_m\n",m,ns3,K-1); }
  int units[64],nu=0; for(int u=2;u<m;u++){ int g=u,x=m; while(x){int t=g%x;g=x;x=t;} if(g==1) units[nu++]=u; }
  // FKM generation of binary necklaces of length m (a[1..m]); code: a[1] is the MSB
  int a[70]; memset(a,0,sizeof a); long long nneck=0,ncanon=0,npassA=0,npassB=0;
  uint64_t *orA=malloc(fw*8), *orB=malloc(fw*8);
  // iterative FKM
  int i=1; a[0]=0;
  // standard algorithm: start with a = 0^m, p=1
  for(;;){
    // visit if m % p == 0 (p computed below)
    // compute p for current word
    { int p=1; for(int k=2;k<=m;k++){ if(a[k]!=a[k-p]){ if(a[k]>a[k-p]) p=k; else {p=-1;break;} } } (void)p; }
    // (we generate via the successor rule below, which yields exactly the necklaces)
    break;
  }
  // Use Ruskey-Savage-Wang successor: generate all prenecklaces in lex order, keep necklaces
  memset(a,0,sizeof a);
  int p=1;
  unsigned long long cidx=0;
  while(1){
    if(onlyC>=0){ if(cidx) break; allC=1; for(int j=0;j<m;j++) a[j+1]=(onlyC>>j)&1; cidx++; p=m; }
    else if(allC){ if(cidx>>m) break; for(int j=0;j<m;j++) a[j+1]=(cidx>>(m-1-j))&1; cidx++; p=m; }
    if(m%p==0){
      nneck++;
      uint64_t code=0; for(int k=1;k<=m;k++) code=(code<<1)|a[k];
      // element mask: element j <-> a[j+1]
      uint64_t C=0; for(int j=0;j<m;j++) if(a[j+1]) C|=1ULL<<j;
      // canonical under multipliers: code must be <= min-rotation code of every u*C
      int canon=1; if(allC) goto docheck;
      for(int ui=0;ui<nu && canon;ui++){ uint64_t uC=mulset(C,units[ui]);
        // code of a set X: bit (m-1-j) set iff j in X; min over translates
        uint64_t best=~0ULL; for(int t=0;t<m;t++){ uint64_t Y=rot(uC,t); uint64_t cd=0; for(int j=0;j<m;j++) if(Y>>j&1) cd|=1ULL<<(m-1-j); if(cd<best) best=cd; }
        if(best<code) canon=0; }
      docheck: if(canon){ ncanon++;
        uint64_t Cc=(~C)&FULL;
        // A-filter (orbit-0 4-sets): class c needs a translate of c inside A, or a translate of -c inside C^c
        int deadA=0; int anyA=1;
        if(!fp){
          memset(orA,0,fw*8);
          for(int oi=0;oi<ncls;oi++){ int c=ord[oi]; int ok=0; for(int t=0;t<m;t++) if((trnegX[c][t]&Cc)==trnegX[c][t]){ok=1;break;}
            if(ok) continue; uint64_t all=~0ULL; uint64_t*F=Fail+(size_t)c*fw; for(int w=0;w<fw;w++){ orA[w]|=F[w]; all&= (w==fw-1)? (orA[w]|~lastmask) : orA[w]; }
            if(all==~0ULL){deadA=1;break;} }
        } else {
          // fp: oo dominates every orbit-0 set; a set {oo} + (K-1)-subset X of orbit 0 needs some (w,1) beating oo and X,
          // i.e. a translate of -X inside C^c. Check all (K-1)-subsets X containing 0 (translation invariance).
          int idx2[8]; int km=K-1;
          if(km==1){ if(Cc==0) deadA=1; }
          else for(idx2[1]=1;idx2[1]<m && !deadA;idx2[1]++){
            if(km==2){ uint64_t T=1ULL|(1ULL<<idx2[1]); uint64_t nT=negset(T); int ok=0; for(int t=0;t<m;t++){ uint64_t Z=rot(nT,t); if((Z&Cc)==Z){ok=1;break;} } if(!ok) deadA=1; continue; }
            for(idx2[2]=idx2[1]+1;idx2[2]<m && !deadA;idx2[2]++){ uint64_t T=1ULL|(1ULL<<idx2[1])|(1ULL<<idx2[2]); uint64_t nT=negset(T); int ok=0;
              for(int t=0;t<m;t++){ uint64_t Z=rot(nT,t); if((Z&Cc)==Z){ok=1;break;} } if(!ok) deadA=1; } }
        }
        if(!deadA){ npassA++;
          memset(orB,0,fw*8); int deadB=0;
          for(int oi=0;oi<ncls;oi++){ int c=ord[oi]; int ok=0; for(int t=0;t<m;t++) if((trX[c][t]&C)==trX[c][t]){ok=1;break;}
            if(ok) continue; uint64_t all=~0ULL; uint64_t*F=Fail+(size_t)c*fw; for(int w=0;w<fw;w++){ orB[w]|=F[w]; all&= (w==fw-1)? (orB[w]|~lastmask) : orB[w]; }
            if(all==~0ULL){deadB=1;break;} }
          if(fp && !deadB){ uint64_t all=~0ULL; for(int w=0;w<fw;w++){ orB[w]|=~S3ok[w]; all&=(w==fw-1)?(orB[w]|~lastmask):orB[w]; } if(all==~0ULL) deadB=1; }
          if(!deadB){ npassB++;
            for(int bb=0;bb<nA;bb++){ if(orB[bb>>6]>>(bb&63)&1) continue;
              if(fp && K==4){ uint64_t adm[1024]; nfiltA++; if(!afilter(Amask[bb],C,adm)) continue;
                for(int aa=0;aa<nA;aa++){ if(!(adm[aa>>6]>>(aa&63)&1)) continue; candidate(Amask[aa],Amask[bb],C); } continue; }
              for(int aa=0;aa<nA;aa++){ if(!fp && (orA[aa>>6]>>(aa&63)&1)) continue; candidate(Amask[aa],Amask[bb],C); } }
          }
        }
        (void)anyA;
      }
    }
    if(allC) continue;
    // successor
    int k=m; while(k>=1 && a[k]==1) k--; if(k<1) break;
    a[k]=1; for(int j=k+1;j<=m;j++) a[j]=a[j-k]; p=k;
  }
  printf("DONE m=%d k=%d fp=%d allC=%d n=%d necklaces=%lld affine_reps=%lld passA=%lld passB=%lld fullchecks=%lld found=%lld classes=%d afilter_calls=%lld\n",
    m,K,fp,allC,2*m+fp,nneck,ncanon,npassA,npassB,nfull,nfound,ncls,nfiltA);
  return 0;
}
