// Graphs on n<=64 vertices invariant under a permutation group given by generators (file):
// exhaustive over unions of edge orbits; report K4-free graphs with no triangle-free induced K-set.
// usage: gs64 genfile K maxprint [maxorbits=33]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n,K; static u64 adj[64];
static int found;
static void dfs(u64 S,int size,u64 cand){
  if(found) return;
  if(size==K){found=1;return;}
  while(cand){ if(size+__builtin_popcountll(cand)<K) return;
    int v=__builtin_ctzll(cand); cand&=cand-1;
    u64 f=0, t=S&adj[v]; while(t){int a=__builtin_ctzll(t); t&=t-1; f|=adj[a];} f&=adj[v];
    dfs(S|(1ULL<<v),size+1,cand&~f);
    if(found) return;
  }
}
static int hasTF(void){ found=0; u64 all=(n==64)?~0ULL:((1ULL<<n)-1); dfs(0,0,all); return found; }
static int hasK4(void){ for(int u=0;u<n;u++){u64 t=adj[u]>>(u+1)<<(u+1); if(u==63)t=0; while(t){int v=__builtin_ctzll(t);t&=t-1; u64 c=adj[u]&adj[v]; u64 q=c; while(q){int a=__builtin_ctzll(q);q&=q-1; if(adj[a]&c) return 1;}}} return 0;}
static int norb; static short ou[2048][2100],ov[2048][2100]; static int olen[2048];
static void setorb(int o){ for(int i=0;i<olen[o];i++){int u=ou[o][i],v=ov[o][i]; adj[u]^=1ULL<<v;adj[v]^=1ULL<<u;} }
static int par[4096]; static int FIND(int x){while(par[x]!=x)x=par[x];return x;}
int main(int argc,char**argv){ K=atoi(argv[2]); int maxp=atoi(argv[3]); int maxo=argc>4?atoi(argv[4]):33;
  FILE*f=fopen(argv[1],"r"); int g; if(fscanf(f,"%d %d",&n,&g)!=2)return 2; static int perm[16][64]; for(int a=0;a<g;a++)for(int i=0;i<n;i++)if(fscanf(f,"%d",&perm[a][i])!=1)return 2; fclose(f);
  for(int i=0;i<4096;i++)par[i]=i;
  #define ID(u,v) ((u)<(v)?(u)*64+(v):(v)*64+(u))
  for(int a=0;a<g;a++)for(int u=0;u<n;u++)for(int v=u+1;v<n;v++){int x=FIND(ID(u,v)),y=FIND(ID(perm[a][u],perm[a][v])); if(x!=y)par[x]=y;}
  static int oid[4096]; for(int i=0;i<4096;i++)oid[i]=-1; norb=0;
  for(int u=0;u<n;u++)for(int v=u+1;v<n;v++){int r=FIND(ID(u,v)); if(oid[r]<0){oid[r]=norb; olen[norb]=0; norb++;} int o=oid[r]; ou[o][olen[o]]=u; ov[o][olen[o]]=v; olen[o]++;}
  if(norb>maxo){ printf("n=%d orbits=%d too many\n",n,norb); return 0; }
  memset(adj,0,sizeof adj); long cnt=0; u64 tot=1ULL<<norb, prev=0;
  for(u64 gI=1;gI<tot;gI++){ u64 gray=gI^(gI>>1); int o=__builtin_ctzll(gray^prev); setorb(o); prev=gray;
    int bad=0; for(int u=0;u<n;u++) if(__builtin_popcountll(adj[u])>K-1){bad=1;break;} if(bad) continue;
    if(hasK4()) continue;
    if(!hasTF()){ cnt++; if(cnt<=maxp){ printf("n=%d alpha_tri<=%d edges:",n,K-1); for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(adj[i]>>j&1)printf(" %d-%d",i,j); printf("\n"); fflush(stdout);} } }
  printf("n=%d orbits=%d K=%d found=%ld\n",n,norb,K,cnt); return 0; }
