/* Own check of Theorem B of the #879 write-up.
   C(u,v,K;t): pi(floor(u(t+1)/v)) + 1 + pi(floor(v(t+1)/(uK))) <= pi(t), for all 1 <= t < T (T=10^9): report every failure range.
   Literal Supply(u,v,K,n): for all d>=1 with K d^2 <= n: pi(floor(v d/u)) + 1 + pi(floor(u n/(v d))) <= pi(floor(n/d)), for n in [A,B]. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long u64;
static uint64_t *bits; static uint32_t *cum; static u64 T;
/* bit i of odd-sieve represents 2i+1 ; set = composite */
static u64 pi(u64 x){ if(x<2) return 0; if(x==2) return 1; u64 i=(x-1)/2; /* odd numbers 1..x -> indices 0..i */ u64 w=i>>6; u64 c=cum[w];
  uint64_t word=~bits[w]; int sh=(int)(i&63); word = (sh==63)? word : (word & ((2ULL<<sh)-1)); c+=__builtin_popcountll(word); return c - 1 /* the number 1 */ + 1 /* the prime 2 */; }
static int C(u64 u,u64 v,u64 K,u64 t){ return pi(u*(t+1)/v) + 1 + pi(v*(t+1)/(u*K)) <= pi(t); }
static int Supply(u64 u,u64 v,u64 K,u64 n){ for(u64 d=1; K*d*d<=n; d++) if(!(pi(v*d/u)+1+pi(u*n/(v*d)) <= pi(n/d))) return 0; return 1; }
int main(int argc,char**argv){ T=strtoull(argv[1],0,10); u64 A=strtoull(argv[2],0,10), Bn=strtoull(argv[3],0,10);
  u64 nb=(T/2)+2; u64 nw=(nb>>6)+2; bits=calloc(nw,8); cum=malloc(4*(nw+1));
  for(u64 i=1; ; i++){ u64 p=2*i+1; if(p*p>T+2) break; if(bits[i>>6]>>(i&63)&1) continue; for(u64 j=(p*p)/2; j<nb; j+=p) bits[j>>6]|=1ULL<<(j&63); }
  /* mark indices beyond T as composite so they never count */
  for(u64 j=(T+1)/2+1; j<(nw<<6); j++) bits[j>>6]|=1ULL<<(j&63);
  u64 c=0; for(u64 w=0;w<nw;w++){ cum[w]=(uint32_t)c; c+=__builtin_popcountll(~bits[w]); }
  printf("self-test: pi(10^6)=%llu pi(10^7)=%llu pi(10^8)=%llu pi(%llu)=%llu\n",pi(1000000),pi(10000000),pi(100000000),T,pi(T));
  u64 cs[2][3]={{5,9,6},{12,13,48}};
  for(int k=0;k<2;k++){ u64 last=0,fails=0; for(u64 t=1;t<T-1;t++){ if(!C(cs[k][0],cs[k][1],cs[k][2],t)){ last=t; fails++; } }
    printf("C(%llu,%llu,%llu;t) for 1<=t<%llu: %llu failures, last failure t=%llu\n",cs[k][0],cs[k][1],cs[k][2],T-1,fails,last); }
  for(int k=0;k<2;k++){ u64 last=0,fails=0; for(u64 n=A;n<=Bn;n++) if(!Supply(cs[k][0],cs[k][1],cs[k][2],n)){ last=n; fails++; }
    printf("literal Supply(%llu,%llu,%llu,n) for %llu<=n<=%llu: %llu failures, last failure n=%llu\n",cs[k][0],cs[k][1],cs[k][2],A,Bn,fails,last); }
  return 0; }
