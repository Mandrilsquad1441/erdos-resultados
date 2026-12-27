// Program A: exact u(M) for odd M (OEIS A399152, u(2n+1) = a(n)) via the unit-group reduction.
// Unit reduction (section 4 of the write-up): u(M) = phi(M) - c(M), where c(M) is the largest number of units of Z/M
// covered by choosing one unit class r_d mod d for every composite divisor d of M (prime divisors
// take the class 0, which covers exactly the non-units).  The class mod M itself covers one unit and
// is added at the end.  Branch and bound over the composite divisors d < M, sorted by decreasing coset
// size phi(M)/phi(d); bound = covered + sum over remaining d of the best single-coset gain.
// Symmetry: multiplying every class by a unit u with u = 1 mod L (L = lcm of the divisors already
// fixed) fixes the chosen cosets, so for the next divisor d only one unit residue per class mod
// gcd(d, L) is tried (one residue in total for the first divisor).
// Usage: programa_A lo hi   -> lines "M u nodes=N w: d:r ..." (r = class of composite d < M).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXW 2048  // up to 131072 units
typedef struct { uint64_t b[MAXW]; } bs;
static int W; // words used
static int M, phiM, nd;
static int dv[64], sz[64], ncos[64];
static int *cosr[64];      // unit residues mod d
static bs *cosb[64];       // coset bitsets
static int best, cur_r[64], best_r[64];
static long long nodes;
static int suffix[65]; static int Lc[65];
static inline int pc(const bs*a){int s=0; for(int i=0;i<W;i++) s+=__builtin_popcountll(a->b[i]); return s;}
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static int isprime(int x){ if(x<2) return 0; for(int q=2;q*q<=x;q++) if(x%q==0) return 0; return 1; }

static void dfs(int i, const bs *C, int cov){
  nodes++;
  if(cov>best){ best=cov; memcpy(best_r,cur_r,sizeof(int)*nd); }
  if(i==nd) return;
  if(cov+suffix[i]<=best) return;
  if(best==phiM) return;
  if(i+1<nd){ // stronger bound: sum over remaining divisors of best single-coset gain
    int ub=cov;
    for(int j=i;j<nd;j++){
      int bg=0; int nj=ncos[j];
      for(int k=0;k<nj;k++){ int s=0; const uint64_t *cb=cosb[j][k].b; for(int w=0;w<W;w++) s+=__builtin_popcountll(cb[w]&~C->b[w]); if(s>bg){bg=s; if(bg==sz[j]) break;} }
      ub+=bg;
    }
    if(ub<=best) return;
  }
  int n = ncos[i];
  int gg = gcd(dv[i], Lc[i]);
  char *seen = calloc(gg+1,1);
  // compute gains for all cosets of divisor i, try in decreasing gain order
  int *g=malloc(sizeof(int)*ncos[i]); int *ord=malloc(sizeof(int)*ncos[i]);
  int m=0;
  for(int j=0;j<n;j++){
    int jj = j; { int cls = cosr[i][j] % gg; if(seen[cls]) continue; seen[cls]=1; }
    bs t; int s=0; for(int w=0;w<W;w++){ t.b[w]=cosb[i][jj].b[w]&~C->b[w]; s+=__builtin_popcountll(t.b[w]); }
    g[m]=s; ord[m]=jj; m++;
  }
  // sort by gain desc (insertion)
  free(seen);
  for(int a=1;a<m;a++){int x=ord[a],y=g[a],b=a-1; while(b>=0&&g[b]<y){g[b+1]=g[b];ord[b+1]=ord[b];b--;} g[b+1]=y;ord[b+1]=x;}
  int lastg=-1;
  for(int a=0;a<m;a++){
    if(cov+g[a]+suffix[i+1]<=best) break;
    int jj=ord[a];
    bs N; for(int w=0;w<W;w++) N.b[w]=C->b[w]|cosb[i][jj].b[w];
    cur_r[i]=cosr[i][jj];
    { int l=Lc[i]/gcd(Lc[i],dv[i])*dv[i]; Lc[i+1]=l; }
    dfs(i+1,&N,cov+g[a]);
    if(best==phiM) break;
  }
  free(g); free(ord);
}

int main(int argc,char**argv){
  int lo=atoi(argv[1]), hi=atoi(argv[2]);
  for(M=lo; M<=hi; M+=2){
    if(M%2==0) continue;
    // units
    int *unit=malloc(sizeof(int)*M); int *idx=malloc(sizeof(int)*M); phiM=0;
    for(int x=0;x<M;x++){ idx[x]=-1; if(gcd(x,M)==1){ idx[x]=phiM; unit[phiM++]=x; } }
    if(M==1){continue;}
    W=(phiM+63)/64; if(W>MAXW){fprintf(stderr,"too big %d\n",M); return 1;}
    // composite divisors excluding M itself
    nd=0; int hasM = !isprime(M);
    for(int d=2; d<M; d++) if(M%d==0 && !isprime(d)) { dv[nd++]=d; }
    // sort by coset size desc = phi(d) asc
    for(int i=0;i<nd;i++){ int d=dv[i]; int ph=0; for(int x=1;x<=d;x++) if(gcd(x,d)==1) ph++; ncos[i]=ph; sz[i]=phiM/ph; }
    for(int a=1;a<nd;a++){int d=dv[a],nc=ncos[a],s=sz[a],b=a-1; while(b>=0 && (sz[b]<s || (sz[b]==s && dv[b]>d))){dv[b+1]=dv[b];ncos[b+1]=ncos[b];sz[b+1]=sz[b];b--;} dv[b+1]=d;ncos[b+1]=nc;sz[b+1]=s;}
    for(int i=0;i<nd;i++){
      int d=dv[i]; cosr[i]=malloc(sizeof(int)*ncos[i]); cosb[i]=calloc(ncos[i],sizeof(bs));
      int c=0; for(int r=1;r<d;r++) if(gcd(r,d)==1) cosr[i][c++]=r; // r=1 first
      int *map=malloc(sizeof(int)*d); for(int r=0;r<d;r++) map[r]=-1; for(int j=0;j<c;j++) map[cosr[i][j]]=j;
      for(int k=0;k<phiM;k++){ int j=map[unit[k]%d]; cosb[i][j].b[k>>6]|=1ULL<<(k&63); }
      free(map);
    }
    suffix[nd]=0; for(int i=nd-1;i>=0;i--) suffix[i]=suffix[i+1]+sz[i];
    best=-1; nodes=0; bs C; memset(&C,0,sizeof C);
    Lc[0]=1; if(nd>0) dfs(0,&C,0); else best=0;
    int u;
    if(hasM){ u = phiM - best - (best<phiM ? 1:0); }
    else u = phiM - best; // M prime: no composite divisor
    printf("%d %d nodes=%lld w:", M, u, nodes);
    for(int i=0;i<nd;i++) printf(" %d:%d", dv[i], best_r[i]);
    printf("\n"); fflush(stdout);
    for(int i=0;i<nd;i++){ free(cosr[i]); free(cosb[i]); }
    free(unit); free(idx);
  }
  return 0;
}
