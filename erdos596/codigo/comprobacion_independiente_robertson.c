/* Coordinator's own search: does graph G (edge list on stdin: n m, then m pairs) admit an r-colouring of its edges with no
   monochromatic path on 4 distinct vertices? Backtracking over edges in BFS order; a colour class is valid iff no edge bc has
   colour-neighbours a of b (a!=c) and d of c (d!=b) with a!=d. Also reports regularity, triangles and C4s. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
int n,m,r,eu[400],ev[400],col[400];u64 adj[64],cadj[8][64];long nodes=0;
static int bad_at(int k,int b,int c){ /* does colour k now contain a P4 using vertex b or c region? check all edges at b,c and neighbours */
  u64 touch=(1ULL<<b)|(1ULL<<c)|cadj[k][b]|cadj[k][c];
  for(int x=0;x<n;x++)if(touch>>x&1){u64 N=cadj[k][x];for(int y=0;y<n;y++)if(N>>y&1){
     u64 A=cadj[k][x]&~(1ULL<<y),D=cadj[k][y]&~(1ULL<<x); if(A&&D&&!(__builtin_popcountll(A)==1&&A==D))return 1;}}
  return 0;}
int rec(int e){nodes++; if(e==m)return 1; int b=eu[e],c=ev[e];
  int maxk=r; /* colour symmetry: first edge colour 0 */ if(e==0)maxk=1;
  for(int k=0;k<maxk;k++){cadj[k][b]|=1ULL<<c;cadj[k][c]|=1ULL<<b;col[e]=k;
     if(!bad_at(k,b,c)&&rec(e+1))return 1; cadj[k][b]&=~(1ULL<<c);cadj[k][c]&=~(1ULL<<b);}
  return 0;}
int main(int argc,char**argv){r=atoi(argv[1]);scanf("%d %d",&n,&m);for(int i=0;i<m;i++){scanf("%d %d",&eu[i],&ev[i]);adj[eu[i]]|=1ULL<<ev[i];adj[ev[i]]|=1ULL<<eu[i];}
  int dmin=99,dmax=0,tri=0,c4=0;for(int v=0;v<n;v++){int d=__builtin_popcountll(adj[v]);if(d<dmin)dmin=d;if(d>dmax)dmax=d;}
  for(int i=0;i<m;i++)if(adj[eu[i]]&adj[ev[i]])tri=1; for(int u=0;u<n;u++)for(int v=u+1;v<n;v++)if(__builtin_popcountll(adj[u]&adj[v])>1)c4=1;
  /* reorder edges by BFS from vertex 0 for better pruning */
  int seen[64]={0},q[64],qh=0,qt=0,used[400]={0},E2u[400],E2v[400],mm=0;q[qt++]=0;seen[0]=1;
  while(qh<qt){int x=q[qh++];for(int i=0;i<m;i++)if(!used[i]&&(eu[i]==x||ev[i]==x)){used[i]=1;E2u[mm]=eu[i];E2v[mm]=ev[i];mm++;int y=eu[i]==x?ev[i]:eu[i];if(!seen[y]){seen[y]=1;q[qt++]=y;}}}
  for(int i=0;i<m;i++){eu[i]=E2u[i];ev[i]=E2v[i];}
  int ok=rec(0);
  printf("n=%d m=%d degrees %d..%d triangle=%d C4=%d r=%d: colouring without mono P4 %s (nodes %ld)\n",n,m,dmin,dmax,tri,c4,r,ok?"EXISTS":"does NOT exist",nodes);}
