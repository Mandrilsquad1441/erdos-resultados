/* Second, independently written C-first search for property S_k (k=2,3,4) in bicirculant tournaments
   (vertex set Z_m x {0,1}, optional extra vertex oo).  Conventions:
     (i,0)->(j,0) iff j-i in A ; (i,1)->(j,1) iff j-i in B ; (i,0)->(j,1) iff j-i in C, else (j,1)->(i,0);
     fp mode: oo->(i,0), (i,1)->oo.
   Differences from bick.c: C representatives are the integers c (bit j <-> residue j in C) that are minimal among
   all images u*C+t (tested directly, no necklace generation); k-sets are the k-subsets containing 0 that are
   lexicographically least among their translates containing 0; dominance is tested by intersecting in-neighbour
   bitmasks (no translate-containment tables); the final test is a literal test of all k-subsets of all vertices.
   fp mode, k=4: before the literal test, each A is checked against the mixed 4-sets that contain (0,0), avoid oo and
   have no orbit-1 dominator (list built once per (B,C)); an A for which such a set has no orbit-0 dominator either is
   rejected (that set has no dominator at all).
   usage: alt2 m k [fp] [onlyC=hex] [adm=Bhex,Chex] [nolist]   (onlyC: test only this C, bit j <-> residue j;
          adm: print the A admitted by the mixed-set list for this B, C, then exit; nolist: no mixed-set list)                                */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int m,K,fp,h,nT; static uint64_t ALL;
static int sets[6000][4], ns;
static uint64_t *tab; static int tw;           // tab[s*tw..]: bit t set iff tournament set number t gives set s NO internal dominator
static uint64_t Tset[1<<16];                   // tournament set number t as residue mask
static uint64_t S3[1<<10];                     // fp: bit t set iff circulant T_t has S_{k-1}
static int md(int x){ x%=m; return x<0?x+m:x; }
static uint64_t rotl(uint64_t x,int t){ t=md(t); if(!t) return x; return ((x<<t)|(x>>(m-t)))&ALL; } // {r+t : r in x}
static uint64_t umul(uint64_t x,int u){ uint64_t y=0; for(int r=0;r<m;r++) if(x>>r&1) y|=1ULL<<md(u*r); return y; }
// in-neighbourhood of residue x inside a circulant with set S: {v : x-v in S} = x - S
static uint64_t inn(uint64_t S,int x){ uint64_t y=0; for(int s=1;s<m;s++) if(S>>s&1) y|=1ULL<<md(x-s); return y; }
static int lexless(const int*a,const int*b,int n){ for(int i=0;i<n;i++){ if(a[i]<b[i]) return 1; if(a[i]>b[i]) return 0; } return 0; }
static void sort4(int*a,int n){ for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(a[j]<a[i]){int t=a[i];a[i]=a[j];a[j]=t;} }
// literal S_k test
static int NV; static u128 inm[80];
static int lit(void){
  int a[4];
  for(a[0]=0;a[0]<NV;a[0]++) for(a[1]=a[0]+1;a[1]<NV;a[1]++){ u128 q2=inm[a[0]]&inm[a[1]]; if(K==2){ if(!q2) return 0; continue; }
    for(a[2]=a[1]+1;a[2]<NV;a[2]++){ u128 q3=q2&inm[a[2]]; if(K==3){ if(!q3) return 0; continue; }
      for(a[3]=a[2]+1;a[3]<NV;a[3]++) if(!(q3&inm[a[3]])) return 0; } }
  return 1;
}
static long long nfull=0,nfound=0,nsane=0;
// speed-up (same arcs as before): the part of the in-neighbour masks coming from B, C and oo is built once per (B,C)
// in inmBC; the orbit-0 part coming from A is the precomputed mask Ain[a][j] = {i : j-i in A} (vertex (i,0) has index i).
static u128 inmBC[80]; static uint64_t *Ain; static uint64_t curB=~0ULL, curC=~0ULL;
static void sane(void){ nsane++;
  for(int u=0;u<NV;u++) for(int v=u+1;v<NV;v++){ int uv=(inm[v]>>u)&1, vu=(inm[u]>>v)&1; if(uv+vu!=1){ fprintf(stderr,"bad tournament\n"); exit(4);} } }
static void test(int aidx,uint64_t A,uint64_t B,uint64_t C){
  NV=2*m+fp; int fresh=0;
  if(B!=curB || C!=curC){ fresh=1; curB=B; curC=C; for(int v=0;v<NV;v++) inmBC[v]=0;
    for(int i=0;i<m;i++) for(int j=0;j<m;j++){ int d=md(j-i);
      if(i!=j && (B>>d&1)) inmBC[m+j]|=(u128)1<<(m+i);
      if(C>>d&1) inmBC[m+j]|=(u128)1<<i; else inmBC[i]|=(u128)1<<(m+j); }
    if(fp) for(int i=0;i<m;i++){ inmBC[i]|=(u128)1<<(2*m); inmBC[2*m]|=(u128)1<<(m+i); } }
  for(int v=0;v<NV;v++) inm[v]=inmBC[v];
  for(int j=0;j<m;j++) inm[j]|=(u128)Ain[(size_t)aidx*m+j];
  // tournament sanity (exactly one direction per pair): on the first tournament of every (B,C) and on every survivor
  if(fresh) sane();
  nfull++;
  // quick rejection (sound: any k-set without dominator disproves S_k).
  // (a) k-sets containing (0,0) whose largest non-oo member lies in orbit 1 (the mixed sets), oo excluded
  if(K==4){ for(int b=2*m-1;b>=m;b--){ u128 q2=inm[0]&inm[b]; if(!q2) return;
      for(int c=b-1;c>=1;c--){ u128 q3=q2&inm[c]; if(!q3) return; for(int d=c-1;d>=1;d--) if(!(q3&inm[d])) return; } } }
  // (b) k-sets containing (0,1) or oo, scanned from the top
  { int reps[2]={m, 2*m}; int nr = fp? 2:1;
    for(int r=0;r<nr;r++){ int a0=reps[r];
      for(int b=NV-1;b>=0;b--){ if(b==a0) continue; u128 q2=inm[a0]&inm[b]; if(!q2) return; if(K==2) continue;
        for(int c=b-1;c>=0;c--){ if(c==a0) continue; u128 q3=q2&inm[c]; if(!q3) return; if(K==3) continue;
          for(int d=c-1;d>=0;d--){ if(d==a0) continue; if(!(q3&inm[d])) return; } } } } }
  sane();
  if(lit()){ nfound++; printf("FOUND m=%d k=%d fp=%d A=",m,K,fp); for(int r=0;r<m;r++) if(A>>r&1) printf("%d,",r); printf(" B="); for(int r=0;r<m;r++) if(B>>r&1) printf("%d,",r); printf(" C="); for(int r=0;r<m;r++) if(C>>r&1) printf("%d,",r); printf("\n"); fflush(stdout); }
}

// fp mode, K==4: mixed 4-sets {(0,0)} u X' x{0} u Y x{1} (|Y|>=1, oo excluded) without an orbit-1 dominator.
// For those, an orbit-0 dominator v (not in X0={0}uX') must satisfy y-v in C for all y in Y (v in R) and x-v in A for
// all x in X0, i.e. v in Ain[a][x] for all x in X0. Each A is checked against the list; failing A are rejected
// without the full test (sound: the set has no dominator at all).
static int nL; static int Lx[40000][3]; static int Lnx[40000]; static uint64_t LR[40000];
static void buildL(uint64_t B,uint64_t C){
  uint64_t Cc=(~C)&ALL; nL=0;
  uint64_t yB[64], yC[64];   // yB[y] = y - B (orbit-1 in-neighbours of (y,1)), yC[y] = y - C (orbit-0 in-neighbours of (y,1))
  for(int y=0;y<m;y++){ yB[y]=inn(B,y); uint64_t t=0; for(int r=0;r<m;r++) if(C>>r&1) t|=1ULL<<md(y-r); yC[y]=t; }
  for(int nx=0;nx<=2;nx++){ int ny=3-nx; int x1,x2,y[3];
    for(x1=(nx>=1?1:0); x1<(nx>=1?m:1); x1++) for(x2=(nx>=2?x1+1:0); x2<(nx>=2?m:1); x2++){
      uint64_t Wx=Cc; if(nx>=1) Wx&=rotl(Cc,x1); if(nx>=2) Wx&=rotl(Cc,x2);
      for(y[0]=0;y[0]<m;y[0]++) for(y[1]=(ny>=2?y[0]+1:0);y[1]<(ny>=2?m:1);y[1]++) for(y[2]=(ny>=3?y[1]+1:0);y[2]<(ny>=3?m:1);y[2]++){
        uint64_t W=Wx, R=ALL;
        for(int q=0;q<ny;q++){ W&=yB[y[q]]; R&=yC[y[q]]; }
        if(W) continue;
        R&=~1ULL; if(nx>=1) R&=~(1ULL<<x1); if(nx>=2) R&=~(1ULL<<x2);
        if(nL>=40000){ fprintf(stderr,"L overflow\n"); exit(5); }
        Lx[nL][0]=0; Lx[nL][1]=x1; Lx[nL][2]=x2; Lnx[nL]=1+nx; LR[nL]=R; nL++; } } }
}
static int passL(int a){ const uint64_t*Ai=Ain+(size_t)a*m;
  for(int l=0;l<nL;l++){ uint64_t q=LR[l]&Ai[0]; if(Lnx[l]>=2) q&=Ai[Lx[l][1]]; if(Lnx[l]>=3) q&=Ai[Lx[l][2]]; if(!q) return 0; }
  return 1; }
static long long nLrej=0, nLpairs=0; static int useL=1; // option nolist: useL=0 (every candidate gets the literal test)
int main(int argc,char**argv){
  m=atoi(argv[1]); K=atoi(argv[2]); fp=(argc>3&&!strcmp(argv[3],"fp")); long long onlyC=-1; for(int q=3;q<argc;q++){ if(!strncmp(argv[q],"onlyC=",6)) onlyC=strtoll(argv[q]+6,0,16); if(!strcmp(argv[q],"nolist")) useL=0; } h=(m-1)/2; nT=1<<h; ALL=(1ULL<<m)-1;
  // tournament sets: number t -> for s=1..h, s in set iff bit (s-1) of t, else m-s in set
  for(int t=0;t<nT;t++){ uint64_t S=0; for(int s=1;s<=h;s++) S|= (t>>(s-1)&1)? 1ULL<<s : 1ULL<<(m-s); Tset[t]=S;
    for(int s=1;s<m;s++) if(((S>>s)&1)==((S>>(m-s))&1)){ fprintf(stderr,"bad set\n"); return 4; } }
  Ain=malloc((size_t)nT*m*8); for(int t=0;t<nT;t++) for(int j=0;j<m;j++) Ain[(size_t)t*m+j]=inn(Tset[t],j);
  // k-subsets containing 0, least among translates containing 0
  ns=0; int X[4]={0,0,0,0};
  int lim2 = (K>=3)? m:2, lim3=(K>=4)? m:3;
  for(X[1]=1;X[1]<m;X[1]++) for(X[2]=(K>=3?X[1]+1:0);X[2]<(K>=3?m:1);X[2]++) for(X[3]=(K>=4?X[2]+1:0);X[3]<(K>=4?m:1);X[3]++){
    int ok=1; for(int i=1;i<K&&ok;i++){ int T[4]; for(int j=0;j<K;j++) T[j]=md(X[j]-X[i]); sort4(T,K); if(lexless(T,X,K)) ok=0; }
    if(ok){ memcpy(sets[ns],X,sizeof X); ns++; } }
  (void)lim2;(void)lim3;
  fprintf(stderr,"alt2 m=%d k=%d: %d k-set classes\n",m,K,ns);
  tw=(nT+63)/64; tab=calloc((size_t)ns*tw,8);
  for(int t=0;t<nT;t++){ uint64_t in[64]; for(int x=0;x<m;x++) in[x]=inn(Tset[t],x);
    for(int s=0;s<ns;s++){ uint64_t q=ALL; for(int j=0;j<K;j++) q&=in[sets[s][j]]; if(!q) tab[(size_t)s*tw+(t>>6)]|=1ULL<<(t&63); } }
  if(fp){ int c3=0; for(int t=0;t<nT;t++){ uint64_t in[64]; for(int x=0;x<m;x++) in[x]=inn(Tset[t],x); int ok=1; int Y[4]={0,0,0,0};
      if(K==2) ok=1;
      else for(Y[1]=1;Y[1]<m&&ok;Y[1]++) for(Y[2]=(K>=4?Y[1]+1:0);Y[2]<(K>=4?m:1)&&ok;Y[2]++){ uint64_t q=in[0]&in[Y[1]]; if(K>=4) q&=in[Y[2]]; if(!q) ok=0; }
      if(ok){ S3[t>>6]|=1ULL<<(t&63); c3++; } }
    fprintf(stderr,"alt2: %d circulant tournaments on Z_%d with S_%d\n",c3,m,K-1); }
  for(int q=3;q<argc;q++) if(!strncmp(argv[q],"adm=",4)){ unsigned long long Bq,Cq; sscanf(argv[q]+4,"%llx,%llx",&Bq,&Cq);
      buildL(Bq,Cq); printf("ADM"); for(int a=0;a<nT;a++) if(passL(a)) printf(" %llx",(unsigned long long)Tset[a]); printf("\n"); return 0; }
  int units[64],nu=0; for(int u=1;u<m;u++){ int g=u,x=m; while(x){int t=g%x;g=x;x=t;} if(g==1) units[nu++]=u; }
  uint64_t *orA=malloc(tw*8),*orB=malloc(tw*8);
  uint64_t lastm = (nT%64)? ((1ULL<<(nT%64))-1):~0ULL;
  long long nrep=0,pA=0,pB=0;
  for(uint64_t C=0; C<=ALL; C++){
    // C must be minimal among all u*C+t
    if(onlyC>=0){ if(C!=(uint64_t)onlyC) continue; goto use; }
    {int minimal=1;
    for(int t=1;t<m;t++) if(rotl(C,t)<C){minimal=0;break;}
    if(!minimal) continue;
    for(int ui=0;ui<nu&&minimal;ui++){ if(units[ui]==1) continue; uint64_t uC=umul(C,units[ui]); for(int t=0;t<m;t++) if(rotl(uC,t)<C){minimal=0;break;} }
    if(!minimal) continue;}
    use: nrep++;
    uint64_t Cc=(~C)&ALL;
    // orbit-1 vertices beating (x,0): {w : w-x not in C} = x + C^c ; orbit-0 vertices beating (y,1): {v : y-v in C} = y - C
    int dead=0;
    if(!fp){
      memset(orA,0,tw*8);
      for(int s=0;s<ns&&!dead;s++){ uint64_t q=ALL; for(int j=0;j<K;j++) q&=rotl(Cc,sets[s][j]); if(q) continue;
        uint64_t all=~0ULL; for(int w=0;w<tw;w++){ orA[w]|=tab[(size_t)s*tw+w]; all&=(w==tw-1)?(orA[w]|~lastm):orA[w]; } if(all==~0ULL) dead=1; }
    } else {
      // every (k-1)-subset of orbit 0 together with oo needs a dominator; only orbit-1 vertices beat oo
      int Y[4]={0,0,0,0};
      if(K==2){ if(!Cc) dead=1; }
      else for(Y[1]=1;Y[1]<m&&!dead;Y[1]++) for(Y[2]=(K>=4?Y[1]+1:0);Y[2]<(K>=4?m:1)&&!dead;Y[2]++){ uint64_t q=rotl(Cc,0)&rotl(Cc,Y[1]); if(K>=4) q&=rotl(Cc,Y[2]); if(!q) dead=1; }
    }
    if(dead) continue; pA++;
    memset(orB,0,tw*8);
    for(int s=0;s<ns&&!dead;s++){ uint64_t q=ALL; for(int j=0;j<K;j++){ int y=sets[s][j]; uint64_t ymC=0; for(int r=0;r<m;r++) if(C>>r&1) ymC|=1ULL<<md(y-r); q&=ymC; } if(q) continue;
      uint64_t all=~0ULL; for(int w=0;w<tw;w++){ orB[w]|=tab[(size_t)s*tw+w]; all&=(w==tw-1)?(orB[w]|~lastm):orB[w]; } if(all==~0ULL) dead=1; }
    if(!dead && fp){ uint64_t all=~0ULL; for(int w=0;w<tw;w++){ orB[w]|=~S3[w]; all&=(w==tw-1)?(orB[w]|~lastm):orB[w]; } if(all==~0ULL) dead=1; }
    if(dead) continue; pB++;
    for(int b=0;b<nT;b++){ if(orB[b>>6]>>(b&63)&1) continue;
      if(fp && K==4 && useL){ buildL(Tset[b],C); nLpairs++; }
      for(int a=0;a<nT;a++){ if(!fp && (orA[a>>6]>>(a&63)&1)) continue;
        if(fp && K==4 && useL && !passL(a)){ nLrej++; continue; }
        test(a,Tset[a],Tset[b],C); } }
  }
  printf("ALT2 DONE m=%d k=%d fp=%d n=%d C_reps=%lld passA=%lld passB=%lld fullchecks=%lld found=%lld sanity_checks=%lld Lpairs=%lld Lrejected=%lld\n",m,K,fp,2*m+fp,nrep,pA,pB,nfull,nfound,nsane,nLpairs,nLrej);
  return 0;
}
