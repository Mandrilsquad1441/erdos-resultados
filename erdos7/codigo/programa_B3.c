/* Program B3: program B (unit lists, undo stack, histogram bound, divisors by increasing phi(d))
   with a different symmetry: products of automorphisms of the p-adic residue trees (one per prime
   p | M).  Each coset of K_d fixes, for each p | d, one node at level v_p(d) of the tree of unit
   residues mod p, p^2, ...; such automorphisms permute the cosets of every K_d.  Nodes fixed by the
   chosen cosets (and their ancestors) are "touched".  For the next divisor, a residue r is described
   per prime p | d by a key: (touched, r mod p^e) if its level-e node is touched, otherwise
   (level l of its deepest touched ancestor, r mod p^l); residues with equal keys for all p are
   equivalent, and only the first of each key is tried.  Written separately from programs A and E.
   Usage: programa_B3 lo hi [nodecap]  -> "M u nodes" or "M CAP nodes" */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int gcdi(int a,int b){ while(b){ int t=a%b; a=b; b=t; } return a; }
static int prim(int x){ if(x<2) return 0; for(int q=2;q*q<=x;q++) if(x%q==0) return 0; return 1; }
static int M, nu, *U;           /* units */
static int nd, D[256];           /* composite divisors < M, increasing */
static unsigned char *cov;       /* covered flag per unit index */
static int ncov, best;
static int *stk, sp;             /* undo stack of unit indices */
static int *hist;                /* scratch histogram, size M */
static int NP, PR[16], PE[16];
static char *TT[16][24];   /* TT[k][l][x]: node x mod PR[k]^l touched */
static int ppow(int p,int l){int v=1; while(l--) v*=p; return v;}
static long long nodes, nodecap=0; static int capped; static int LL[300]; static int phid(int d){int c=0; for(int x=1;x<=d;x++) if(gcdi(x,d)==1) c++; return c;}

static int bestgain(int d){
  /* max over residues r mod d of #uncovered units congruent to r */
  int mx=0;
  for(int i=0;i<nu;i++) if(!cov[i]){ int v=++hist[U[i]%d]; if(v>mx) mx=v; }
  for(int i=0;i<nu;i++) if(!cov[i]) hist[U[i]%d]=0;
  return mx;
}
static void search(int k){
  nodes++; if(nodecap && nodes>nodecap){ capped=1; return; }
  if(ncov>best) best=ncov;
  if(k==nd || best==nu) return;
  /* bound */
  int ub=ncov; for(int j=k;j<nd;j++){ ub+=bestgain(D[j]); if(ub>=nu) {ub=nu; break;} }
  if(ub<=best) return;
  int d=D[k];
  /* gains for each unit residue r mod d */
  int *g=calloc(d,sizeof(int));
  for(int i=0;i<nu;i++) if(!cov[i]) g[U[i]%d]++;
  /* candidate residues: one per tree-symmetry key */
  int nc=0; int *cand=malloc(sizeof(int)*d);
  { long long *key=malloc(sizeof(long long)*d); int *rr=malloc(sizeof(int)*d); int m=0;
    for(int r=1;r<d;r++){ if(gcdi(r,d)!=1) continue;
      long long kk=0;
      for(int k=0;k<NP;k++){ int e=0,x=d; while(x%PR[k]==0){x/=PR[k];e++;} if(!e) continue;
        int pe=ppow(PR[k],e); long long kp;
        if(TT[k][e][r%pe]) kp=(long long)e*pe + r%pe;
        else { int l=e-1; while(l>=1 && !TT[k][l][r%ppow(PR[k],l)]) l--; kp=(long long)l*pe + (l? r%ppow(PR[k],l):0); }
        kk = kk*((long long)(e+1)*pe) + kp; }
      /* first residue with this key wins */
      int dup=0; for(int j=0;j<m;j++) if(key[j]==kk){dup=1;break;}
      if(!dup){ key[m]=kk; rr[m]=r; m++; cand[nc++]=r; } }
    free(key); free(rr); }
  /* order by gain, descending (selection) */
  for(int a=0;a<nc;a++){ int bi=a; for(int b=a+1;b<nc;b++) if(g[cand[b]]>g[cand[bi]]) bi=b; int t=cand[a]; cand[a]=cand[bi]; cand[bi]=t; }
  int tried_zero=0;
  for(int a=0;a<nc;a++){
    int r=cand[a];
    if(g[r]==0){ if(tried_zero) break; tried_zero=1; }
    int base=sp;
    for(int i=0;i<nu;i++) if(!cov[i] && U[i]%d==r){ cov[i]=1; stk[sp++]=i; ncov++; }
    int tch[64], nt=0;
    for(int q=0;q<NP;q++){ int e=0,x=d; while(x%PR[q]==0){x/=PR[q];e++;}
      for(int l=1;l<=e;l++){ int y=r%ppow(PR[q],l); if(!TT[q][l][y]){ TT[q][l][y]=1; tch[nt++]=q; tch[nt++]=l; tch[nt++]=y; } } }
    search(k+1);
    while(nt>0){ int y=tch[--nt], l=tch[--nt], q=tch[--nt]; TT[q][l][y]=0; }
    while(sp>base){ int i=stk[--sp]; cov[i]=0; ncov--; }
    if(best==nu) break;
  }
  free(g); free(cand);
}
int main(int argc,char**argv){
  int lo=atoi(argv[1]), hi=atoi(argv[2]); if(argc>3) nodecap=atoll(argv[3]);
  for(M=lo|1; M<=hi; M+=2){
    nu=0; U=malloc(sizeof(int)*M); for(int x=1;x<M;x++) if(gcdi(x,M)==1) U[nu++]=x;
    nd=0; for(int d=4; d<M; d++) if(M%d==0 && !prim(d)) D[nd++]=d;
    { int ph[256]; for(int a=0;a<nd;a++) ph[a]=phid(D[a]);
      for(int a=1;a<nd;a++){ int x=D[a],y=ph[a],b=a-1; while(b>=0 && ph[b]>y){ D[b+1]=D[b]; ph[b+1]=ph[b]; b--; } D[b+1]=x; ph[b+1]=y; } }
    { int t=M; NP=0; for(int p=3;p*p<=t;p+=2) if(t%p==0){ PR[NP]=p; PE[NP]=0; while(t%p==0){t/=p;PE[NP]++;} NP++; } if(t>1){PR[NP]=t;PE[NP]=1;NP++;}
      for(int k=0;k<NP;k++) for(int l=1;l<=PE[k];l++) TT[k][l]=calloc(ppow(PR[k],l),1); }
    capped=0;
    cov=calloc(nu,1); stk=malloc(sizeof(int)*(nu+1)); sp=0; hist=calloc(M,sizeof(int));
    ncov=0; best=0; nodes=0;
    if(nd>0) search(0);
    int u = nu - best; if(!prim(M) && best<nu) u -= 1;   /* class mod M covers one more unit */
    if(capped) printf("%d CAP %lld\n", M, nodes); else printf("%d %d %lld\n", M, u, nodes); fflush(stdout);
    free(U); free(cov); free(stk); free(hist);
    for(int k=0;k<NP;k++) for(int l=1;l<=PE[k];l++) free(TT[k][l]);
  }
  return 0;
}
