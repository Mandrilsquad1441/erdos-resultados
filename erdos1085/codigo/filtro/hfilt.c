/* Hereditary + K33 filter for graph6 input (n<=16). Usage: hfilt f5 f6 ... f_{n-1}  (f_k for k=5..n-1)
   Prints the graphs whose every k-vertex subset spans <= f_k edges (k=4..n-1, f_4=6 implicit as K4 ok)
   and that contain no K_{3,3} (no three vertices with >=3 common neighbours). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
  int f[17]; for(int k=0;k<17;k++) f[k]=1000; f[4]=6;
  for(int i=1;i<argc;i++) f[4+i]=atoi(argv[i]);
  char line[256]; long tot=0,surv=0;
  while(fgets(line,sizeof line,stdin)){
    int L=strlen(line); while(L&&(line[L-1]=='\n'||line[L-1]=='\r')) line[--L]=0;
    if(!L) continue; tot++;
    int n=line[0]-63; unsigned adj[16]={0}; int k=0;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int byte=1+k/6, bit=5-(k%6);
        if(((line[byte]-63)>>bit)&1){ adj[i]|=1u<<j; adj[j]|=1u<<i; } k++; }
    int ok=1;
    for(unsigned m=1; m<(1u<<n) && ok; m++){
      int c=__builtin_popcount(m); if(c<4||c>=n) continue;
      int e=0; for(int v=0;v<n;v++) if(m>>v&1) e+=__builtin_popcount(adj[v]&m);
      if(e/2>f[c]) ok=0;
    }
    for(int a=0;a<n&&ok;a++) for(int b=a+1;b<n&&ok;b++) for(int c=b+1;c<n&&ok;c++)
      if(__builtin_popcount(adj[a]&adj[b]&adj[c])>=3) ok=0;
    if(ok){ surv++; puts(line); }
  }
  fprintf(stderr,"total %ld survivors %ld\n",tot,surv);
  return 0;
}
