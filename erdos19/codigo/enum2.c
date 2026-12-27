/* Independent second enumerator (C port of enum_indep.py's method, not sharing code with efl_cyc.c).
   A cyclic linear space on Z_n is determined by line0[x] = the line through 0 and x (x != 0).
   Recursion: take the smallest uncovered nonzero difference d; the line through 0 and d is either a subgroup H with d in H
   (all of H\{0} uncovered), or any set L containing 0 and d whose nonzero differences are pairwise distinct and uncovered
   (then its n translates are lines).  Counts spaces, and multiplier classes by Burnside's lemma:
   classes = (1/phi(n)) * sum over spaces S of |{u in Z_n^*: uS = S}|. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
static int n; static u64 FULL; static long long nsp=0, stabsum=0; static int units[64], nu;
static u64 subg[64]; static int nsg;
static u64 line0[64];           /* line through 0 and x, for the current space (set when the orbit is chosen) */
static u64 orbL[64]; static int no;
static inline u64 shift(u64 L,int t){ /* L + t mod n */ t%=n; if(!t) return L; return ((L<<t)|(L>>(n-t)))&FULL; }
static inline u64 mulset(u64 L,int u){ u64 r=0; while(L){ int x=__builtin_ctzll(L); L&=L-1; r|=1ULL<<((x*u)%n); } return r; }
static void finish(void){
  /* fill line0 from the orbits: for each orbit line L and each point p in L, the translate L-p passes through 0 */
  for(int i=0;i<no;i++){ u64 L=orbL[i]; u64 P=L; while(P){ int p=__builtin_ctzll(P); P&=P-1; u64 M=shift(L,n-p); u64 Q=M&~1ULL; while(Q){ int x=__builtin_ctzll(Q); Q&=Q-1; line0[x]=M; } } }
  nsp++;
  int st=0;
  for(int k=0;k<nu;k++){ int u=units[k]; int ok=1; for(int x=1;x<n && ok;x++){ if(mulset(line0[x],u)!=line0[(x*u)%n]) ok=0; } st+=ok; }
  stabsum+=st;
}
static void rec(u64 used);
static void grow(u64 L,u64 D,int start,u64 used){
  orbL[no++]=L; rec(used|D); no--;
  for(int x=start;x<n;x++){ if(L>>x&1) continue; u64 nd=0; int ok=1; u64 P=L;
    while(P){ int y=__builtin_ctzll(P); P&=P-1; int a=(x-y+n)%n, b=(y-x+n)%n; if(a==b){ok=0;break;} u64 m=(1ULL<<a)|(1ULL<<b); if((D|used|nd)&m){ok=0;break;} nd|=m; }
    if(ok) grow(L|(1ULL<<x),D|nd,x+1,used); }
}
static void rec(u64 used){
  u64 freeD=(~used)&FULL&~1ULL; if(!freeD){ finish(); return; }
  int d=__builtin_ctzll(freeD);
  for(int i=0;i<nsg;i++){ u64 H=subg[i]; if((H>>d&1) && !((H&~1ULL)&used)){ orbL[no++]=H; rec(used|(H&~1ULL)); no--; } }
  if((2*d)%n==0) return;
  u64 D=(1ULL<<d)|(1ULL<<(n-d)); if(D&used) return;
  grow(1ULL|(1ULL<<d),D,1,used);
}
static int g(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){
  int lo=atoi(argv[1]),hi=atoi(argv[2]);
  for(n=lo;n<=hi;n++){
    FULL=(n==64)?~0ULL:((1ULL<<n)-1); nsp=0; stabsum=0; nu=0; nsg=0; no=0;
    for(int u=1;u<n;u++) if(g(u,n)==1) units[nu++]=u;
    for(int h=2;h<=n;h++) if(n%h==0){ u64 H=0; for(int i=0;i<h;i++) H|=1ULL<<(i*(n/h)); subg[nsg++]=H; }
    rec(0);
    if(stabsum%nu){ printf("n=%d Burnside not integral!\n",n); return 1; }
    printf("n=%d spaces=%lld classes(Burnside)=%lld\n",n,nsp,stabsum/nu); fflush(stdout);
  }
  return 0;
}
