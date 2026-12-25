// max subset of a point patch with no K points having all C(K,2) distances distinct ("rainbow K-set").
// usage: rk K T R   T=0 square [0,R)^2, T=1 triangular hexagon radius R, T=2 regular R-gon (+centre if argv[4])
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MX 200
int N,K,px[MX],py[MX],D[MX][MX],best,cur[MX],bestset[MX]; long nodes;
// does adding x create a rainbow K-set? search for (K-1)-subset of cur forming rainbow with x
int used[100000]; int stamp;
static int ext(int n,int x,int *sel,int ns,int start,int *dl,int nd){
  if(ns==K-1) return 1;
  for(int i=start;i<n;i++){ int c=cur[i]; int ok=1; int nd2=nd; int tmp[16];
    // new distances: c-x, c-sel[*]
    int cnt=0; tmp[cnt++]=D[c][x]; for(int j=0;j<ns;j++) tmp[cnt++]=D[c][sel[j]];
    for(int a=0;a<cnt&&ok;a++){ for(int b=0;b<a;b++) if(tmp[a]==tmp[b]){ok=0;break;} for(int b=0;b<nd&&ok;b++) if(dl[b]==tmp[a]) ok=0; }
    if(!ok) continue;
    for(int a=0;a<cnt;a++) dl[nd2++]=tmp[a];
    sel[ns]=c; if(ext(n,x,sel,ns+1,i+1,dl,nd2)) return 1;
  } return 0; }
int okadd(int n,int x){ int sel[8],dl[64]; return !ext(n,x,sel,0,0,dl,0); }
void rec(int n,int next){ nodes++;
  if(n>best){best=n;memcpy(bestset,cur,sizeof(int)*n);fprintf(stderr,"  best %d\n",best);}
  for(int x=next;x<N;x++){ if(n+(N-x)<=best) return; if(okadd(n,x)){cur[n]=x;rec(n+1,x+1);} } }
int main(int argc,char**argv){K=atoi(argv[1]);int T=atoi(argv[2]);int R=atoi(argv[3]);
  if(T==0){for(int x=0;x<R;x++)for(int y=0;y<R;y++){px[N]=x;py[N]=y;N++;}}
  else if(T==1){for(int a=-R;a<=R;a++)for(int b=-R;b<=R;b++){int c=-a-b; if(abs(c)<=R){px[N]=a;py[N]=b;N++;}}}
  if(T==2){ N=R; for(int i=0;i<N;i++)for(int j=0;j<N;j++){int d=abs(i-j); D[i][j]=d<R-d?d:R-d;} if(argc>4){ for(int i=0;i<N;i++) D[i][N]=D[N][i]=1000; N++; } }
  else for(int i=0;i<N;i++)for(int j=0;j<N;j++){int dx=px[i]-px[j],dy=py[i]-py[j];D[i][j]=T==0?dx*dx+dy*dy:dx*dx+dx*dy+dy*dy;}
  rec(0,0);printf("K=%d T=%d R=%d N=%d max=%d nodes=%ld:",K,T,R,N,best,nodes);for(int i=0;i<best;i++) if(T==2) printf(" %d",bestset[i]); else printf(" (%d,%d)",px[bestset[i]],py[bestset[i]]);printf("\n");
}
