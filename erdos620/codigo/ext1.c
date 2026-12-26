// One-vertex extensions of a circulant C_n(S) with alpha_tri = t:
// find A subset of Z_n, A triangle-free, such that every triangle-free t-set T of C_n has an edge inside T&A.
// Then C_n + new vertex joined to A is K4-free with alpha_tri <= t.   usage: ext1 n t d1 d2 ...
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint32_t u32;
static int n,t; static u32 adj[32]; static u32 *T; static long nT=0,capT=0;
static void enumT(u32 S,int size,u32 cand){
  if(size==t){ if(nT==capT){capT=capT?2*capT:1024;T=realloc(T,capT*sizeof(u32));} T[nT++]=S; return; }
  while(cand){ if(size+__builtin_popcount(cand)<t) return;
    int v=__builtin_ctz(cand); cand&=cand-1;
    u32 f=0,q=S&adj[v]; while(q){int a=__builtin_ctz(q);q&=q-1;f|=adj[a];} f&=adj[v];
    enumT(S|(1u<<v),size+1,cand&~f); }
}
static int hasEdge(u32 X){ u32 q=X; while(q){int a=__builtin_ctz(q);q&=q-1; if(adj[a]&X) return 1;} return 0; }
static int hasTri(u32 X){ u32 q=X; while(q){int a=__builtin_ctz(q);q&=q-1; u32 r=adj[a]&X; while(r){int b=__builtin_ctz(r);r&=r-1; if(adj[b]&r) return 1;}} return 0; }
int main(int argc,char**argv){ n=atoi(argv[1]); t=atoi(argv[2]);
  for(int i=3;i<argc;i++){int d=atoi(argv[i]); for(int v=0;v<n;v++){int w=(v+d)%n; adj[v]|=1u<<w; adj[w]|=1u<<v;}}
  enumT(0,0,(n==32)?0xffffffffu:((1u<<n)-1));
  // move-to-front heuristic list order
  long sol=0; u32 lim=(n==32)?0xffffffffu:((1u<<n)-1); long best=nT;
  for(u32 A=1;;A++){
    if(__builtin_popcount(A)<=t && !hasTri(A)){
      long i; for(i=0;i<nT;i++) if(!hasEdge(T[i]&A)) break;
      if(i==nT){ sol++; if(sol<=3){printf("A=");for(int v=0;v<n;v++)if(A>>v&1)printf("%d,",v);printf("\n");} }
      else if(i>0){ u32 x=T[i]; for(long j=i;j>0;j--)T[j]=T[j-1]; T[0]=x; }
    }
    if(A==lim) break;
  }
  printf("n=%d t=%d tf t-sets=%ld one-vertex extensions=%ld\n",n,t,nT,sol); return 0; }
