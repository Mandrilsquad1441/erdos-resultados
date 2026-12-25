/* Independent second search (different method) for property S_k in "bicirculant" tournaments.
   Vertex set Z_m x {0,1} (m odd), optional extra vertex oo (mode fp).
     (i,0)->(j,0) iff j-i in A ; (i,1)->(j,1) iff j-i in B ; (i,0)->(j,1) iff j-i in C, else (j,1)->(i,0);
     fp: oo->(i,0) and (i,1)->oo for all i.
   Method: A runs over one representative per multiplier class (A -> uA, u a unit of Z_m), B over all tournament sets,
   and C (any subset) is found by depth-first search over its m membership bits, pruned with the necessary conditions
   "every k-subset inside one orbit has a common dominator". Translation of orbit 1 lets us assume 0 is not in C
   (C = Z_m is handled separately). Every leaf gets a literal S_k test (all k-sets, all vertices, adjacency matrix).
   usage: alt m k [fp]                                                                                          */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int m,K,fp,h,NV;
static unsigned char adj[80][80];               // adj[u][v]=1 iff u->v
static int inA[64],inB[64];                     // membership of residues in A, B
static int sets[20000][4], nsets;               // k-subsets containing 0 of Z_m (canonical under translation)
static long long leaves=0, found=0, nodes=0;
static int mod(int x){ x%=m; return x<0?x+m:x; }
// ---- literal S_k test on the adjacency matrix ----
static int pick[8];
static int litrec(int depth,int start){
  if(depth==K){ for(int v=0;v<NV;v++){ int ok=1; for(int i=0;i<K;i++){ if(v==pick[i]||!adj[v][pick[i]]){ok=0;break;} } if(ok) return 1; } return 0; }
  for(int x=start;x<NV;x++){ pick[depth]=x; if(!litrec(depth+1,x+1)) return 0; }
  return 1;
}
static void make_adj(const int*A,const int*B,const int*Cm){
  NV=2*m+fp; memset(adj,0,sizeof adj);
  for(int i=0;i<m;i++) for(int j=0;j<m;j++){
    if(i!=j){ if(A[mod(j-i)]) adj[i][j]=1; if(B[mod(j-i)]) adj[m+i][m+j]=1; }
    if(Cm[mod(j-i)]) adj[i][m+j]=1; else adj[m+j][i]=1; }
  if(fp) for(int i=0;i<m;i++){ adj[2*m][i]=1; adj[m+i][2*m]=1; }
  for(int u=0;u<NV;u++) for(int v=0;v<NV;v++) if(u!=v && adj[u][v]+adj[v][u]!=1){ fprintf(stderr,"not a tournament\n"); exit(5); }
}
// ---- constraints for the DFS over C ----
// type 0 (from orbit 0): k-set X with no dominator among orbit 0 (and, in fp mode, never: oo dominates it):
//     needs some w with (w,1)->(x,0) for all x in X, i.e. w-x not in C for all x.
// type 1 (from orbit 1): k-set Y with no dominator in orbit 1: needs v with (v,0)->(y,1): y-v in C for all y.
// fp extra (type 2): for every (k-1)-subset X of orbit 0, {oo} u X needs a dominator; it must beat oo, so it is some
//     (w,1) with w-x not in C for all x in X (same form as type 0 with k-1 elements).
typedef struct { int type; int n; int el[4]; uint64_t alive; } cons;
static cons cs[40000]; static int ncs;
static int Cbit[64];
static uint64_t blockmask(const cons*c,int w){ // residues r whose C-membership the block "w" depends on
  uint64_t b=0; for(int i=0;i<c->n;i++){ int r = (c->type==1)? mod(c->el[i]-w) : mod(w-c->el[i]); b|=1ULL<<r; } return b; }
static uint64_t blk[40000][64];
static int dfs(int j){
  nodes++;
  if(j==m){ leaves++; int Cm[64]; for(int r=0;r<m;r++) Cm[r]=Cbit[r]; make_adj(inA,inB,Cm);
    if(litrec(0,0)){ found++; printf("FOUND m=%d k=%d fp=%d A=",m,K,fp); for(int r=1;r<m;r++) if(inA[r]) printf("%d,",r); printf(" B="); for(int r=1;r<m;r++) if(inB[r]) printf("%d,",r); printf(" C="); for(int r=0;r<m;r++) if(Cm[r]) printf("%d,",r); printf("\n"); fflush(stdout); }
    return 0; }
  for(int val=0; val<=1; val++){
    if(j==0 && val==1) continue;            // WLOG 0 not in C
    Cbit[j]=val; int ok=1;
    uint64_t save[40000];
    for(int c=0;c<ncs;c++) save[c]=cs[c].alive;
    for(int c=0;c<ncs && ok;c++){
      // a block dies if it needs residue j outside C (types 0,2) but j in C, or inside C (type 1) but j not in C
      int kill = (cs[c].type==1)? (val==0) : (val==1);
      if(!kill) continue;
      uint64_t a=cs[c].alive, na=a;
      for(uint64_t t=a;t;t&=t-1){ int w=__builtin_ctzll(t); if(blk[c][w]>>j&1) na&=~(1ULL<<w); }
      cs[c].alive=na; if(!na) ok=0; }
    if(ok) dfs(j+1);
    for(int c=0;c<ncs;c++) cs[c].alive=save[c];
  }
  return 0;
}
static int dominated_within(const int*S,const int*X,int n){ // is there v in Z_m with x-v in S for all x in X
  for(int v=0;v<m;v++){ int ok=1; for(int i=0;i<n;i++){ int d=mod(X[i]-v); if(d==0||!S[d]){ok=0;break;} } if(ok) return 1; } return 0; }
int main(int argc,char**argv){
  m=atoi(argv[1]); K=atoi(argv[2]); fp=(argc>3&&!strcmp(argv[3],"fp")); h=(m-1)/2;
  // k-subsets of Z_m containing 0, one per translation class: keep X if no translate X-x (x in X, x!=0) is lexicographically smaller
  nsets=0; int X[4]; X[0]=0;
  for(X[1]=1;X[1]<m;X[1]++) for(int b2=(K>2?X[1]+1:m-1);b2<m;b2++) for(int b3=(K>3?b2+1:m-1);b3<m;b3++){
    if(K>2) X[2]=b2; if(K>3) X[3]=b3;
    int keep=1;
    for(int i=1;i<K && keep;i++){ int T[4]; for(int q=0;q<K;q++) T[q]=mod(X[q]-X[i]);
      for(int a1=0;a1<K;a1++) for(int a2=a1+1;a2<K;a2++) if(T[a2]<T[a1]){int t=T[a1];T[a1]=T[a2];T[a2]=t;}
      for(int q=0;q<K;q++){ if(T[q]<X[q]){keep=0;break;} if(T[q]>X[q]) break; } }
    if(keep){ for(int q=0;q<K;q++) sets[nsets][q]=X[q]; nsets++; }
    if(K<=3 && b3==m-1 && K<4){} 
  }
  fprintf(stderr,"m=%d k=%d: %d translation classes of k-subsets\n",m,K,nsets);
  int units[64],nu=0; for(int u=1;u<m;u++){ int g=u,x=m; while(x){int t=g%x;g=x;x=t;} if(g==1) units[nu++]=u; }
  long long nArep=0, ncand=0;
  for(int a=0;a<(1<<h);a++){
    // A from bits: residue s (1<=s<=h) in A iff bit s-1 set, else m-s in A
    int idx_min=a;
    for(int ui=0;ui<nu;ui++){ int u=units[ui]; int b=0; for(int s=1;s<=h;s++){ int s_in = (a>>(s-1))&1; int r = s_in? s : m-s; int ur=mod(u*r); if(ur<=h) b|=1<<(ur-1); }
      if(b<idx_min){ idx_min=b; break; } }
    if(idx_min<a) continue;
    nArep++;
    memset(inA,0,sizeof inA); for(int s=1;s<=h;s++){ if(a>>(s-1)&1) inA[s]=1; else inA[m-s]=1; }
    for(int bb=0;bb<(1<<h);bb++){
      memset(inB,0,sizeof inB); for(int s=1;s<=h;s++){ if(bb>>(s-1)&1) inB[s]=1; else inB[m-s]=1; }
      ncs=0;
      for(int q=0;q<nsets;q++){
        if(!fp && !dominated_within(inA,sets[q],K)){ cs[ncs].type=0; cs[ncs].n=K; memcpy(cs[ncs].el,sets[q],sizeof(int)*K); ncs++; }
        if(!dominated_within(inB,sets[q],K)){ cs[ncs].type=1; cs[ncs].n=K; memcpy(cs[ncs].el,sets[q],sizeof(int)*K); ncs++; }
      }
      if(fp){ // all (k-1)-subsets containing 0 (no reduction needed)
        int Y[4]; Y[0]=0;
        if(K==2){ cs[ncs].type=2; cs[ncs].n=1; cs[ncs].el[0]=0; ncs++; }
        else for(Y[1]=1;Y[1]<m;Y[1]++){ if(K==3){ cs[ncs].type=2; cs[ncs].n=2; cs[ncs].el[0]=0; cs[ncs].el[1]=Y[1]; ncs++; continue; }
          for(Y[2]=Y[1]+1;Y[2]<m;Y[2]++){ cs[ncs].type=2; cs[ncs].n=3; cs[ncs].el[0]=0; cs[ncs].el[1]=Y[1]; cs[ncs].el[2]=Y[2]; ncs++; } }
        // B must give dominators to {oo}+ (k-1)-subsets of orbit 1: only orbit-1 vertices beat oo
        int Z[4]; int okB=1; Z[0]=0;
        if(K==2) okB=1; // {oo,y}: needs (w,1) with w->y: always exists (y has in-neighbours in orbit 1 since |B|>=1)
        else for(Z[1]=1;Z[1]<m && okB;Z[1]++){ if(K==3){ if(!dominated_within(inB,Z,2)) okB=0; continue; }
          for(Z[2]=Z[1]+1;Z[2]<m && okB;Z[2]++) if(!dominated_within(inB,Z,3)) okB=0; }
        if(!okB) continue;
      }
      for(int c=0;c<ncs;c++){ cs[c].alive=(m==64)?~0ULL:((1ULL<<m)-1); for(int w=0;w<m;w++) blk[c][w]=blockmask(&cs[c],w); }
      ncand++;
      dfs(0);
      // the case C = Z_m (all residues in C) is not covered by "0 not in C": test it directly
      { int Cm[64]; for(int r=0;r<m;r++) Cm[r]=1; make_adj(inA,inB,Cm); leaves++;
        if(litrec(0,0)){ found++; printf("FOUND m=%d k=%d fp=%d A=",m,K,fp); for(int r=1;r<m;r++) if(inA[r]) printf("%d,",r); printf(" B="); for(int r=1;r<m;r++) if(inB[r]) printf("%d,",r); printf(" C="); for(int r=0;r<m;r++) printf("%d,",r); printf(" (all)\n"); } }
    }
  }
  printf("ALT DONE m=%d k=%d fp=%d n=%d A_reps=%lld AB_pairs=%lld dfs_nodes=%lld leaves=%lld found=%lld\n",m,K,fp,2*m+fp,nArep,ncand,nodes,leaves,found);
  return 0;
}
