/* minmono_lr.c -- exact A(n;k): the least number of monochromatic k-term arithmetic progressions
   (a, a+d, ..., a+(k-1)d with a>=1, d>=1, a+(k-1)d<=n; each counted once) over all 2-colourings of {1..n}.

   Method: for n = 1, 2, ... and target t = A(n-1), A(n-1)+1, ... (A is non-decreasing in n, because the
   restriction of a colouring of [n] to [n-1] has no more monochromatic progressions) a depth-first search
   colours 1, 2, ..., n in this order and looks for a colouring with at most t monochromatic k-APs.
   The first t for which one exists is A(n). Position 1 gets colour 0 (colour-swap symmetry).

   Pruning uses only lower bounds on the final count of any completion of the current prefix 1..pos:
   (B1) cnt + F + A[n-pos] <= t, where
        cnt = monochromatic k-APs inside 1..pos,
        F   = sum over q>pos of min(w[0][q], w[1][q]),  w[c][q] = number of (k-1)-term APs of colour c
              inside 1..pos whose next term is q (whatever colour q gets, it completes that many k-APs;
              these k-APs have exactly one term >pos),
        A[n-pos] = already computed minimum for an interval of n-pos integers (k-APs inside pos+1..n).
        The three families are pairwise disjoint.
   (B2) S[j] + A[n-j] <= t for every j, where S[j] = number of monochromatic k-APs found so far whose
        first term is <= j: these are not inside j+1..n, and that interval contains at least A[n-j] others.

   Output line: n A(n) nodes seconds witness-colouring.   Usage: minmono_lr k nmax [seconds-limit]   */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAXN 160
static int K,n,t,found;
static int col[MAXN+2], wit[MAXN+2], A[MAXN+2], S[MAXN+2];
static int w[2][MAXN+2];
static int fst[2][MAXN+2][MAXN];   /* first terms of the (k-1)-APs counted in w[c][q] */
static long long nodes;

static void dfs(int pos,int cnt,int F){
  if(pos>n){ found=1; memcpy(wit,col,sizeof(col)); return; }
  nodes++;
  for(int c=0;c<2;c++){
    if(pos==1&&c==1) break;
    int nc=cnt+w[c][pos];
    int nF=F-(w[0][pos]<w[1][pos]?w[0][pos]:w[1][pos]);
    if(nc+nF+A[n-pos]>t) continue;                                   /* (B1) before lookahead update */
    int ok=1;
    for(int i=0;i<w[c][pos];i++){ int a=fst[c][pos][i]; for(int j=a;j<=n;j++) S[j]++; }
    if(w[c][pos]) for(int j=1;j<=pos;j++) if(S[j]+A[n-j]>t){ ok=0; break; }   /* (B2) */
    if(ok){
      col[pos]=c;
      int touched[MAXN], nt=0;
      for(int d=1; pos+d<=n && pos-(K-2)*d>=1; d++){
        int same=1;
        for(int j=1;j<=K-2;j++) if(col[pos-j*d]!=c){ same=0; break; }
        if(same){ int q=pos+d; if(w[c][q]<w[1-c][q]) nF++; fst[c][q][w[c][q]++]=pos-(K-2)*d; touched[nt++]=q; }
      }
      if(nc+nF+A[n-pos]<=t) dfs(pos+1,nc,nF);                        /* (B1) */
      for(int i=0;i<nt;i++) w[c][touched[i]]--;
    }
    for(int i=0;i<w[c][pos];i++){ int a=fst[c][pos][i]; for(int j=a;j<=n;j++) S[j]--; }
    if(found) return;
  }
}
static int count_mono(const int*c,int n){ int r=0;
  for(int a=1;a<=n;a++) for(int d=1;a+(K-1)*d<=n;d++){ int s=1; for(int j=1;j<K;j++) if(c[a+j*d]!=c[a]){s=0;break;} r+=s; }
  return r; }
int main(int argc,char**argv){
  if(argc<3){ fprintf(stderr,"usage: %s k nmax [seconds]\n",argv[0]); return 2; }
  K=atoi(argv[1]); int nmax=atoi(argv[2]); double lim=argc>3?atof(argv[3]):1e18; A[0]=0;
  if(K<3||nmax>MAXN) return 2;
  clock_t start=clock();
  for(n=1;n<=nmax;n++){
    clock_t t0=clock(); long long tot=0;
    for(t=A[n-1];;t++){ found=0; nodes=0; memset(w,0,sizeof(w)); memset(S,0,sizeof(S)); dfs(1,0,0); tot+=nodes; if(found) break; }
    A[n]=t;
    if(count_mono(wit,n)!=t){ printf("WITNESS MISMATCH at n=%d\n",n); return 1; }
    printf("%d %d %lld %.1f ",n,t,tot,(double)(clock()-t0)/CLOCKS_PER_SEC);
    for(int i=1;i<=n;i++) putchar('0'+wit[i]); printf("\n"); fflush(stdout);
    if((double)(clock()-start)/CLOCKS_PER_SEC>lim) break;
  }
  return 0;
}
