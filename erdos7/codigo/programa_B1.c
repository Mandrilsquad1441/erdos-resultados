/* Program B1 = Program B with the stabilizer symmetry switched off (only the first coset is fixed);
   otherwise identical.  Program B (written separately from A): exact u(M) for odd M.
   Lemma (translation): WLOG every prime modulus p | M uses class 0 mod p; these cover exactly the
   non-units of Z/M.  The units are then covered only by classes r mod d with d | M composite and
   gcd(r,d)=1.  B searches those choices directly over the list of units (no bitsets), composite
   divisors d < M sorted by increasing phi(d), with an undo stack and a bound obtained by counting the
   uncovered units in each residue class (histogram).  Symmetry: for the k-th divisor d only one
   unit residue per class mod gcd(d, L_k) is tried, L_k = lcm of the earlier divisors (L_0 = 1).
   Usage: programa_B1 lo hi [nodecap]  -> prints "M u nodes" (or "M CAP nodes" if the cap is hit). */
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
  /* candidate residues: units mod d; at depth 0 only r=1 */
  int nc=0; int *cand=malloc(sizeof(int)*d);
  { int g=gcdi(d,LL[k]); char *sn=calloc(g+1,1);
    for(int r=1;r<d;r++) if(gcdi(r,d)==1 && !sn[r%g]){ sn[r%g]=1; cand[nc++]=r; }
    free(sn); }
  /* order by gain, descending (selection) */
  for(int a=0;a<nc;a++){ int bi=a; for(int b=a+1;b<nc;b++) if(g[cand[b]]>g[cand[bi]]) bi=b; int t=cand[a]; cand[a]=cand[bi]; cand[bi]=t; }
  int tried_zero=0;
  for(int a=0;a<nc;a++){
    int r=cand[a];
    if(g[r]==0){ if(tried_zero) break; tried_zero=1; }
    int base=sp;
    for(int i=0;i<nu;i++) if(!cov[i] && U[i]%d==r){ cov[i]=1; stk[sp++]=i; ncov++; }
    LL[k+1]=0; /* no stabilizer symmetry beyond the first coset */
    search(k+1);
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
    LL[0]=1; capped=0;
    cov=calloc(nu,1); stk=malloc(sizeof(int)*(nu+1)); sp=0; hist=calloc(M,sizeof(int));
    ncov=0; best=0; nodes=0;
    if(nd>0) search(0);
    int u = nu - best; if(!prim(M) && best<nu) u -= 1;   /* class mod M covers one more unit */
    if(capped) printf("%d CAP %lld\n", M, nodes); else printf("%d %d %lld\n", M, u, nodes); fflush(stdout);
    free(U); free(cov); free(stk); free(hist);
  }
  return 0;
}
