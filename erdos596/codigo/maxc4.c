// maxc4: graph6 filter. Keeps the graphs to which no edge can be added without creating a 4-cycle
// (mode "f") or without creating a triangle or a 4-cycle (mode "tf").  Input graphs are assumed to
// be C4-free (resp. {C3,C4}-free); the program also verifies this and aborts otherwise.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){ int tf=(argc>1&&!strcmp(argv[1],"tf")); char s[256]; unsigned adj[32]; long tot=0,kept=0;
  while(fgets(s,sizeof s,stdin)){ int n=s[0]-63; for(int i=0;i<n;i++)adj[i]=0; int k=0;
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int c=s[1+k/6]-63; if((c>>(5-k%6))&1){adj[i]|=1u<<j;adj[j]|=1u<<i;} k++; }
    tot++; int maximal=1;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){ unsigned cm=adj[i]&adj[j];
      if(cm&(cm-1)){fprintf(stderr,"input has a C4\n");return 2;}
      if(((adj[i]>>j)&1)){ if(tf&&cm){fprintf(stderr,"input has a triangle\n");return 2;} continue; }
      int bad=0; if(tf&&cm) bad=1; // new triangle
      for(unsigned t=adj[i];t&&!bad;t&=t-1){ int a=__builtin_ctz(t); if(adj[a]&adj[j]&~(1u<<i)) bad=1; } // path i-a-b-j: new C4
      if(!bad){maximal=0;} }
    if(maximal){kept++;fputs(s,stdout);} }
  fprintf(stderr,"read=%ld maximal=%ld\n",tot,kept); return 0; }
