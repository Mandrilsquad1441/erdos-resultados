/* Coordinator's own filter: read graph6; verify girth>=5 (no C3, no C4); print those maximal in that class
   (every non-adjacent pair at distance <=3, so adding the edge would create a C3 or C4). */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64; static int n; static u64 adj[64];
static int dec(const char*s){n=s[0]-63;if(n<1||n>62)return -1;memset(adj,0,sizeof adj);const char*p=s+1;int bp=0,val=0;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){if(bp==0){val=(*p++)-63;bp=6;}bp--;if((val>>bp)&1){adj[i]|=1ULL<<j;adj[j]|=1ULL<<i;}}return 0;}
int main(){char line[4096];long tot=0,bad=0,out=0;while(fgets(line,sizeof line,stdin)){line[strcspn(line,"\r\n ")]=0;if(dec(line))continue;tot++;
  int ok=1;for(int u=0;u<n&&ok;u++)for(int v=u+1;v<n;v++){u64 c=adj[u]&adj[v];if(__builtin_popcountll(c)>1||((adj[u]>>v&1)&&c)){ok=0;break;}}
  if(!ok){bad++;continue;}
  int mx=1;for(int u=0;u<n&&mx;u++){u64 d1=adj[u],d2=0,d3=0;for(int x=0;x<n;x++)if(d1>>x&1)d2|=adj[x];for(int x=0;x<n;x++)if(d2>>x&1)d3|=adj[x];
    u64 reach=d1|d2|d3|(1ULL<<u);for(int v=0;v<n;v++)if(!(reach>>v&1)){mx=0;break;}}
  if(mx){puts(line);out++;}}
 fprintf(stderr,"g5max: read %ld, not girth>=5 %ld, maximal %ld\n",tot,bad,out);return 0;}
