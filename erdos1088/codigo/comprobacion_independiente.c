// coordinator's own check for #1088: count subsets of each size whose pairwise squared distances Q=x^2+xy+y^2 are all distinct
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int np,px[200],py[200],did[200][200],K; static long cnt[32];
static void dfs(int last,int sz,int*sel,unsigned long long used){ cnt[sz]++; if(sz==K) return;
  for(int j=last+1;j<np;j++){ unsigned long long add=0; int ok=1;
    for(int i=0;i<sz;i++){ unsigned long long b=1ULL<<did[sel[i]][j]; if((used|add)&b){ok=0;break;} add|=b; }
    if(ok){ sel[sz]=j; dfs(j,sz+1,sel,used|add);} } }
int main(int argc,char**argv){ // usage: r1088 K hexR   or   r1088 K file  (file: list of a b)
  K=atoi(argv[1]); if(argv[2][0]>='0'&&argv[2][0]<='9'){ int R=atoi(argv[2]); for(int a=-R;a<=R;a++)for(int b=-R;b<=R;b++){int c=a+b; if(c<-R||c>R) continue; px[np]=a;py[np]=b;np++;} }
  else { FILE*f=fopen(argv[2],"r"); while(fscanf(f,"%d %d",&px[np],&py[np])==2) np++; }
  int vals[400],nv=0;
  for(int i=0;i<np;i++)for(int j=0;j<np;j++){ if(i==j) continue; int x=px[i]-px[j],y=py[i]-py[j],q=x*x+x*y+y*y,k; for(k=0;k<nv;k++) if(vals[k]==q) break; if(k==nv) vals[nv++]=q; did[i][j]=k; }
  if(nv>64){printf("too many distances\n");return 1;}
  int sel[64]; dfs(-1,0,sel,0);
  printf("points %d distinct distances %d; rainbow subsets by size:",np,nv); for(int s=1;s<=K;s++) printf(" %d:%ld",s,cnt[s]); printf("\n"); return 0; }
