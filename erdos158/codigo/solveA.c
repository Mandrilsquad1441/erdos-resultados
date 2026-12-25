// solveA.c -- exhaustive search for k-point B_2[2] sets {0=a_0<...<a_{k-1}=L}
// (every integer has at most 2 representations a+a', a<=a').  Bitmask version.
// usage: solveA k L [M r]   (L(1..k-1) read from table TAB below; M,r: split on (a_1,a_2) counter)
// prints: nodes, number of solutions found (with a_1 <= L-a_{k-2}), and the solutions.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
static int K, L, M = 1, R = 0;
static int TAB[64];            // TAB[m] = known minimum span of m-point B_2[2] set (TAB[0]=TAB[1]=0)
static int a[64];
static u64 nodes = 0, nsol = 0, splitc = 0;
static const u128 ONE = 1;
static inline int ctz128(u128 x){ u64 lo=(u64)x; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((u64)(x>>64)); }
static inline int pc128(u128 x){ return __builtin_popcountll((u64)x)+__builtin_popcountll((u64)(x>>64)); }
static inline u128 below(int n){ return n>=128 ? ~(u128)0 : ((ONE<<n)-1); } // bits 0..n-1
// state: A = element mask, Rv = reversed mask (bit L-a), c1lo/c1hi = sums with >=1 rep, c2lo/c2hi = sums with 2 reps, forb
static void rec(int i, u128 A, u128 Rv, u128 c1lo, u128 c1hi, u128 c2lo, u128 c2hi, u128 forb){
    // choose a_i, i in 1..K-2
    int lb = a[i-1]+1, ub = L - TAB[K-i];
    for(int j=0;j<i;j++){ int v=a[j]+TAB[i-j+1]; if(v>lb) lb=v; }
    if(i==1){ int v=(L-TAB[K-2])/2; if(v<ub) ub=v; }
    else { int v=L-a[1]-TAB[K-1-i]; if(v<ub) ub=v; }
    if(lb>ub) return;
    u128 cand = ~forb & below(ub+1) & ~below(lb);
    int rem = K-1-i; // elements still to place including this one
    if(rem>1){ // cheap counting prune: need rem available positions in [lb, L-1]
        u128 all = ~forb & below(L) & ~below(lb);
        if(pc128(all) < rem) return;
    }
    while(cand){
        int x = ctz128(cand); cand &= cand-1;
        nodes++;
        a[i]=x;
        if(i==2 && M>1){ if((splitc++ % (u64)M) != (u64)R) continue; }
        if(i==K-2){
            nsol++;
            printf("SOL k=%d L=%d [",K,L); for(int j=0;j<K-1;j++) printf("%d,",a[j]); printf("%d]\n",L);
            continue;
        }
        // new sums S = (A<<x) | bit(2x)
        u128 Slo = (A<<x), Shi = (A>>(128-x));
        if(2*x<128) Slo |= ONE<<(2*x); else Shi |= ONE<<(2*x-128);
        u128 Nlo = Slo & c1lo, Nhi = Shi & c1hi;
        u128 n2lo = c2lo|Nlo, n2hi = c2hi|Nhi;
        u128 A2 = A | (ONE<<x), Rv2 = Rv | (ONE<<(L-x));
        u128 f = forb | (n2lo>>x) | (n2hi<<(128-x));
        u128 t = Nlo;
        while(t){ int s=ctz128(t); t&=t-1;
            if(s>=L) f |= Rv2<<(s-L); else f |= Rv2>>(L-s);
            if(!(s&1)) f |= ONE<<(s>>1); }
        t = Nhi;
        while(t){ int s=128+ctz128(t); t&=t-1;
            f |= Rv2<<(s-L);            // s-L <= L < 128
            if(!(s&1)) f |= ONE<<(s>>1); }
        rec(i+1, A2, Rv2, c1lo|Slo, c1hi|Shi, n2lo, n2hi, f);
    }
}
int main(int argc,char**argv){
    if(argc<3){ fprintf(stderr,"usage: solveA k L [M r] (table on stdin: L(1) L(2) ... )\n"); return 2; }
    K=atoi(argv[1]); L=atoi(argv[2]); if(argc>=5){ M=atoi(argv[3]); R=atoi(argv[4]); }
    if(K<4 || L>=100){ fprintf(stderr,"need k>=4, L<100\n"); return 2; }
    TAB[0]=0; for(int m=1;m<K;m++){ if(scanf("%d",&TAB[m])!=1){ fprintf(stderr,"table too short\n"); return 2; } }
    a[0]=0; a[K-1]=L;
    // initial set {0,L}: sums 0, L, 2L (each once)
    u128 A = ONE | (ONE<<L), Rv = ONE | (ONE<<L);
    u128 c1lo=ONE, c1hi=0;
    if(L<128) c1lo |= ONE<<L; else c1hi |= ONE<<(L-128);
    if(2*L<128) c1lo |= ONE<<(2*L); else c1hi |= ONE<<(2*L-128);
    rec(1, A, Rv, c1lo, c1hi, 0, 0, 0);
    printf("DONE k=%d L=%d M=%d r=%d nodes=%llu sols=%llu\n",K,L,M,R,(unsigned long long)nodes,(unsigned long long)nsol);
    return 0;
}
