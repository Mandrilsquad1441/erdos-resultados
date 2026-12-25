// Program B (written separately from A). Erdos 817. Counts U_j = number of j-subsets A of [1..N] (j<=n) such that
// H(A) (subset sums) has no k-term AP with positive difference. Elements chosen in DECREASING order;
// H kept as a byte array + list; AP test only through newly created sums, by walking runs.
// usage: gkB k n N
#include <stdio.h>
#include <stdlib.h>
static int k,n,N; static unsigned char *in; static int *lst; static int L=1; static int maxs=0;
static unsigned long long U[40]; static int cur[40], wit[40], have=0;
static int bad_through(int x){ // is there a k-AP inside H containing x ?
  for(int d=1; d*(k-1)<=maxs; d++){
    int run=1; int y=x+d; while(y<=maxs && in[y] && run<k){ run++; y+=d; }
    y=x-d; while(y>=0 && in[y] && run<k){ run++; y-=d; }
    if(run>=k) return 1;
  }
  return 0;
}
static void rec(int depth,int hi){
  for(int a=hi; a>=1; a--){
    int L0=L, m0=maxs; 
    for(int i=0;i<L0;i++){ int s=lst[i]+a; if(!in[s]){ in[s]=1; lst[L++]=s; if(s>maxs) maxs=s; } }
    int ok=1; for(int i=L0;i<L && ok;i++) if(bad_through(lst[i])) ok=0;
    if(ok){ cur[depth]=a; U[depth+1]++; if(depth+1==n){ if(!have){ have=1; for(int i=0;i<n;i++) wit[i]=cur[i]; } } else rec(depth+1,a-1); }
    for(int i=L0;i<L;i++) in[lst[i]]=0; L=L0; maxs=m0;
  }
}
int main(int c,char**v){ k=atoi(v[1]); n=atoi(v[2]); N=atoi(v[3]); in=calloc(n*N+2,1); lst=malloc(sizeof(int)*(n*N+2)); in[0]=1; lst[0]=0;
  rec(0,N); printf("B k=%d n=%d N=%d U:",k,n,N); for(int j=1;j<=n;j++) printf(" %llu",U[j]);
  if(have){ printf(" witness:"); for(int j=n-1;j>=0;j--) printf(" %d",wit[j]); } else printf(" none"); printf("\n"); return 0; }
