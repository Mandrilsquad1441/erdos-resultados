// search configurations: U,W subsets of [0,R] (containing 0), sizes a,c.
// cells (beta,gamma): sum s, diff d. choose set Sigma of sums; lines = #distinct diffs among cells with sum in Sigma
// need lines >= a+c+|Sigma|+1. minimise k = a+c+|Sigma|+1.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int a,c,R; int U[16],W[16];
int best=1000; 
int ns; int sv[64]; int scell[64][16]; int scnt[64]; // diffs of cells for each sum (offset)
int dcount[256];
int bestloc; int chosen[64]; int nch;
static void report(int b){ int k=a+c+b+1; if(k<best){best=k; printf("k=%d a=%d b=%d c=%d U=",k,a,b,c); for(int i=0;i<a;i++)printf("%d ",U[i]); printf(" W="); for(int i=0;i<c;i++)printf("%d ",W[i]); printf(" sums="); for(int i=0;i<nch;i++)printf("%d ",sv[chosen[i]]); printf("\n"); fflush(stdout);} }
static void dfs(int i,int b,int lines){
  if(b>0 && lines>=a+c+b+1) report(b);
  if(i>=ns) return;
  if(a+c+b+1+1>=best) return; // adding another sum can't improve
  // bound: remaining potential
  // include i
  int add=0; for(int t=0;t<scnt[i];t++){ if(dcount[scell[i][t]]++==0) add++; }
  chosen[nch++]=i; dfs(i+1,b+1,lines+add); nch--;
  for(int t=0;t<scnt[i];t++) dcount[scell[i][t]]--;
  dfs(i+1,b,lines);
}
static void eval(){
  int cnt[128]; memset(cnt,0,sizeof cnt); int cells[128][16];
  for(int i=0;i<a;i++)for(int j=0;j<c;j++){int s=U[i]+W[j]; cells[s][cnt[s]++]=W[j]-U[i]+R;}
  ns=0; for(int s=0;s<=2*R;s++) if(cnt[s]>=2){ sv[ns]=s; scnt[ns]=cnt[s]; memcpy(scell[ns],cells[s],sizeof(int)*cnt[s]); ns++; }
  // quick bound: total distinct diffs
  nch=0; dfs(0,0,0);
}
static void genW(int idx,int start){ if(idx==c){eval();return;} for(int v=start;v<=R;v++){W[idx]=v;genW(idx+1,v+1);} }
static void genU(int idx,int start){ if(idx==a){ if(U[a-1]!=R && 0) return; W[0]=0; genW(1,1); return;} for(int v=start;v<=R;v++){U[idx]=v;genU(idx+1,v+1);} }
int main(int argc,char**argv){ a=atoi(argv[1]); c=atoi(argv[2]); R=atoi(argv[3]); if(argc>4) best=atoi(argv[4]); U[0]=0; genU(1,1); printf("done a=%d c=%d R=%d best=%d\n",a,c,R,best); return 0; }
