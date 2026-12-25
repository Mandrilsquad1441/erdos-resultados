/* Coordinator's own brute force: D2(G_m) over ALL 2-colourings (vertex n-1 fixed), Gray code. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){int m=atoi(argv[1]);int n=5*m+2;uint64_t adj[64]={0};int A[5][16];
 for(int i=0;i<5;i++)for(int k=0;k<m;k++)A[i][k]=i*m+k;
 int x=5*m,y=5*m+1,a1=A[1][0],a4=A[4][0];
#define ADD(u,v) {adj[u]|=1ULL<<(v);adj[v]|=1ULL<<(u);}
 for(int i=0;i<5;i++)for(int k=0;k<m;k++)for(int l=0;l<m;l++)ADD(A[i][k],A[(i+1)%5][l]);
 ADD(x,a1);ADD(x,a4);ADD(x,y);for(int k=1;k<m;k++){ADD(y,A[1][k]);ADD(y,A[4][k]);}
 long E=0;int tri=0;for(int u=0;u<n;u++){E+=__builtin_popcountll(adj[u]);for(int v=u+1;v<n;v++)if((adj[u]>>v&1)&&(adj[u]&adj[v]))tri=1;}E/=2;
 /* colour mask S (1 = side 1). mono = E - cut. Start all 0: mono=E. */
 uint64_t S=0;long mono=E,best=E,cnt=0;uint64_t N=1ULL<<(n-1);
 for(uint64_t g=1;g<N;g++){int b=__builtin_ctzll(g);int side=(S>>b)&1;
   int same=__builtin_popcountll(adj[b]&(side?S:~S)) ; /* neighbours with same colour as b before flip */
   int diff=__builtin_popcountll(adj[b])-same;
   mono+= diff-same; S^=1ULL<<b;
   if(mono<best){best=mono;cnt=0;} if(mono==best)cnt++; }
 printf("m=%d n=%d edges=%ld triangle=%d D2=%ld (m^2+1=%d) optimal colourings(up to swap, excl. all-same check)=%ld\n",m,n,E,tri,best,m*m+1,cnt);}
