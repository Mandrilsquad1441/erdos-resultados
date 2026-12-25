/* coordinator's own check for #663 (written without reading the lane's programs).
   M_k(Q) = min{ n>=1 : every prime p<Q divides (n+1)...(n+k) }.  Primes p<=k always do; for k<p<Q the
   condition is n mod p in {p-1,...,p-k}.  A CRT tree over these primes (largest first) lists every n in [1,X];
   when the modulus passes X the remaining primes are tested directly.  Expect exactly one n, namely X.
   input lines: k Q idx X        output: k Q X listed=... nodes=... EXACT|CHECK */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned __int128 u128; typedef unsigned long long u64;
static int P[64], np; static int K; static u128 X; static u64 nodes; static int nlisted; static u128 first[4];
static u64 invmod(u64 a, u64 m){ long long t=0,nt=1,r=m,nr=a%m; while(nr){ long long q=r/nr,tmp; tmp=t-q*nt; t=nt; nt=tmp; tmp=r-q*nr; r=nr; nr=tmp; } if(t<0) t+=m; return (u64)t; }
static void rec(int i, u128 r, u128 M){
  nodes++;
  if (M > X){
    if (r>=1 && r<=X){ for(int j=i;j<np;j++){ u64 p=P[j]; u64 res=(u64)(r%p); if (!(res>=p-K)) return; }
      if(nlisted<4) first[nlisted]=r; nlisted++; }
    return; }
  if (i==np){ u128 n = r? r : M; while(n<=X){ if(nlisted<4) first[nlisted]=n; nlisted++; n+=M; } return; }
  u64 p=P[i]; u64 rm=(u64)(r%p), Mm=(u64)(M%p), inv=invmod(Mm,p);
  for (int s=1;s<=K;s++){ u64 target=p-s; u64 t=((target+p-rm)%p)*inv%p; rec(i+1, r+M*(u128)t, M*(u128)p); }
}
static void pr128(u128 v){ char b[50]; int i=49; b[i]=0; if(!v){ putchar('0'); return; } while(v){ b[--i]='0'+(int)(v%10); v/=10; } fputs(b+i,stdout); }
int main(void){
  int k,Q,idx; char xs[64];
  while (scanf("%d %d %d %63s",&k,&Q,&idx,xs)==4){
    X=0; for(char*c=xs;*c;c++) X=X*10+(*c-'0'); K=k; np=0;
    for(int p=Q-1;p>k;p--){ int pr=1; for(int d=2;d*d<=p;d++) if(p%d==0){pr=0;break;} if(pr) P[np++]=p; }
    nodes=0; nlisted=0; rec(0,0,1);
    printf("k=%d Q=%d X=",k,Q); pr128(X); printf(" listed=%d first=",nlisted); if(nlisted) pr128(first[0]);
    printf(" nodes=%llu %s\n",nodes,(nlisted==1&&first[0]==X)?"EXACT":"CHECK"); fflush(stdout);
  }
  return 0; }
