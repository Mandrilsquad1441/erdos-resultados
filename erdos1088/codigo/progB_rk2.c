// Second, separately written exhaustive program: maximum subset of a triangular-lattice hexagon of radius R
// with no K points whose C(K,2) distances are pairwise distinct.
// Method: list every rainbow K-subset first (bit masks), order the points by distance from the centre,
// then include/exclude search; a point may be included only if it completes no listed rainbow set.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
int N,K,R,px[64],py[64],D[64][64];
u64 *bad[64]; int nb[64],cap[64]; long total;
int cmp(const void*a,const void*b){int i=*(int*)a,j=*(int*)b; int ni=px[i]*px[i]+px[i]*py[i]+py[i]*py[i],nj=px[j]*px[j]+px[j]*py[j]+py[j]*py[j]; if(ni!=nj) return ni-nj; if(px[i]!=px[j]) return px[i]-px[j]; return py[i]-py[j];}
int sel[8];
void gen(int k,int start){ // enumerate K-subsets in increasing index; prune as soon as a distance repeats
  if(k==K){ int mx=sel[K-1]; u64 m=0; for(int i=0;i<K-1;i++) m|=1ULL<<sel[i];
    if(nb[mx]==cap[mx]){cap[mx]=cap[mx]?2*cap[mx]:1024; bad[mx]=realloc(bad[mx],cap[mx]*sizeof(u64));}
    bad[mx][nb[mx]++]=m; total++; return; }
  for(int x=start;x<N;x++){ int ok=1;
    for(int i=0;i<k&&ok;i++){ int d=D[x][sel[i]];
      for(int j=0;j<i&&ok;j++) if(D[x][sel[j]]==d) ok=0;            // two new distances equal
      for(int a=0;a<k&&ok;a++)for(int b=a+1;b<k;b++) if(D[sel[a]][sel[b]]==d){ok=0;break;} } // new equals old
    if(ok){sel[k]=x;gen(k+1,x+1);} } }
int best; u64 bestmask; long nodes;
void go(int i,u64 mask,int cnt){ nodes++;
  if(cnt+(N-i)<=best) return;
  if(i==N){ best=cnt; bestmask=mask; return; }
  int ok=1; for(int t=0;t<nb[i];t++) if((bad[i][t]&mask)==bad[i][t]){ok=0;break;}
  if(ok) go(i+1,mask|(1ULL<<i),cnt+1);
  go(i+1,mask,cnt);
}
int main(int argc,char**argv){K=atoi(argv[1]);R=atoi(argv[2]); int qx[64],qy[64],ord[64],n=0;
  for(int a=-R;a<=R;a++)for(int b=-R;b<=R;b++){int c=-a-b; if(abs(c)<=R){px[n]=a;py[n]=b;ord[n]=n;n++;}}
  N=n; if(N>64){printf("too many points\n");return 1;}
  qsort(ord,N,sizeof(int),cmp); for(int i=0;i<N;i++){qx[i]=px[ord[i]];qy[i]=py[ord[i]];} memcpy(px,qx,sizeof(int)*N);memcpy(py,qy,sizeof(int)*N);
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){int dx=px[i]-px[j],dy=py[i]-py[j];D[i][j]=dx*dx+dx*dy+dy*dy;}
  gen(0,0); printf("K=%d R=%d N=%d rainbow %d-subsets: %ld\n",K,R,N,K,total);
  go(0,0,0); printf("maximum rainbow-free subset: %d (nodes %ld):",best,nodes); for(int i=0;i<N;i++) if(bestmask>>i&1) printf(" (%d,%d)",px[i],py[i]); printf("\n"); return 0; }
