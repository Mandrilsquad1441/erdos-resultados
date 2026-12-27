// Program E: exact u(M) for odd M (OEIS A399152), unit-group reduction (section 4 of the write-up) plus a larger
// symmetry group than program A (Lemma 4 of the write-up).  G = (Z/M)^* = prod_p (Z/p^a)^*.  Every coset r K_d is a product,
// over p | M, of either the whole factor (p does not divide d) or one node of the p-adic tree at
// level v_p(d) (residue r mod p^{v_p(d)}).  Any product of tree automorphisms (one per prime) maps
// the family of cosets of each K_d onto itself, so it is a symmetry of the problem.  At each search
// node the pointwise stabilizer of the tree nodes already fixed ("touched" = fixed by a chosen coset,
// or an ancestor of one) is used: a node at level e is either touched (its own orbit) or untouched,
// and then its orbit is the set of level-e nodes with the same deepest touched ancestor.  Only one
// residue per orbit is tried for the next divisor.  Bound and order as in program A.
// Usage: programa_E lo hi [nodecap]  -> "M u nodes=N w: d:r ..." or "M CAP nodes=N"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXW 2048
typedef struct { uint64_t b[MAXW]; } bs;
static int W, M, phiM, nd, np, P[16], AE[16], PK[16][24];
static int dv[64], sz[64], ncos[64], ex[64][16];
static int *cosr[64]; static bs *cosb[64];
static int best, cur_r[64], best_r[64], suffix[65], aborted;
static long long nodes, nodecap;
static char *touched[16][24];           // touched[k][l][r mod p^l], l = 1..AE[k]
static int ustk[64*64*3], usp;           // undo stack (k,l,idx)
static char *repk[16]; static char *seenkey[24];
static int gcdi(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static int isprime(int x){ if(x<2) return 0; for(int q=2;q*q<=x;q++) if(x%q==0) return 0; return 1; }

static void make_rep(int k, int e){      // repk[k][w] for w mod p^e
  int p=P[k], pe=PK[k][e];
  for(int l=0;l<e;l++) memset(seenkey[l],0,PK[k][l]);
  for(int w=0; w<pe; w++){
    repk[k][w]=0; if(w%p==0) continue;
    if(touched[k][e][w]){ repk[k][w]=1; continue; }
    int l=e-1; while(l>=1 && !touched[k][l][w%PK[k][l]]) l--;
    int key = (l>=1)? w%PK[k][l] : 0;
    if(!seenkey[l][key]){ seenkey[l][key]=1; repk[k][w]=1; }
  }
}

static void dfs(int i, const bs *C, int cov){
  if(aborted) return;
  nodes++; if(nodecap && nodes>nodecap){ aborted=1; return; }
  if(cov>best){ best=cov; memcpy(best_r,cur_r,sizeof(int)*nd); }
  if(i==nd) return;
  if(cov+suffix[i]<=best) return;
  if(best==phiM) return;
  if(i+1<nd){
    int ub=cov;
    for(int j=i;j<nd;j++){
      int bg=0;
      for(int c=0;c<ncos[j];c++){ int s=0; const uint64_t *cb=cosb[j][c].b; for(int w=0;w<W;w++) s+=__builtin_popcountll(cb[w]&~C->b[w]); if(s>bg){bg=s; if(bg==sz[j]) break;} }
      ub+=bg;
    }
    if(ub<=best) return;
  }
  int d=dv[i];
  for(int k=0;k<np;k++) if(ex[i][k]) make_rep(k, ex[i][k]);
  int n=ncos[i]; int *g=malloc(sizeof(int)*n), *ord=malloc(sizeof(int)*n); int m=0;
  for(int c=0;c<n;c++){
    int r=cosr[i][c], ok=1;
    for(int k=0;k<np && ok;k++) if(ex[i][k] && !repk[k][r%PK[k][ex[i][k]]]) ok=0;
    if(!ok) continue;
    int s=0; for(int w=0;w<W;w++) s+=__builtin_popcountll(cosb[i][c].b[w]&~C->b[w]);
    g[m]=s; ord[m]=c; m++;
  }
  for(int a=1;a<m;a++){int x=ord[a],y=g[a],b=a-1; while(b>=0&&g[b]<y){g[b+1]=g[b];ord[b+1]=ord[b];b--;} g[b+1]=y;ord[b+1]=x;}
  for(int a=0;a<m && !aborted;a++){
    if(cov+g[a]+suffix[i+1]<=best) break;
    int c=ord[a], r=cosr[i][c];
    bs N; for(int w=0;w<W;w++) N.b[w]=C->b[w]|cosb[i][c].b[w];
    cur_r[i]=r;
    int mark=usp;
    for(int k=0;k<np;k++) for(int l=1;l<=ex[i][k];l++){ int idx=r%PK[k][l]; if(!touched[k][l][idx]){ touched[k][l][idx]=1; ustk[usp++]=k; ustk[usp++]=l; ustk[usp++]=idx; } }
    dfs(i+1,&N,cov+g[a]);
    while(usp>mark){ int idx=ustk[--usp], l=ustk[--usp], k=ustk[--usp]; touched[k][l][idx]=0; }
    if(best==phiM) break;
  }
  free(g); free(ord);
  (void)d;
}

int main(int argc,char**argv){
  int lo=atoi(argv[1]), hi=atoi(argv[2]); nodecap = argc>3 ? atoll(argv[3]) : 0;
  for(M=lo|1; M<=hi; M+=2){
    if(M<3) continue;
    int t=M; np=0; for(int p=3;p*p<=t;p+=2) if(t%p==0){ P[np]=p; AE[np]=0; while(t%p==0){t/=p;AE[np]++;} np++; } if(t>1){P[np]=t;AE[np]=1;np++;}
    for(int k=0;k<np;k++){ PK[k][0]=1; for(int l=1;l<=AE[k];l++) PK[k][l]=PK[k][l-1]*P[k];
      for(int l=1;l<=AE[k];l++) touched[k][l]=calloc(PK[k][l],1); repk[k]=calloc(PK[k][AE[k]],1); }
    for(int l=0;l<24;l++) seenkey[l]=calloc(M+1,1);
    int *unit=malloc(sizeof(int)*M); phiM=0;
    for(int x=1;x<M;x++) if(gcdi(x,M)==1) unit[phiM++]=x;
    W=(phiM+63)/64; if(W>MAXW){fprintf(stderr,"too big %d\n",M); return 1;}
    nd=0; int hasM=!isprime(M);
    for(int d=2; d<M; d++) if(M%d==0 && !isprime(d)) dv[nd++]=d;
    for(int i=0;i<nd;i++){ int d=dv[i],ph=0; for(int x=1;x<=d;x++) if(gcdi(x,d)==1) ph++; ncos[i]=ph; sz[i]=phiM/ph; }
    for(int a=1;a<nd;a++){int d=dv[a],nc=ncos[a],s=sz[a],b=a-1; while(b>=0 && (sz[b]<s || (sz[b]==s && dv[b]>d))){dv[b+1]=dv[b];ncos[b+1]=ncos[b];sz[b+1]=sz[b];b--;} dv[b+1]=d;ncos[b+1]=nc;sz[b+1]=s;}
    for(int i=0;i<nd;i++){
      int d=dv[i]; for(int k=0;k<np;k++){ int e=0,x=d; while(x%P[k]==0){x/=P[k];e++;} ex[i][k]=e; }
      cosr[i]=malloc(sizeof(int)*ncos[i]); cosb[i]=calloc(ncos[i],sizeof(bs));
      int c=0; for(int r=1;r<d;r++) if(gcdi(r,d)==1) cosr[i][c++]=r;
      int *map=malloc(sizeof(int)*d); for(int r=0;r<d;r++) map[r]=-1; for(int j=0;j<c;j++) map[cosr[i][j]]=j;
      for(int u=0;u<phiM;u++){ int j=map[unit[u]%d]; cosb[i][j].b[u>>6]|=1ULL<<(u&63); }
      free(map);
    }
    suffix[nd]=0; for(int i=nd-1;i>=0;i--) suffix[i]=suffix[i+1]+sz[i];
    best=-1; nodes=0; aborted=0; usp=0; bs C; memset(&C,0,sizeof C);
    if(nd>0) dfs(0,&C,0); else best=0;
    if(aborted) printf("%d CAP nodes=%lld\n", M, nodes);
    else {
      int u = hasM ? phiM-best-(best<phiM?1:0) : phiM-best;
      printf("%d %d nodes=%lld w:", M, u, nodes);
      for(int i=0;i<nd;i++) printf(" %d:%d", dv[i], best_r[i]);
      printf("\n");
    }
    fflush(stdout);
    for(int i=0;i<nd;i++){ free(cosr[i]); free(cosb[i]); }
    for(int k=0;k<np;k++){ for(int l=1;l<=AE[k];l++) free(touched[k][l]); free(repk[k]); }
    for(int l=0;l<24;l++) free(seenkey[l]);
    free(unit);
  }
  return 0;
}
