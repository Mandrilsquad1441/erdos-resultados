// ramc: certificate-producing variant of ram.c.  For every NON-Ramsey graph prints "<graph6> <colours>" where
// <colours> lists the colour (digit) of each edge in lexicographic order of (i,j), i<j; Ramsey graphs are
// printed as "<graph6> RAMSEY".
// ram: reads graph6 (n<=32) from stdin; for each graph decides whether EVERY r-colouring of its
// edges contains a monochromatic P4 (path with 3 edges) as a subgraph.  Prints the graphs that do
// ("Ramsey" graphs) and a summary on stderr.  usage: ram r [m]  (m: only test maximal C4-free graphs)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, ne, eu[512], ev[512], R; static unsigned adj[32], cn[8][32]; static long nodes; static int colk[512];
// can edge (u,v) get colour c without creating a monochromatic P4?
static inline int ok(int u,int v,int c){ unsigned Nu=cn[c][u], Nv=cn[c][v];
  if(Nu && Nv){ if(Nu!=Nv || (Nu&(Nu-1))) return 0; } // need Nu=Nv={a}: triangle
  unsigned allow=(1u<<u)|(1u<<v);
  for(unsigned t=Nu;t;t&=t-1){ int a=__builtin_ctz(t); if(cn[c][a]&~allow) return 0; }
  for(unsigned t=Nv;t;t&=t-1){ int b=__builtin_ctz(t); if(cn[c][b]&~allow) return 0; }
  return 1; }
static int rec(int k,int used){ if(k==ne) return 1; nodes++; int u=eu[k],v=ev[k]; int lim=used<R?used+1:R;
  for(int c=0;c<lim;c++) if(ok(u,v,c)){ colk[k]=c; cn[c][u]|=1u<<v; cn[c][v]|=1u<<u; int r=rec(k+1,c==used?used+1:used); cn[c][u]&=~(1u<<v); cn[c][v]&=~(1u<<u); if(r) return 1; }
  return 0; }
static int maximalC4free(void){ for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(!((adj[i]>>j)&1)){ // adding ij creates C4 iff exists path i-a-b-j
      int found=0; for(unsigned t=adj[i];t&&!found;t&=t-1){ int a=__builtin_ctz(t); if(adj[a]&adj[j]&~(1u<<i)) found=1; } if(!found) return 0; } return 1; }
int main(int argc,char**argv){ R=atoi(argv[1]); int onlymax=argc>2; char s[256]; long tot=0,tested=0,ram=0,maxnodes=0;
  while(fgets(s,sizeof s,stdin)){ n=s[0]-63; for(int i=0;i<n;i++)adj[i]=0; int k=0; ne=0;
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int c=s[1+k/6]-63; if((c>>(5-k%6))&1){adj[i]|=1u<<j;adj[j]|=1u<<i;} k++; }
    tot++; if(onlymax && !maximalC4free()) continue; tested++;
    // edge order: BFS-like, each next edge adjacent to already placed vertices with max degree first
    unsigned placed=0; int deg[32],order[32],no=0; for(int i=0;i<n;i++)deg[i]=__builtin_popcount(adj[i]);
    while(no<n){ int best=-1,bs=-1; for(int i=0;i<n;i++) if(!((placed>>i)&1)){ int sc=__builtin_popcount(adj[i]&placed)*64+deg[i]; if(sc>bs){bs=sc;best=i;} }
      order[no++]=best; for(unsigned t=adj[best]&placed;t;t&=t-1){ eu[ne]=__builtin_ctz(t); ev[ne]=best; ne++; } placed|=1u<<best; }
    memset(cn,0,sizeof cn); nodes=0; int dec=rec(0,0); if(nodes>maxnodes)maxnodes=nodes;
    s[strcspn(s,"\n")]=0; if(!dec){ ram++; printf("%s RAMSEY\n",s); } else { static int cm[32][32]; for(int e=0;e<ne;e++){cm[eu[e]][ev[e]]=cm[ev[e]][eu[e]]=colk[e];} fputs(s,stdout); putchar(' '); for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if((adj[i]>>j)&1) putchar('0'+cm[i][j]); putchar('\n'); } }
  fprintf(stderr,"r=%d graphs=%ld tested=%ld ramsey=%ld maxnodes=%ld\n",R,tot,tested,ram,maxnodes); return 0; }
