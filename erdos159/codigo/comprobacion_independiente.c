/* Coordinator's own check for #159 witnesses: edge list "N M" + M lines "u v".
   Checks: simple graph, C4-free (every pair has <=1 common neighbour); decides whether an independent set of size T exists
   (branch on max-degree vertex; reductions deg<=1; bound = greedy clique cover with triangles/edges). Usage: a159 T < file */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 4
typedef uint64_t u64; typedef struct{u64 w[W];}bs;
int N,M,T; bs adj[256]; long nodes=0; int found=0; int best[256],cur[256];
static inline int pc(const bs*a){int c=0;for(int i=0;i<W;i++)c+=__builtin_popcountll(a->w[i]);return c;}
static inline int has(const bs*a,int v){return (a->w[v>>6]>>(v&63))&1;}
static inline void clr(bs*a,int v){a->w[v>>6]&=~(1ULL<<(v&63));}
static inline int andc(const bs*a,const bs*b){int c=0;for(int i=0;i<W;i++)c+=__builtin_popcountll(a->w[i]&b->w[i]);return c;}
static int first(const bs*a){for(int i=0;i<W;i++)if(a->w[i])return i*64+__builtin_ctzll(a->w[i]);return -1;}
static int cover(bs R){int cnt=0;while(1){int v=first(&R);if(v<0)break;clr(&R,v);cnt++;
   bs Nv;for(int i=0;i<W;i++)Nv.w[i]=adj[v].w[i]&R.w[i];int a=first(&Nv);if(a<0)continue;
   int done=0;bs t=Nv;while(!done){int x=first(&t);if(x<0)break;clr(&t,x);bs y;for(int i=0;i<W;i++)y.w[i]=adj[x].w[i]&Nv.w[i];int b=first(&y);
     if(b>=0){clr(&R,x);clr(&R,b);done=1;}}
   if(!done)clr(&R,a);}
 return cnt;}
static void rec(bs R,int s){ if(found)return; nodes++;
  /* reductions */
  int changed=1; while(changed){changed=0; bs t=R; int v; while((v=first(&t))>=0){clr(&t,v); if(!has(&R,v))continue; int d=andc(&adj[v],&R);
      if(d<=1){cur[s++]=v; clr(&R,v); for(int i=0;i<W;i++){R.w[i]&=~adj[v].w[i]; t.w[i]&=~adj[v].w[i];} changed=1;}}}
  if(s>=T){found=1;memcpy(best,cur,sizeof(int)*s);return;}
  int c=pc(&R); if(s+c<T)return;
  if(s+cover(R)<T)return;
  int bv=-1,bd=-1; bs t=R; int v; while((v=first(&t))>=0){clr(&t,v);int d=andc(&adj[v],&R);if(d>bd){bd=d;bv=v;}}
  bs R1=R;clr(&R1,bv);for(int i=0;i<W;i++)R1.w[i]&=~adj[bv].w[i]; cur[s]=bv; rec(R1,s+1);
  if(found)return; bs R2=R;clr(&R2,bv); rec(R2,s);}
int main(int argc,char**argv){T=atoi(argv[1]); if(scanf("%d %d",&N,&M)!=2)return 1; if(N>64*W){puts("too big");return 1;}
  int loops=0,dup=0; for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);if(u==v){loops++;continue;}if(has(&adj[u],v))dup++;adj[u].w[v>>6]|=1ULL<<(v&63);adj[v].w[u>>6]|=1ULL<<(u&63);}
  int mc=0; for(int u=0;u<N;u++)for(int v=u+1;v<N;v++){int c=andc(&adj[u],&adj[v]);if(c>mc)mc=c;}
  long E=0;for(int u=0;u<N;u++)E+=pc(&adj[u]);E/=2;
  bs R;memset(&R,0,sizeof R);for(int v=0;v<N;v++)R.w[v>>6]|=1ULL<<(v&63);
  rec(R,0);
  int vind=1; if(found){for(int i=0;i<T;i++)for(int j=i+1;j<T;j++)if(has(&adj[best[i]],best[j])||best[i]==best[j])vind=0;}
  printf("N=%d edges=%ld loops=%d dup=%d max_common_nbrs=%d C4free=%s | independent set of size %d: %s%s (nodes %ld)\n",N,E,loops,dup,mc,mc<=1?"yes":"NO",T,found?"EXISTS":"none",found?(vind?" [verified]":" [INVALID]"):"",nodes);}
