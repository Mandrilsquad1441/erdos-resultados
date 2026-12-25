// lit: literal brute force.  For each graph6 graph (m <= 20 edges) enumerates ALL r^m edge colourings and,
// for each, looks for a monochromatic path a-b-c-d (3 edges, 4 distinct vertices) by direct search.
// Prints the graphs for which every colouring contains one.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){ int R=atoi(argv[1]); char s[256]; long tot=0,ram=0;
  while(fgets(s,sizeof s,stdin)){ int n=s[0]-63,k=0,ne=0,eu[64],ev[64],id[16][16]; memset(id,-1,sizeof id);
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int c=s[1+k/6]-63; if((c>>(5-k%6))&1){eu[ne]=i;ev[ne]=j;id[i][j]=id[j][i]=ne;ne++;} k++; }
    if(n>16||ne>20){fprintf(stderr,"too large\n");return 2;} tot++;
    // list all P4 as triples of edge ids
    static int P[20000][3]; int np=0;
    for(int a=0;a<n;a++)for(int b=0;b<n;b++)for(int c=0;c<n;c++)for(int d=a+1;d<n;d++)
      if(a!=b&&a!=c&&b!=c&&d!=b&&d!=c&&id[a][b]>=0&&id[b][c]>=0&&id[c][d]>=0){P[np][0]=id[a][b];P[np][1]=id[b][c];P[np][2]=id[c][d];np++;}
    long total=1; for(int i=0;i<ne;i++) total*=R; int allbad=1; int colr[64];
    for(long x=0;x<total&&allbad;x++){ long y=x; for(int i=0;i<ne;i++){colr[i]=y%R;y/=R;} int mono=0;
      for(int p=0;p<np;p++) if(colr[P[p][0]]==colr[P[p][1]]&&colr[P[p][1]]==colr[P[p][2]]){mono=1;break;}
      if(!mono) allbad=0; }
    if(allbad){ram++;fputs(s,stdout);} }
  fprintf(stderr,"lit r=%d graphs=%ld ramsey=%ld\n",R,tot,ram); return 0; }
