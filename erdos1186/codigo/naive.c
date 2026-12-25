/* naive.c -- control program for A(n;k) with almost no pruning.
   Colours 1..n from left to right (position 1 has colour 0) and abandons a branch only when the number of
   monochromatic k-APs already present exceeds the target t. No tables, no lower bounds.
   For each n it tries t = 0, 1, 2, ... (from scratch) until a colouring exists.   Usage: naive k n_from n_to */
#include <stdio.h>
#include <stdlib.h>
static int k,n,t,c[200],ok; static unsigned long long leaves;
static void go(int p,int bad){
  if(ok) return;
  if(p>n){ ok=1; return; }
  for(int v=0;v<2;v++){ if(p==1&&v) break; c[p]=v; int b=bad;
    for(int d=1;p-(k-1)*d>=1;d++){ int j=1; while(j<k&&c[p-j*d]==v) j++; if(j==k) b++; }
    if(b<=t) go(p+1,b); if(ok) return; }
}
int main(int argc,char**argv){ k=atoi(argv[1]); int a=atoi(argv[2]),b=atoi(argv[3]);
  for(n=a;n<=b;n++){ for(t=0;;t++){ ok=0; go(1,0); if(ok) break; } printf("%d %d\n",n,t); fflush(stdout);} return 0; }
