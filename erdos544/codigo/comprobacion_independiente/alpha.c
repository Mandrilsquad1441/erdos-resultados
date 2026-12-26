/* exact independence number + triangle test; input: n, then n lines "deg v1 v2 ..." ; up to 128 vertices (two words) */
#include <stdio.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int n, best; static u128 nb[128];
static int pc(u128 x){ return __builtin_popcountll((uint64_t)x) + __builtin_popcountll((uint64_t)(x>>64)); }
static int ctz(u128 x){ uint64_t lo=(uint64_t)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((uint64_t)(x>>64)); }
static void rec(u128 c, int s){
  if (s + pc(c) <= best) return;
  if (!c){ best = s; return; }
  int vm=-1, dm=-1; u128 t=c;
  while (t){ int i=ctz(t); t &= t-1; int d=pc(nb[i]&c); if (d>dm){dm=d; vm=i;} }
  if (dm==0){ best = s + pc(c); return; }
  rec(c & ~nb[vm] & ~((u128)1<<vm), s+1);
  rec(c & ~((u128)1<<vm), s);
}
int main(){
  while (scanf("%d",&n)==1){
    for (int i=0;i<n;i++){ nb[i]=0; int d; scanf("%d",&d); for(int j=0;j<d;j++){int v; scanf("%d",&v); nb[i] |= (u128)1<<v;} }
    int tri=0; for (int i=0;i<n&&!tri;i++) for (int j=i+1;j<n;j++) if ((nb[i]>>j)&1) if (nb[i]&nb[j]) {tri=1;break;}
    best=0; rec(n==128? ~(u128)0 : (((u128)1<<n)-1), 0);
    printf("%d %d\n", best, tri); fflush(stdout);
  }
  return 0;
}
