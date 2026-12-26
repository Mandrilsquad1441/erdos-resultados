/* Second, separately written checker for Erdos 124 thresholds (no symmetry used).
   usage: full k M m d1 ... dr
   M is the CLAIMED value T+1 and m a prefix length (from tail_check.py: m >= m*).  The program
   - builds the multiset P_k(D) = { d^e : d in D, e >= k } in increasing order, prefix a_1..a_m,
   - checks a_{m+1} >= M and a_{m+1} <= S_m - 2M + 1,
   - computes ALL subset sums of the prefix (bit array of length S_m+1, words processed from the
     top down so that the shifted copy is read before it is overwritten),
   - checks directly: M-1 is not a subset sum; every n in [M, S_m - M] is a subset sum;
   - prints S_m, the number of non-sums below M and the verdict (OK / FAIL).                    */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 *bits; 
static inline int get(u64 n){return (bits[n>>6]>>(n&63))&1;}
int main(int argc,char**argv){
  int k=atoi(argv[1]); u64 M=strtoull(argv[2],0,10); int mm=atoi(argv[3]); int r=argc-4; u64 d[16],cur[16];
  for(int i=0;i<r;i++){d[i]=strtoull(argv[4+i],0,10);cur[i]=1;for(int e=0;e<k;e++)cur[i]*=d[i];}
  u64 pre[512]; int m=0; u64 S=0;
  for(;;){ /* next smallest element (ties: any order) */
    int b=0; for(int i=1;i<r;i++) if(cur[i]<cur[b]) b=i;
    u64 a=cur[b];
    if(m==mm) break;
    pre[m++]=a; S+=a; cur[b]*=d[b];
    if(S>(u64)3e10){printf("D? prefix too long\n");return 2;}
  }
  u64 nextel; {int b=0; for(int i=1;i<r;i++) if(cur[i]<cur[b]) b=i; nextel=cur[b];}
  if(!(nextel>=M && (u128)nextel+2*(u128)M<=(u128)S+1)){printf("prefix conditions fail\n");return 5;}
  u64 W=(S>>6)+2; bits=calloc(W,8); if(!bits){printf("no mem\n");return 3;}
  bits[0]=1; u64 top=0; /* current maximal sum */
  for(int i=0;i<m;i++){ u64 a=pre[i]; u64 ws=a>>6; unsigned bs=a&63; u64 hw=(top>>6);
    for(u64 w=hw+ws+1; ; w--){ /* bits[w] |= (old<<a)[w] ; descending so old words are still unmodified */
      u64 v=0; if(w>=ws && w-ws<=hw){ v=bits[w-ws]<<bs; }
      if(bs && w>=ws+1 && w-ws-1<=hw){ v|=bits[w-ws-1]>>(64-bs); }
      bits[w]|=v; if(w==ws) break; }
    top+=a; }
  if(top!=S){printf("internal\n");return 4;}
  int ok=1; u64 below=0, firstbad=0;
  if(get(M-1)) {ok=0;}
  for(u64 n=0;n<M;n++) if(!get(n)) below++;
  for(u64 n=M;n<=S-M;n++) if(!get(n)){ok=0;firstbad=n;break;}
  printf("D=");for(int i=0;i<r;i++)printf("%llu%s",(unsigned long long)d[i],i<r-1?",":"");
  printf(" k=%d M=%llu m=%d a_m=%llu S_m=%llu next=%llu nonsums_below_M=%llu verdict=%s",k,(unsigned long long)M,m,(unsigned long long)pre[m-1],(unsigned long long)S,(unsigned long long)nextel,(unsigned long long)below,ok?"OK":"FAIL");
  if(!ok) printf(" firstbad=%llu",(unsigned long long)firstbad);
  printf("\n"); return !ok; }
