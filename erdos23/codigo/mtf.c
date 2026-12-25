// filter graph6 from stdin: keep maximal triangle-free (diameter<=2 on non-edges), twin-free graphs
#include <stdio.h>
#include <string.h>
int main(){ char s[256]; unsigned adj[32];
  while(fgets(s,sizeof s,stdin)){ int n=s[0]-63; for(int i=0;i<n;i++)adj[i]=0; int k=0;
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int c=s[1+k/6]-63; if((c>>(5-k%6))&1){adj[i]|=1u<<j;adj[j]|=1u<<i;} k++; }
    int ok=1;
    for(int i=0;i<n&&ok;i++)for(int j=0;j<i;j++) if(!((adj[i]>>j)&1)){ if(!(adj[i]&adj[j])||adj[i]==adj[j]){ok=0;break;} }
    if(ok)fputs(s,stdout);
  } return 0; }
