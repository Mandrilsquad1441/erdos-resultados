// m1191.c -- coordinator's independent check for Erdos #1191 (quadratic Golomb profile rho_n).
// rho_n = min over Golomb rulers 0=b_0<...<b_n of max_k b_k/k^2.  For V = a/c this program decides
// whether a Golomb ruler exists with b_k <= U_k for all 1<=k<=n, where
//   strict=1: U_k = ceil(V k^2) - 1  (b_k < V k^2);   strict=0: U_k = floor(V k^2)  (b_k <= V k^2).
// Pruning (valid for every Golomb ruler): b_j - b_k >= (j-k)(j-k+1)/2, so b_k <= min_{j>=k} U_j - T(j-k).
// State while extending from the last mark p: D = used differences, Lst = {p - b_i : i < last},
// C = {o >= 1 : p + o - b_i in D for some mark b_i (including p)}. Next mark p+s is allowed iff s not in C.
// Usage: m1191 n a c strict      prints SAT (with the ruler) or UNSAT, and the number of placed marks.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
#define NWMAX 40
static int n, NW; static long long U[64], H[64]; static int b[64];
static unsigned long long nodes=0; static int found=0;
static void shl(u64 *dst, const u64 *src, int s){ // dst = src << s (bits beyond NW*64 dropped)
  int ws=s>>6, bs=s&63;
  for(int i=NW-1;i>=0;i--){ u64 v=0; int j=i-ws; if(j>=0){ v=src[j]<<bs; if(bs && j-1>=0) v|=src[j-1]>>(64-bs);} dst[i]=v; } }
static void shr(u64 *dst, const u64 *src, int s){ // dst = src >> s
  int ws=s>>6, bs=s&63;
  for(int i=0;i<NW;i++){ u64 v=0; int j=i+ws; if(j<NW){ v=src[j]>>bs; if(bs && j+1<NW) v|=src[j+1]<<(64-bs);} dst[i]=v; } }
static int testbit(const u64*a,int i){ return (a[i>>6]>>(i&63))&1; }
static void dfs(int k, const u64 *D, const u64 *L, const u64 *C){   // marks b_0..b_k placed, p=b_k
  if(k==n){ found=1; return; }
  int p=b[k]; long long lim=H[k+1]-p;
  u64 L2[NWMAX], D2[NWMAX], C2[NWMAX], t[NWMAX];
  for(int s=1; s<=lim && !found; s++){
    if(testbit(C,s)) continue;
    // new differences: (L + s) u {s}
    shl(L2,L,s); L2[s>>6]|=1ull<<(s&63);
    for(int i=0;i<NW;i++) D2[i]=D[i]|L2[i];
    shr(t,C,s); for(int i=0;i<NW;i++) C2[i]=t[i]|D2[i];
    C2[0]&=~1ull;                       // offset 0 is never a candidate
    b[k+1]=p+s; nodes++;
    dfs(k+1,D2,L2,C2);
  }
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: m1191 n a c strict\n");return 1;}
  n=atoi(argv[1]); long long a=atoll(argv[2]), c=atoll(argv[3]); int strict=atoi(argv[4]);
  for(int k=1;k<=n;k++) U[k]= strict? (a*k*k-1)/c : (a*k*k)/c;
  for(int k=1;k<=n;k++){ long long h=U[k]; for(int j=k;j<=n;j++){ long long v=U[j]-(long long)(j-k)*(j-k+1)/2; if(v<h) h=v; } H[k]=h; }
  NW=(int)((U[n]+2)/64)+1; if(NW>NWMAX){fprintf(stderr,"too wide\n");return 1;}
  u64 D[NWMAX]={0}, L[NWMAX]={0}, C[NWMAX]={0};
  b[0]=0;
  dfs(0,D,L,C);
  printf("n=%d V=%lld/%lld %s: %s nodes=%llu",n,a,c,strict?"strict":"non-strict",found?"SAT":"UNSAT",nodes);
  if(found){ printf(" ruler:"); for(int k=0;k<=n;k++) printf(" %d",b[k]); }
  printf("\n"); return 0;
}
