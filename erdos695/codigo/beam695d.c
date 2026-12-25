/* beam695.c -- Erdos #695: search for short prime chains q1 < q2 < ... < qh with
 * q_{i+1} = 1 (mod q_i), to get UPPER BOUNDS for M_h = least possible q_h.
 * Heuristic (beam) search: it proves nothing about minimality. Every chain it prints is
 * re-verified independently (verify695.py: divisibility + Pocklington primality certificates).
 *
 * Level sets: lev[1] = {2}. lev[j+1] = the W smallest distinct primes among
 *   (a) all primes p <= S0 whose Pratt height is >= j+1 (exact sieve), and
 *   (b) p = m*q + 1 with q in lev[j], m even, 2 <= m <= 2K (m = 1 also for q = 2), p < 2^63.
 * Each element keeps one parent (a prime q | p-1 that lies in the previous level, or, for
 * sieve elements, the sieve's best parent), so a chain can be read back.
 * usage: beam695d H W K S0 [DUMPFILE [DUMPFROM]]   prints the best (smallest) element of every level with its chain;
 *        with DUMPFILE, also writes every level >= DUMPFROM as lines "level p parent" (for beam_top.py)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64; typedef unsigned __int128 u128;

/* ---------- 64-bit Montgomery Miller-Rabin (deterministic for n < 2^64) ---------- */
static inline u64 mont_inv(u64 n){ u64 x=n; for(int i=0;i<6;i++) x*=2-n*x; return x; }
static inline u64 redc(u128 t, u64 n, u64 ninv){ u64 m=(u64)t*(-ninv); u128 r=(t+(u128)m*n)>>64; /* may overflow if n>=2^63 */ return r>=n? (u64)(r-n):(u64)r; }
static inline u64 mmul(u64 a,u64 b,u64 n,u64 ninv){ return redc((u128)a*b,n,ninv); }
static int sprp(u64 n, u64 a){
    if(a%n==0) return 1;
    u64 ninv=mont_inv(n);
    u64 r1=(u64)(((u128)1<<64)%n);           /* R mod n */
    u64 r2=(u64)(((u128)r1*r1)%n);           /* R^2 mod n */
    u64 d=n-1; int s=0; while(!(d&1)){ d>>=1; s++; }
    u64 x=mmul(a%n,r2,n,ninv), y=r1;         /* x = aR, y = 1R */
    u64 e=d; while(e){ if(e&1) y=mmul(y,x,n,ninv); x=mmul(x,x,n,ninv); e>>=1; }
    u64 one=r1, mone=n-r1;
    if(y==one||y==mone) return 1;
    for(int i=1;i<s;i++){ y=mmul(y,y,n,ninv); if(y==mone) return 1; if(y==one) return 0; }
    return 0;
}
static int is_prime64(u64 n){
    if(n<2) return 0;
    static const int sp[]={2,3,5,7,11,13,17,19,23,29,31,37};
    for(int i=0;i<12;i++){ if(n==(u64)sp[i]) return 1; if(n%sp[i]==0) return 0; }
    static const u64 B[]={2,325,9375,28178,450775,9780504,1795265022};
    for(int i=0;i<7;i++) if(!sprp(n,B[i])) return 0;
    return 1;
}

typedef struct { u64 p, par; } E;
static int cmpE(const void*a,const void*b){ u64 x=((const E*)a)->p, y=((const E*)b)->p; return (x>y)-(x<y); }

static uint8_t *hgt; static uint32_t *bpar; static u64 S0;   /* sieve: height and best parent for n<=S0 */

int main(int argc,char**argv){
    if(argc<5){ fprintf(stderr,"usage: %s H W K S0\n",argv[0]); return 1; }
    int H=atoi(argv[1]); long W=atol(argv[2]); int K=atoi(argv[3]); S0=strtoull(argv[4],0,10);
    FILE *dump = (argc>5)? fopen(argv[5],"w") : NULL; int dfrom = (argc>6)? atoi(argv[6]) : 1;
    /* sieve heights up to S0 with smallest prime factor table */
    uint32_t *spf=calloc(S0+1,sizeof(uint32_t)); hgt=calloc(S0+1,1); bpar=calloc(S0+1,sizeof(uint32_t));
    for(u64 i=2;i<=S0;i++) if(!spf[i]){ for(u64 j=i;j<=S0;j+=i) if(!spf[j]) spf[j]=(uint32_t)i; }
    for(u64 p=2;p<=S0;p++){
        if(spf[p]!=p) continue;
        if(p==2){ hgt[p]=1; bpar[p]=0; continue; }
        u64 n=p-1; int best=0; u64 bq=0;
        while(n>1){ u64 q=spf[n]; while(n%q==0) n/=q; if(hgt[q]>best){best=hgt[q]; bq=q;} }
        hgt[p]=(uint8_t)(best+1); bpar[p]=(uint32_t)bq;
    }
    free(spf);
    E **lev=calloc(H+2,sizeof(E*)); long *nl=calloc(H+2,sizeof(long));
    lev[1]=malloc(sizeof(E)); lev[1][0].p=2; lev[1][0].par=0; nl[1]=1;
    static const int tp[]={3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
    const int NT=24;
    for(int j=1;j<H;j++){
        size_t cap=4000000, nc=0;
        E *C=malloc(cap*sizeof(E));
        /* (a) sieve primes of height >= j+1 */
        for(u64 p=3;p<=S0;p+=2) if(hgt[p]>=j+1){ if(nc>=cap){cap*=2; C=realloc(C,cap*sizeof(E));} C[nc].p=p; C[nc].par=bpar[p]; nc++; }
        /* (b) expansions */
        for(long a=0;a<nl[j];a++){
            u64 q=lev[j][a].p;
            int qr[24]; for(int t=0;t<NT;t++) qr[t]=(int)(q%tp[t]);
            int mstart = (q==2)?1:2, mstep=(q==2)?1:2;
            for(int m=mstart;m<=2*K;m+=mstep){
                u128 pp=(u128)m*q+1; if(pp>=((u128)1<<63)) break;
                u64 p=(u64)pp;
                if(p<=S0) continue;                 /* already covered exactly by the sieve */
                int bad=0;
                for(int t=0;t<NT;t++){ if(((u64)m*qr[t]+1)%tp[t]==0 && p!=(u64)tp[t]){ bad=1; break; } }
                if(bad) continue;
                if(!is_prime64(p)) continue;
                if(nc>=cap){cap*=2; C=realloc(C,cap*sizeof(E));}
                C[nc].p=p; C[nc].par=q; nc++;
            }
        }
        qsort(C,nc,sizeof(E),cmpE);
        /* dedupe (keep first parent) and truncate to W */
        size_t w=0;
        for(size_t i=0;i<nc && (long)w<W;i++){ if(w>0 && C[w-1].p==C[i].p) continue; C[w++]=C[i]; }
        lev[j+1]=realloc(C,(w?w:1)*sizeof(E)); nl[j+1]=(long)w;
        /* report best of level j+1 with chain */
        if(w==0){ printf("level %d empty\n",j+1); break; }
        u64 chain[200]; int len=0; u64 x=lev[j+1][0].p; int lv=j+1;
        while(lv>=1){
            chain[len++]=x;
            if(lv==1) break;
            /* find x in lev[lv] to get its parent */
            long lo=0, hi=nl[lv]-1, f=-1;
            while(lo<=hi){ long mid=(lo+hi)/2; if(lev[lv][mid].p==x){f=mid;break;} if(lev[lv][mid].p<x) lo=mid+1; else hi=mid-1; }
            u64 par = (f>=0)? lev[lv][f].par : (x<=S0? (u64)bpar[x] : 0);
            if(par==0){ break; }
            x=par; lv--;
        }
        printf("level %d best %llu size %ld maxval %llu chain_len %d :", j+1, (unsigned long long)lev[j+1][0].p, (long)w, (unsigned long long)lev[j+1][w-1].p, len);
        for(int i=len-1;i>=0;i--) printf(" %llu",(unsigned long long)chain[i]);
        printf("\n"); fflush(stdout);
        if(dump && j+1>=dfrom){ for(size_t i=0;i<w;i++){ u64 pp=lev[j+1][i].p, pq=lev[j+1][i].par; if(pq==0 && pp<=S0) pq=bpar[pp]; fprintf(dump,"%d %llu %llu\n",j+1,(unsigned long long)pp,(unsigned long long)pq);} fflush(dump); }
    }
    return 0;
}
