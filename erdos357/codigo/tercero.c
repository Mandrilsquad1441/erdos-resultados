// own engine for #357: only necessary conditions R1,R2 (no forced-run rule). last term must equal N.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,N; static unsigned char Dset[4096]; static int P[64],s[64]; static long nodes,found; static int mode;
static int kids(int j,int*out){ // admissible next terms after prefix of length j
  int r=n-j; static __thread int dummy; (void)dummy; unsigned char B[300]; memset(B,0,sizeof B); int m=3*N+1;
  for(int a=0;a<=j;a++){ const unsigned char*q=Dset+(P[j]-P[a]); for(int b=0;b<m;b++) B[b]|=q[b]; }
  int lo=(j?s[j]:0)+1,k=0; if(r==1){ if(N>=lo&&!Dset[N]&&!B[N]) out[k++]=N; return k; }
  unsigned char L[100]; memset(L,0,sizeof L); if(Dset[N]) return 0; L[N]=1;
  for(int u=N-1;u>=lo;u--) if(!Dset[u]){ int best=0; for(int w=u+1;w<=N;w++) if(L[w]>best && !Dset[u+w]) best=L[w]; L[u]=best?best+1:0; }
  for(int x=lo;x<N;x++) if(!Dset[x]&&!B[x]&&L[x]>=r){ int ok=0;
    for(int v=x+1;v<=N&&!ok;v++) if(L[v]>=r-1&&!B[x+v]){ if(r==2){ok=(v==N);continue;}
      for(int w=v+1;w<=N;w++) if(L[w]>=r-2&&!Dset[v+w]&&!B[x+v+w]){ok=1;break;} }
    if(ok) out[k++]=x; }
  return k; }
static void push(int j,int x){ s[j+1]=x; P[j+1]=P[j]+x; for(int a=0;a<=j;a++) Dset[P[j+1]-P[a]]=1; }
static void pop(int j){ for(int a=0;a<=j;a++) Dset[P[j+1]-P[a]]=0; }
static void go(int j){ nodes++; if(j==n){ found++; return; } int c[100],k=kids(j,c);
  for(int i=0;i<k;i++){ push(j,c[i]); go(j+1); pop(j); if(found&&mode) return; } }
int main(int ac,char**av){ n=atoi(av[1]); N=atoi(av[2]);
  if(ac==3){ // list depth-2 tasks
    int a[100],ka=kids(0,a); for(int i=0;i<ka;i++){ push(0,a[i]); int b[100],kb=kids(1,b); for(int t=0;t<kb;t++) printf("%d %d\n",a[i],b[t]); pop(0);} return 0; }
  if(!strcmp(av[3],"all")||!strcmp(av[3],"first")){ mode=av[3][0]=='f'; go(0); printf("n=%d N=%d nodes=%ld found=%ld\n",n,N,nodes,found); return 0; }
  int a,b; while(scanf("%d %d",&a,&b)==2){ nodes=found=0; push(0,a); push(1,b); go(2); pop(1); pop(0); printf("%d %d %ld %ld\n",a,b,nodes,found); fflush(stdout);} }
