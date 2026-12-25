/* dfs663.c -- Erdos #663, exact M_k(Q) = min{ n >= 1 : q(n,k) >= Q } by DEPTH-FIRST
 * BRANCH AND BOUND over Chinese-remainder classes. Written separately from scan663.c
 * (different method: no wheel, no sorting, no ordered scan).
 *
 * For each prime p with k < p < Q, q(n,k) >= Q forces n = -i (mod p) for some 1<=i<=k
 * (primes p <= k always divide one of k consecutive integers).
 * The primes are processed in DECREASING order. A node is a class c mod M (0 <= c < M,
 * M = product of the primes fixed so far); every n in the class is >= c. A child fixes the
 * residue mod the next prime p:  c' = c + M*s,  s = (a - c) * M^{-1} mod p,  a = p - i.
 * Children with c' >= U are cut (U = best solution found so far, initially LIMIT), since
 * every n in the child class is >= c'. When M >= U, only s = 0 can stay below U, so the node
 * just tests c mod p. A leaf (all primes fixed) is a solution n = c (c >= 1 automatically,
 * since c = 0 would need p | n for the largest p, which is never admissible).
 * The search is exhaustive below LIMIT = 2^120; the program reports failure if it finds no
 * solution below LIMIT. Children are visited in increasing order of c'.
 *
 * usage: dfs663 k Qlo Qhi     output per row: k Q m n nodes seconds
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef unsigned __int128 u128;

static int ps[256], m, K;
static long long invM[256];      /* inverse of (product of ps[0..j-1]) mod ps[j] */
static u128 Mpre[256];           /* product of ps[0..j-1], saturated at SAT */
static u128 U;
static unsigned long long nodes;
static const u128 LIMIT = ((u128)1)<<120;
static const u128 SAT = ((u128)1)<<126;

static int isp(int x){ if(x<2) return 0; for(int d=2; d*d<=x; d++) if(x%d==0) return 0; return 1; }
static long long pw(long long b,long long e,long long p){ long long r=1; b%=p; while(e){ if(e&1) r=r*b%p; b=b*b%p; e>>=1;} return r; }
static void pr128(u128 x){ char b[64]; int i=63; b[i]=0; if(!x){printf("0");return;} while(x){ b[--i]='0'+(int)(x%10); x/=10;} printf("%s",b+i); }

static void dfs(int j, u128 c){
    nodes++;
    if(j==m){ if(c<U) U=c; return; }
    int p=ps[j];
    u128 M=Mpre[j];
    int cm=(int)(c%(u128)p);
    if(M>=U){                       /* only s=0 can stay below U */
        if(cm>=p-K) dfs(j+1,c);     /* c mod p in {p-K..p-1} */
        return;
    }
    /* children: s_i = (a_i - cm)*inv mod p; c' = c + M*s_i; visit by increasing s */
    int sv[64], cnt=0;
    for(int i=1;i<=K;i++){
        long long a=p-i;
        long long s=((a-cm)%p+p)%p*invM[j]%p;
        sv[cnt++]=(int)s;
    }
    /* insertion sort of s values (c' increasing in s) */
    for(int x=1;x<cnt;x++){ int v=sv[x], y=x-1; while(y>=0 && sv[y]>v){ sv[y+1]=sv[y]; y--; } sv[y+1]=v; }
    for(int x=0;x<cnt;x++){
        u128 cc = c + M*(u128)sv[x];      /* M < U <= 2^120, s < 256: no overflow */
        if(cc>=U) break;                  /* later children are larger */
        dfs(j+1,cc);
    }
}

int main(int argc,char**argv){
    if(argc<4){ fprintf(stderr,"usage: %s k Qlo Qhi\n",argv[0]); return 1; }
    K=atoi(argv[1]); int Qlo=atoi(argv[2]), Qhi=atoi(argv[3]);
    for(int Q=Qlo;Q<=Qhi;Q++){
        if(!isp(Q)) continue;
        clock_t c0=clock();
        m=0;
        for(int p=Q-1;p>K;p--) if(isp(p)) ps[m++]=p;    /* decreasing order */
        u128 M=1;
        for(int j=0;j<m;j++){
            Mpre[j]=M;
            int p=ps[j];
            invM[j]=pw((long long)(M%(u128)p), p-2, p);
            if(M<SAT/ (u128)p) M*=(u128)p; else M=SAT;
        }
        U=LIMIT; nodes=0;
        if(m==0){ U=1; }               /* no condition: n = 1 */
        else dfs(0,0);
        double sec=(double)(clock()-c0)/CLOCKS_PER_SEC;
        printf("%d %d %d ",K,Q,m);
        if(U>=LIMIT) printf("FAIL(no solution below 2^120)"); else pr128(U);
        printf(" %llu %.2f\n",nodes,sec); fflush(stdout);
    }
    return 0;
}
