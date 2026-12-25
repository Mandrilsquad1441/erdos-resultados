/* Coordinator's own exhaustive check for Erdős #817 (written without reading gkA.c, gkA2.c or gkB.c).
   g_k(n) = least N such that some A in [1..N], |A| = n, has subset-sum set H(A) (0 included) with no k-term AP
   of difference d >= 1.  Usage: ./c817 k n N
   Prints: the number of valid n-subsets of [1..N] (all of them) and how many of those have max A = N.
   Valid sets are closed under taking subsets (H(B) is a subset of H(A)), so a depth-first search that adds
   elements in increasing order and stops at the first k-AP visits every valid set.  H is a bitset; a k-AP
   with difference d exists iff H & (H>>d) & ... & (H>>(k-1)d) is nonzero. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define WMAX 16
typedef struct { uint64_t w[WMAX]; } bs;
static int K, n, N, W; static long long cnt_all, cnt_max, nodes;
static void shl_or(bs *dst, const bs *src, int s){ /* dst = src | (src << s) */
  int ws=s>>6, b=s&63; bs t; memset(&t,0,sizeof t);
  for(int i=W-1;i>=0;i--){ uint64_t v=0; int j=i-ws; if(j>=0){ v=src->w[j]<<b; if(b&&j-1>=0) v|=src->w[j-1]>>(64-b);} t.w[i]=v; }
  for(int i=0;i<W;i++) dst->w[i]=src->w[i]|t.w[i];
}
static void shr(bs *dst, const bs *src, int s){
  int ws=s>>6, b=s&63;
  for(int i=0;i<W;i++){ uint64_t v=0; int j=i+ws; if(j<W){ v=src->w[j]>>b; if(b&&j+1<W) v|=src->w[j+1]<<(64-b);} dst->w[i]=v; }
}
static int has_ap(const bs *H, int S){ /* S = max element of H */
  bs T, U;
  for(int d=1; d*(K-1)<=S; d++){
    T=*H; int nz=1;
    for(int j=1;j<K && nz;j++){ shr(&U,H,j*d); nz=0; for(int i=0;i<W;i++){ T.w[i]&=U.w[i]; nz|=(T.w[i]!=0);} }
    if(nz) return 1;
  }
  return 0;
}
static void dfs(int depth, int last, const bs *H, int S){
  nodes++;
  if(depth==n){ cnt_all++; if(last==N) cnt_max++; return; }
  for(int a=last+1; a<=N-(n-depth-1); a++){
    bs H2; shl_or(&H2,H,a);
    if(has_ap(&H2,S+a)) continue;
    dfs(depth+1,a,&H2,S+a);
  }
}
int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"usage: c817 k n N\n");return 1;}
  K=atoi(argv[1]); n=atoi(argv[2]); N=atoi(argv[3]);
  W=(n*N)/64+2; if(W>WMAX){fprintf(stderr,"too large\n");return 1;}
  bs H; memset(&H,0,sizeof H); H.w[0]=1;
  dfs(0,0,&H,0);
  printf("k=%d n=%d N=%d valid_n_sets=%lld with_max_N=%lld nodes=%lld\n",K,n,N,cnt_all,cnt_max,nodes);
  return 0;
}
