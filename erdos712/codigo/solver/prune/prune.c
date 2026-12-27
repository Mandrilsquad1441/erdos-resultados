// prune.c (SOLVER): given a graph R (stdin: n, then n hex adjacency rows), S0 = all monochromatic triples (triangles +
// anti-triangles). Reports #induced C5 (5-sets with no mono triple), |S0|, and the smallest S found by random greedy
// removal of redundant triples (a triple is removable if every 5-set containing it contains another triple of S).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int n; static uint32_t adj[40]; static long C[41][6];
static unsigned long long s=88172645463325252ULL; static inline unsigned long long rnd(){ s^=s<<13; s^=s>>7; s^=s<<17; return s; }
static inline int E(int a,int b){ return (adj[a]>>b)&1; }
static inline long rank5(int *v){ return C[v[0]][1]+C[v[1]][2]+C[v[2]][3]+C[v[3]][4]+C[v[4]][5]; } // v sorted increasing
static int T[20000][3]; static int nt; static unsigned char *cnt; static char alive[20000];
static long r5(int a,int b,int c,int x,int y){ int v[5]={a,b,c,x,y}; for(int i=1;i<5;i++){ int k=v[i],j=i-1; while(j>=0&&v[j]>k){v[j+1]=v[j];j--;} v[j+1]=k; } return rank5(v); }
int main(int argc,char**argv){ int tries=argc>1?atoi(argv[1]):200; if(argc>2) s^=strtoull(argv[2],0,10)*0x9E3779B97F4A7C15ULL; if(scanf("%d",&n)!=1) return 1; for(int i=0;i<n;i++){ unsigned x; if(scanf("%x",&x)!=1) return 1; adj[i]=x; }
  for(int i=0;i<=40;i++){ C[i][0]=1; for(int k=1;k<=5;k++) C[i][k]= i==0?0:C[i-1][k-1]+C[i-1][k]; }
  for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++){ int e=E(a,b)+E(a,c)+E(b,c); if(e==0||e==3){ T[nt][0]=a;T[nt][1]=b;T[nt][2]=c; nt++; } }
  long n5=C[n][5]; cnt=calloc(n5,1); unsigned char *c0=calloc(n5,1);
  for(int t=0;t<nt;t++){ int a=T[t][0],b=T[t][1],c=T[t][2]; for(int x=0;x<n;x++){ if(x==a||x==b||x==c) continue; for(int y=x+1;y<n;y++){ if(y==a||y==b||y==c) continue; c0[r5(a,b,c,x,y)]++; } } }
  long unc=0; for(long i=0;i<n5;i++) if(!c0[i]) unc++;
  int best=nt; int *ord=malloc(sizeof(int)*nt); char *bestalive=malloc(nt);
  for(int tr=0;tr<tries;tr++){ memcpy(cnt,c0,n5); for(int i=0;i<nt;i++){ord[i]=i;alive[i]=1;} for(int i=nt-1;i>0;i--){ int j=rnd()%(i+1); int t=ord[i];ord[i]=ord[j];ord[j]=t; }
    int size=nt; int changed=1; while(changed){ changed=0; for(int q=0;q<nt;q++){ int t=ord[q]; if(!alive[t]) continue; int a=T[t][0],b=T[t][1],c=T[t][2]; int ok=1;
        for(int x=0;x<n&&ok;x++){ if(x==a||x==b||x==c) continue; for(int y=x+1;y<n;y++){ if(y==a||y==b||y==c) continue; if(cnt[r5(a,b,c,x,y)]<2){ok=0;break;} } }
        if(ok){ alive[t]=0; size--; changed=1; for(int x=0;x<n;x++){ if(x==a||x==b||x==c) continue; for(int y=x+1;y<n;y++){ if(y==a||y==b||y==c) continue; cnt[r5(a,b,c,x,y)]--; } } } } }
    if(size<best){ best=size; memcpy(bestalive,alive,nt); } }
  int deg[40]; for(int i=0;i<n;i++) deg[i]=__builtin_popcount(adj[i]);
  printf("n=%d mono=%d uncovered5sets(inducedC5)=%ld best_pruned=%d (tries %d)\n",n,nt,unc,best,tries);
  if(argc>3){ printf("SYSTEM %d\n",best); for(int t=0;t<nt;t++) if(bestalive[t]) printf("%d %d %d\n",T[t][0],T[t][1],T[t][2]); }
  return 0; }
