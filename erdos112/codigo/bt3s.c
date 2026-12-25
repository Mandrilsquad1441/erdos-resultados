// bt3s.c = bt3.c plus orderly (lexicographic) rejection under multipliers when the least gcd is 1.
// Exhaustive search of circulant oriented graphs Cay(Z_N,S) with no transitive triangle
// and no independent A-set.  No TT_3  <=>  S sum-free ((S+S) ∩ S = ∅); oriented <=> S ∩ -S = ∅.
// WLOG (multipliers of Z_N^*): the least gcd(x,N) over x in S∪-S is g and g ∈ S; we loop over divisors g.
// usage: bt3 N A [maxprint]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int N,A,half; static u128 FULL;
static int S[64], ns; static u128 Sm, Em; // S mask, E = S ∪ -S mask (bit d set iff difference d is an edge)
static int gmin; static int gcdN[130];
static long nsol, nodes; static int maxprint=3;
#define B(v) (((u128)1)<<(v))
static inline int pc(u128 x){ return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64)); }
static inline int ctz(u128 x){ uint64_t lo=(uint64_t)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((uint64_t)(x>>64)); }
static int gcd(int a,int b){ while(b){int t=a%b;a=b;b=t;} return a; }
static inline u128 rotl(u128 m,int v){ return ((m<<v)|(m>>(N-v)))&FULL; } // v in 1..N-1
// interval: is there an independent set of size >= need inside cand (increasing choice), differences via Em (no wrap)
static int indI(u128 cand,int need){ if(need<=0) return 1; if(pc(cand)<need) return 0;
  while(cand){ int v=ctz(cand); cand&=cand-1; if(pc(cand)<need-1) return 0;
    if(indI(cand&~(Em<<v),need-1)) return 1; } return 0; }
// circle: independent set of size >= need inside cand, adjacency = rotations of Em
static int indC(u128 cand,int need){ if(need<=0) return 1; if(pc(cand)<need) return 0;
  while(cand){ int v=ctz(cand); cand&=cand-1; if(pc(cand)<need-1) return 0;
    if(indC(cand&~rotl(Em,v),need-1)) return 1; } return 0; }
static int invN[130];
// state of pair d in S: 0 = d in S, 1 = -d in S, 2 = neither (order 0<1<2)
static inline int stS(int d){ return (Sm&B(d))?0:((Sm&B(N-d))?1:2); }
// With pairs 1..j-1 decided and 1 in S: is there a unit s in S (or -s in S) such that T = s^{-1} S (resp. (-s)^{-1} S... no: only s in S)
// is lexicographically smaller than S on a prefix that is already decided?  T contains 1, so T is also in the search space.
static int noncanon(int j){
  for(int i=0;i<ns;i++){ int s=S[i]; if(s==1||gcdN[s]!=1) continue;
    for(int d=1;d<j;d++){ int e=(int)(((long)s*d)%N); int p=e<N-e?e:N-e;   // pair index of s*d
      if(p>=j) break;                       // undecided in S: cannot compare further
      int tT=(Sm&B(e))?0:((Sm&B(N-e))?1:2); // state of pair d in T = s^{-1}S : d in T <=> s*d in S
      int tS=stS(d);
      if(tT<tS) return 1; if(tT>tS) break; } }
  return 0; }
static int canadd(int c){ if(Sm&B((2*c)%N)) return 0;
  for(int i=0;i<ns;i++){ int a=S[i]; if(Sm&B((c+a)%N)) return 0; if(Sm&B((c-a+N)%N)) return 0; if((2*a)%N==c) return 0; }
  return 1; }
static void rec(int j){ nodes++;
  if(gmin==1 && ns>1 && noncanon(j)) return;
  if(j>half){ // final: alpha of the circulant graph <= A-1 ?
    u128 cand=FULL&~Em&~B(0); if(indC(cand,A-1)) return;
    nsol++; if(nsol<=maxprint){ printf("SOL N=%d A=%d S =",N,A); for(int v=1;v<N;v++) if(Sm&B(v)) printf(" %d",v); printf("\n"); fflush(stdout);} return; }
  int g=gcdN[j];
  // option edge: j in S or N-j in S
  if(g>=gmin && ns<A-1){
    for(int o=0;o<2;o++){ int c=o? N-j : j;
      if(j==gmin && o==1) continue;          // WLOG gmin itself is in S
      if(!canadd(c)) continue;
      S[ns++]=c; Sm|=B(c); Em|=B(j)|B(N-j);
      rec(j+1);
      ns--; Sm&=~B(c); Em&=~(B(j)|B(N-j)); }
  }
  // option none (not allowed for j==gmin)
  if(j!=gmin){
    // new independent sets in the interval [0..j] must contain 0 and j
    u128 cand=(B(j)-1)&~B(0); cand&=~Em;            // v with v not adjacent to 0
    // v not adjacent to j: j-v not in Em  -> reverse test done elementwise
    u128 c2=0; { u128 t=cand; while(t){ int v=ctz(t); t&=t-1; if(!(Em&B(j-v))) c2|=B(v);} }
    if(indI(c2,A-2)) return;
    rec(j+1);
  }
}
int main(int argc,char**argv){ N=atoi(argv[1]); A=atoi(argv[2]); if(argc>3) maxprint=atoi(argv[3]);
  if(N>127||N<3) return 1; FULL=B(N)-1; half=(N-1)/2; for(int x=1;x<N;x++) gcdN[x]=gcd(x,N);
  long tot=0;
  for(gmin=1;gmin<=half;gmin++){ if(N%gmin) continue; ns=0; Sm=0; Em=0; nsol=0; rec(1); tot+=nsol; }
  printf("RESULT N=%d A=%d solutions(up to the WLOG)=%ld nodes=%ld\n",N,A,tot,nodes); return 0; }
