// greedy set with ordered representation count r(n)<=R, starting at 0
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXV 4000000
static unsigned char r[2*MAXV+2];
int main(int argc,char**argv){
  int R=argc>1?atoi(argv[1]):4; int M=argc>2?atoi(argv[2]):2000;
  static int a[100000]; int m=0;
  for(long x=0; x<MAXV && m<M; x++){
    // check feasibility of adding x
    int ok=1;
    if(r[2*x]+1>R) ok=0;
    for(int i=0;i<m && ok;i++){ if(r[x+a[i]]+2>R) ok=0; }
    // note: sums x+a[i] are distinct for distinct i, and differ from 2x since a[i]<x
    if(!ok) continue;
    for(int i=0;i<m;i++) r[x+a[i]]+=2;
    r[2*x]+=1; a[m++]=x;
    long k=m; if(x>k*k){ printf("k=%d a_k=%ld > k^2=%ld (first violation)\n",m,x,k*k); break;}
  }
  printf("m=%d last=%d\n",m,a[m-1]);
  for(int k=1;k<=m;k++) if(k%50==0||k>m-5) printf("k=%d a=%d k^2=%d slack=%d\n",k,a[k-1],k*k,k*k-a[k-1]);
  return 0;
}
