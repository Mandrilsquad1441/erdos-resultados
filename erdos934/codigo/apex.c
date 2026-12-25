// apex.c: given a graph (n m + edges), max degree D, target t: search for s pairwise-disjoint edges to delete and a new vertex X
// joined to their 2s endpoints so that all edge pairs stay at endpoint distance <= t-1. Tries random s-sets. usage: apex file D t s tries seed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 512
#define W 8
#define MAXM 4096
typedef struct { uint64_t w[W]; } bs;
static int n,m,D,t; static int eu[MAXM],ev[MAXM],alive[MAXM]; static int nb[MAXN][16],deg[MAXN]; static bs B[2][MAXN],A[MAXN];
static uint64_t rs; static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static long cost(int nn,int mm){
  for(int v=0;v<nn;v++)deg[v]=0;
  for(int i=0;i<mm;i++) if(alive[i]){ nb[eu[i]][deg[eu[i]]++]=ev[i]; nb[ev[i]][deg[ev[i]]++]=eu[i]; }
  for(int v=0;v<nn;v++){ memset(&A[v],0,sizeof(bs)); for(int q=0;q<deg[v];q++){int u=nb[v][q]; A[v].w[u>>6]|=1ULL<<(u&63);} B[0][v]=A[v]; B[0][v].w[v>>6]|=1ULL<<(v&63); }
  int cur=0;
  for(int r=2;r<=t-1;r++){ for(int v=0;v<nn;v++){ bs x=B[cur][v]; for(int q=0;q<deg[v];q++){ bs*y=&B[cur][nb[v][q]]; for(int p=0;p<W;p++) x.w[p]|=y->w[p]; } B[1-cur][v]=x; } cur=1-cur; }
  long bad=0;
  for(int i=0;i<mm;i++) if(alive[i]){ bs c; for(int q=0;q<W;q++) c.w[q]=~(B[cur][eu[i]].w[q]|B[cur][ev[i]].w[q]);
    for(int q=0;q<W;q++){ int lo=q*64; if(nn<=lo) c.w[q]=0; else if(nn<lo+64) c.w[q]&=((1ULL<<(nn-lo))-1); }
    for(int q=0;q<W;q++){ uint64_t x=c.w[q]; while(x){ int z=q*64+__builtin_ctzll(x); x&=x-1; for(int p=0;p<W;p++) bad+=__builtin_popcountll(A[z].w[p]&c.w[p]); if(bad) return bad; } } }
  return bad; }
int main(int argc,char**argv){ FILE*f=fopen(argv[1],"r"); D=atoi(argv[2]); t=atoi(argv[3]); int s=atoi(argv[4]); long tries=atol(argv[5]); rs=strtoull(argv[6],0,10)*2654435761ULL+1234567;
  char line[256]; n=-1; int c=0; while(fgets(line,sizeof line,f)){ if(line[0]=='#')continue; int a,b; if(sscanf(line,"%d %d",&a,&b)!=2)continue; if(n<0){n=a;m=b;continue;} eu[c]=a;ev[c]=b;alive[c]=1;c++; }
  if(cost(n,m)!=0){fprintf(stderr,"input not admissible\n");return 2;}
  for(long tr=0;tr<tries;tr++){ int pick[8]; int used[MAXN]; memset(used,0,sizeof used); int ok=1;
    for(int i=0;i<s;i++){ int e=rnd()%m; if(used[eu[e]]||used[ev[e]]){ok=0;break;} used[eu[e]]=used[ev[e]]=1; pick[i]=e; }
    if(!ok)continue;
    for(int i=0;i<s;i++){ alive[pick[i]]=0; eu[m+2*i]=n; ev[m+2*i]=eu[pick[i]]; eu[m+2*i+1]=n; ev[m+2*i+1]=ev[pick[i]]; alive[m+2*i]=alive[m+2*i+1]=1; }
    long cc=cost(n+1,m+2*s);
    if(cc==0){ fprintf(stderr,"FOUND after %ld tries\n",tr); printf("%d %d\n",n+1,m+s); for(int i=0;i<m+2*s;i++) if(alive[i]) printf("%d %d\n",eu[i],ev[i]); return 0; }
    for(int i=0;i<s;i++){ alive[pick[i]]=1; alive[m+2*i]=alive[m+2*i+1]=0; }
  }
  fprintf(stderr,"none in %ld tries\n",tries); return 1; }
