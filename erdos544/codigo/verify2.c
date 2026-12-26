/* verify2: second, independent checker of a replacement gadget (C, bitsets).
   Input (text): r t m ; r lines of X-adjacency masks (decimal) ; m lines of Y-adjacency masks (hex) ;
   T ; T lines "tracemask phimask(hex)".
   Checks: X, Y triangle-free; every nonempty independent subset of X is listed exactly once;
   Phi(S) independent; Phi(S) n Phi(S') empty when S n S' empty;
   for every family (2^T) alpha(Y - union Phi) <= alpha(X - union S) + t.
   alpha by plain recursion "take v / drop v" on the lowest vertex with memo-free bound. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
typedef unsigned long long u64;
int r,t,m,T,mode; u64 xa[64], ya[64], tr[64], ph[64];
int alpha(const u64 *adj, u64 c){
  if(!c) return 0;
  int v=__builtin_ctzll(c); u64 c2=c&~(1ULL<<v);
  if(!(adj[v]&c2)) return 1+alpha(adj,c2);          /* isolated in c: take it */
  int a=alpha(adj,c2), b=1+alpha(adj,c2&~adj[v]);
  return a>b?a:b;
}
int indep(const u64 *adj,u64 s){ u64 c=s; while(c){int v=__builtin_ctzll(c); c&=c-1; if(adj[v]&s) return 0;} return 1; }
int main(){
  if(scanf("%d %d %d %d",&r,&t,&m,&mode)!=4) return 2;
  for(int i=0;i<r;i++) scanf("%llu",&xa[i]);
  for(int i=0;i<m;i++) scanf("%llx",&ya[i]);
  scanf("%d",&T); for(int i=0;i<T;i++) scanf("%llu %llx",&tr[i],&ph[i]);
  for(int i=0;i<m;i++) for(int j=0;j<m;j++) if(ya[i]>>j&1){ if(!(ya[j]>>i&1)||(ya[i]&ya[j])){printf("Y bad\n");return 1;} }
  for(int i=0;i<r;i++) for(int j=0;j<r;j++) if(xa[i]>>j&1){ if(!(xa[j]>>i&1)||(xa[i]&xa[j])){printf("X bad\n");return 1;} }
  for(int i=0;i<T;i++){ if(!tr[i]||!indep(xa,tr[i])){printf("trace not a nonempty independent subset\n");return 1;} for(int j=0;j<i;j++) if(tr[i]==tr[j]){printf("dup trace\n");return 1;} }
  if(mode==0){ int cntind=0; for(u64 s=1;s<(1ULL<<r);s++) if(indep(xa,s)) cntind++; if(cntind!=T){printf("trace count bad (full mode)\n");return 1;} }
  for(int i=0;i<T;i++){ if(!indep(ya,ph[i])){printf("T1 fail\n");return 1;} for(int j=0;j<T;j++) if(!(tr[i]&tr[j]) && (ph[i]&ph[j])){printf("T2 fail\n");return 1;} }
  u64 FY=(m==64)?~0ULL:((1ULL<<m)-1), FX=(1ULL<<r)-1; long fams=0; int minslack=99;
  for(u64 f=0; f<(1ULL<<T); f++){
    u64 U=0,Z=0; for(int i=0;i<T;i++) if(f>>i&1){U|=tr[i]; Z|=ph[i];}
    int s=alpha(xa,FX&~U)+t-alpha(ya,FY&~Z); fams++;
    if(s<minslack) minslack=s;
    if(s<0){ printf("A fail family %llu\n",f); return 1; }
  }
  printf("verify2 OK (%s traces): r=%d m=%d t=%d gain=%d traces=%d families=%ld alpha(Y)=%d min slack=%d\n",mode?"restricted":"all",r,m,t,m-r,T,fams,alpha(ya,FY),minslack);
  return 0;
}
