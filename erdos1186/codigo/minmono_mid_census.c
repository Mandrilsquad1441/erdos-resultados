/* minmono_mid.c -- second, separately written program for A(n;k), the least number of monochromatic
   k-term arithmetic progressions in a 2-colouring of {1..n}.
   Different search tree from minmono_lr.c: the coloured positions always form an interval [lo..hi] that
   starts at the middle of [1..n] and grows by one position alternately to the right and to the left
   (when one side is exhausted, only the other side grows).
   For a target T the search looks for a colouring with at most T monochromatic k-APs. Bound used at a node:
        done + forced + A[lo-1] + A[n-hi] <= T
   done   = monochromatic k-APs with all terms in [lo..hi];
   forced = sum over uncoloured q of min(ext[0][q], ext[1][q]), where ext[c][q] is the number of
            (k-1)-term APs of colour c inside [lo..hi] which together with q form a k-term AP
            (q is then the term just after the last one or just before the first one);
   A[lo-1], A[n-hi]: minima, computed earlier by this same program, for the two uncoloured intervals.
   The four families of progressions are pairwise disjoint, so the bound is valid.
   A(n) >= A(n-1), so T runs from A(n-1) upwards.   Usage: minmono_mid k nmax [seconds-limit]          */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define NN 160
static int k,n,T,hit; static signed char colr[NN+2]; static signed char best[NN+2];
static int ext[2][NN+2]; static int Amin[NN+2]; static unsigned long long visited;
static int countmode=0; static unsigned long long hist[1024];

static int forced_sum(int lo,int hi){ int f=0;
  for(int q=1;q<lo;q++) f += ext[0][q]<ext[1][q]?ext[0][q]:ext[1][q];
  for(int q=hi+1;q<=n;q++) f += ext[0][q]<ext[1][q]?ext[0][q]:ext[1][q];
  return f; }

/* colour position x (x==hi+1 or x==lo-1) with c; returns number of ext entries changed, stored in undo[] */
static int place(int x,int c,int lo,int hi,int right,int*undo){
  int m=0; colr[x]=(signed char)c;
  /* (k-1)-APs of colour c that contain x and lie in the new interval: x is an end term */
  int step = right ? -1 : 1;           /* direction from x into the interval */
  for(int d=1;;d++){
    int far = x + step*(k-2)*d;        /* other end of the (k-1)-AP */
    if(far<lo-(right?0:1) || far>hi+(right?1:0)) break;
    if(far<1||far>n) break;
    int mono=1;
    for(int j=1;j<=k-2;j++) if(colr[x+step*j*d]!=c){ mono=0; break; }
    if(!mono) continue;
    int q1 = x - step*d;               /* beyond x, outside the interval on x's side */
    int q2 = far + step*d;             /* beyond the far end */
    if(q1>=1&&q1<=n){ ext[c][q1]++; undo[m++]=q1; }
    int nlo = right?lo:x, nhi = right?x:hi;
    if(q2>=1&&q2<=n&&(q2<nlo||q2>nhi)){ ext[c][q2]++; undo[m++]=q2; }
  }
  return m;
}
static void grow(int lo,int hi,int done,int turn){
  if(hit) return;
  if(lo==1&&hi==n){ if(countmode){ hist[done]++; return; } hit=1; memcpy(best,colr,sizeof(colr)); return; }
  visited++;
  int right;
  if(hi==n) right=0; else if(lo==1) right=1; else right=turn;
  int x = right?hi+1:lo-1;
  for(int c=0;c<2&&!hit;c++){
    int nd = done + ext[c][x];
    int undo[2*NN]; int m=place(x,c,lo,hi,right,undo);
    int nlo=right?lo:x, nhi=right?x:hi;
    if(nd + forced_sum(nlo,nhi) + Amin[nlo-1] + Amin[n-nhi] <= T) grow(nlo,nhi,nd,!turn);
    for(int i=0;i<m;i++) ext[c][undo[i]]--;
    colr[x]=-1;
  }
}
static int recount(void){ int r=0;
  for(int d=1;(k-1)*d<n;d++) for(int a=1;a+(k-1)*d<=n;a++){ int j=1; while(j<k&&best[a+j*d]==best[a]) j++; if(j==k) r++; }
  return r; }
int main(int argc,char**argv){
  if(argc<3) return 2;
  k=atoi(argv[1]); int nmax=atoi(argv[2]); double lim=argc>3?atof(argv[3]):1e18;
  if(k<3||nmax>NN) return 2;
  Amin[0]=0; clock_t s0=clock();
  for(n=1;n<=nmax;n++){
    clock_t c0=clock(); unsigned long long all=0; int mid=(n+1)/2;
    for(T=Amin[n-1];;T++){
      hit=0; visited=0; memset(ext,0,sizeof(ext)); memset(colr,-1,sizeof(colr));
      colr[mid]=0;                      /* colour-swap symmetry */
      if(n==1){ hit=1; memcpy(best,colr,sizeof(colr)); }
      else grow(mid,mid,0,1);
      all+=visited; if(hit) break;
    }
    Amin[n]=T;
    if(recount()!=T){ printf("RECOUNT FAILS n=%d\n",n); return 1; }
    printf("%d %d %llu %.1f ",n,T,all,(double)(clock()-c0)/CLOCKS_PER_SEC);
    for(int i=1;i<=n;i++) putchar('0'+best[i]); printf("\n"); fflush(stdout);
    if((double)(clock()-s0)/CLOCKS_PER_SEC>lim) break;
  }
  if(argc>5){ /* census: all colourings of [1..nc] with the middle position coloured 0 and at most Tc monochromatic k-APs */
    n=atoi(argv[4]); T=atoi(argv[5]); if(n>nmax) return 2;
    countmode=1; hit=0; memset(ext,0,sizeof(ext)); memset(colr,-1,sizeof(colr)); colr[(n+1)/2]=0;
    grow((n+1)/2,(n+1)/2,0,1);
    printf("census n=%d T=%d:",n,T); for(int i=0;i<=T;i++) if(hist[i]) printf(" cost%d:%llu",i,hist[i]); printf("\n");
  }
  return 0;
}
