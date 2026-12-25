// randomized local search (heuristic, lower bounds only): large subsets of the radius-R triangular hexagon
// with no rainbow K-subset. usage: ls K R seconds seed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int N,K,R,px[128],py[128],D[128][128],in[128],cur[128],n;
static int ext(int x,int *sel,int ns,int start,int *dl,int nd){
  if(ns==K-1) return 1;
  for(int i=start;i<n;i++){ int c=cur[i]; int ok=1; int tmp[8],cnt=0; tmp[cnt++]=D[c][x]; for(int j=0;j<ns;j++) tmp[cnt++]=D[c][sel[j]];
    for(int a=0;a<cnt&&ok;a++){ for(int b=0;b<a;b++) if(tmp[a]==tmp[b]){ok=0;break;} for(int b=0;b<nd&&ok;b++) if(dl[b]==tmp[a]) ok=0; }
    if(!ok) continue; int nd2=nd; for(int a=0;a<cnt;a++) dl[nd2++]=tmp[a];
    sel[ns]=c; if(ext(x,sel,ns+1,i+1,dl,nd2)) return 1; } return 0; }
int canadd(int x){int sel[8],dl[64];return !ext(x,sel,0,0,dl,0);}
int main(int argc,char**argv){K=atoi(argv[1]);R=atoi(argv[2]);int secs=atoi(argv[3]);srandom(atoi(argv[4]));
  for(int a=-R;a<=R;a++)for(int b=-R;b<=R;b++){int c=-a-b; if(abs(c)<=R){px[N]=a;py[N]=b;N++;}}
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){int dx=px[i]-px[j],dy=py[i]-py[j];D[i][j]=dx*dx+dx*dy+dy*dy;}
  int best=0; time_t t0=time(0); int perm[128];
  while(time(0)-t0<secs){
    // perturb: remove a few random points
    int rem=n? 1+random()%4:0; for(int r=0;r<rem&&n>0;r++){int i=random()%n; in[cur[i]]=0; cur[i]=cur[--n];}
    for(int i=0;i<N;i++)perm[i]=i; for(int i=N-1;i>0;i--){int j=random()%(i+1);int t=perm[i];perm[i]=perm[j];perm[j]=t;}
    for(int i=0;i<N;i++){int x=perm[i]; if(!in[x]&&canadd(x)){in[x]=1;cur[n++]=x;}}
    if(n>best){best=n;printf("best %d:",best);for(int i=0;i<N;i++) if(in[i]) printf(" (%d,%d)",px[i],py[i]);printf("\n");fflush(stdout);}
    if(n<best-3 && random()%50==0){ /* keep going; mild restarts */ }
  } return 0; }
