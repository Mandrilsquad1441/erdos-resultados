// For circulant graphs C_n(S): K4-free ones, find those with no triangle-free induced K-set (alpha_tri <= K-1).
// usage: circ n K [maxprint]   -- exhaustive over connection sets S subset {1..n/2}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n,K; static u64 adj[64];
static int found;
// exists triangle-free K-set containing S (vertex-transitive: caller forces vertex 0)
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
static int hasTF(void){ found=0; u64 all=(n==64)?~0ULL:((1ULL<<n)-1); dfs(1ULL,1,all&~1ULL); return found; }
static int hasK4(void){ // vertex-transitive: check K4 through vertex 0
  u64 N0=adj[0]; u64 t=N0; while(t){int v=__builtin_ctzll(t);t&=t-1; u64 c=N0&adj[v]; u64 q=c; while(q){int a=__builtin_ctzll(q);q&=q-1; if(adj[a]&c) return 1;}} return 0;}
int main(int argc,char**argv){ n=atoi(argv[1]);K=atoi(argv[2]); int maxp=argc>3?atoi(argv[3]):3; int h=n/2; long cnt=0,k4free=0;
  for(u64 m=1;m<(1ULL<<h);m++){
    // degree filter: nbhd of a vertex is triangle-free so degree <= K-1 needed
    int deg=0; for(int d=1;d<=h;d++) if(m>>(d-1)&1) deg+=(2*d==n)?1:2; if(deg>K-1) continue;
    memset(adj,0,sizeof adj);
    for(int d=1;d<=h;d++) if(m>>(d-1)&1) for(int i=0;i<n;i++){int j=(i+d)%n; adj[i]|=1ULL<<j; adj[j]|=1ULL<<i;}
    if(hasK4()) continue; k4free++;
    if(!hasTF()){ cnt++; if(cnt<=maxp){ printf("n=%d alpha_tri<=%d S={",n,K-1); for(int d=1;d<=h;d++) if(m>>(d-1)&1) printf("%d,",d); printf("}\n"); } }
  }
  printf("n=%d K=%d: K4-free circulants(deg<K)=%ld, with alpha_tri<=%d: %ld\n",n,K,k4free,K-1,cnt); return 0; }
