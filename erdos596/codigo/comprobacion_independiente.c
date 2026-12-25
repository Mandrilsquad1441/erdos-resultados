/* Coordinator's own tools for #596.
   mode "max": read graph6 lines; verify C4-free (else report); print the edge-maximal ones (adding any non-edge creates a C4).
   mode "cert": read "graph6 colours" lines; verify C4-free, connected, maximal (flag), and that the colouring (try two edge orders)
                has no monochromatic path a-b-c-d on 4 distinct vertices. Prints counts.  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n; static u64 adj[64];
static int dec(const char*s){n=s[0]-63;if(n<1||n>62)return -1;memset(adj,0,sizeof adj);int k=0;const char*p=s+1;int bitpos=0,val=0;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ if(bitpos==0){val=(*p++)-63;bitpos=6;} bitpos--; if((val>>bitpos)&1){adj[i]|=1ULL<<j;adj[j]|=1ULL<<i;} k++;}
 return 0;}
static int c4free(void){for(int u=0;u<n;u++)for(int v=u+1;v<n;v++)if(__builtin_popcountll(adj[u]&adj[v])>1)return 0;return 1;}
static int maximal(void){for(int u=0;u<n;u++)for(int v=u+1;v<n;v++){if(adj[u]>>v&1)continue;
   u64 A=adj[u]&~(1ULL<<v),B=adj[v]&~(1ULL<<u);int ok=0; /* need a in A, b in B, a!=b, a~b */
   for(int a=0;a<n&&!ok;a++)if(A>>a&1){if(adj[a]&B&~(1ULL<<a))ok=1;}
   if(!ok)return 0;}return 1;}
static int connected(void){u64 seen=1,fr=1;while(fr){u64 nf=0;for(int v=0;v<n;v++)if(fr>>v&1)nf|=adj[v];nf&=~seen;seen|=nf;fr=nf;}return seen==((n==64)?~0ULL:((1ULL<<n)-1));}
static int eu[2000],ev[2000],m;
static void edges(int order){m=0;if(order==0){for(int j=1;j<n;j++)for(int i=0;i<j;i++)if(adj[i]>>j&1){eu[m]=i;ev[m]=j;m++;}}
 else {for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(adj[i]>>j&1){eu[m]=i;ev[m]=j;m++;}}}
static int goodcol(const char*c,int ncol){ if((int)strlen(c)<m)return 0; u64 cadj[8][64];memset(cadj,0,sizeof cadj);
 for(int e=0;e<m;e++){int k=c[e]-'0';if(k<0||k>=ncol)return 0;cadj[k][eu[e]]|=1ULL<<ev[e];cadj[k][ev[e]]|=1ULL<<eu[e];}
 for(int e=0;e<m;e++){int k=c[e]-'0',b=eu[e],cc=ev[e];u64 A=cadj[k][b]&~(1ULL<<cc),D=cadj[k][cc]&~(1ULL<<b);
   if(A&&D){ if(!(__builtin_popcountll(A)==1&&A==D)) return 0; } }  /* path a-b-c-d with a!=d exists */
 return 1;}
int main(int argc,char**argv){char line[100000];long tot=0,bad=0,nonmax=0,disc=0,ord[2]={0,0};int ncol=argc>2?atoi(argv[2]):3;
 if(!strcmp(argv[1],"max")){while(fgets(line,sizeof line,stdin)){line[strcspn(line,"\r\n ")]=0;if(dec(line))continue;tot++;if(!c4free()){bad++;continue;}if(maximal())puts(line);}
   fprintf(stderr,"max: read %ld, not C4-free %ld\n",tot,bad);return 0;}
 while(fgets(line,sizeof line,stdin)){char g[200],c[2000];if(sscanf(line,"%199s %1999s",g,c)!=2)continue;if(dec(g))continue;tot++;
   int ok=c4free(); if(!maximal())nonmax++; if(!connected())disc++;
   int got=0;for(int o=0;o<2&&!got;o++){edges(o);if(goodcol(c,ncol)){got=1;ord[o]++;}}
   if(!ok||!got){bad++; if(bad<5)fprintf(stderr,"FAIL %s c4free=%d col=%d\n",g,ok,got);} }
 printf("cert: %ld lines, failures %ld, non-maximal %ld, disconnected %ld, valid in order0 %ld order1 %ld\n",tot,bad,nonmax,disc,ord[0],ord[1]);return 0;}
