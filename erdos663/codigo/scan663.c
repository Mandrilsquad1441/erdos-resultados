/* scan663.c -- Erdos #663, exact M_k(Q) = min{ n >= 1 : q(n,k) >= Q } by an ORDERED WHEEL SCAN.
 *
 * q(n,k) = least prime not dividing (n+1)(n+2)...(n+k).
 * q(n,k) >= Q  <=>  every prime p < Q divides some n+i (1<=i<=k).
 * Primes p <= k always do. For a prime p > k this means  n mod p in {p-k, ..., p-1}.
 *
 * Method: let S = {primes p : k < p < Q}. Split S into L (the largest primes, as many as fit
 * in the residue budget) and R (the rest). W = prod L. The admissible residues of n mod W
 * (k^|L| of them, built by CRT) are sorted. Then n = t*W + r is enumerated in increasing
 * order (t = 0,1,2,...; r ascending) and the first n >= 1 that also satisfies the condition
 * for every p in R is M_k(Q). This is a plain exhaustive scan in increasing order: no bound,
 * no pruning, so the first hit is the minimum.
 *
 * usage: scan663 k Qlo Qhi [cap [maxcand]]  (all primes Q in [Qlo,Qhi]; cap = max wheel residues;
 *        maxcand: give up (exit 2, no claim) once more than maxcand candidates were tested)
 * output per row: k Q m n q(n,k) seconds candidates
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

typedef unsigned __int128 u128;

static int is_prime_small(int x){ if(x<2) return 0; for(int d=2; d*d<=x; d++) if(x%d==0) return 0; return 1; }

static void print_u128(u128 x){
    char buf[64]; int i=63; buf[i]=0;
    if(x==0){ printf("0"); return; }
    while(x>0){ buf[--i] = '0' + (int)(x%10); x/=10; }
    printf("%s", buf+i);
}

static int cmp_u64(const void*a,const void*b){ uint64_t x=*(const uint64_t*)a, y=*(const uint64_t*)b; return (x>y)-(x<y); }

static long long inv_mod(long long a, long long p){ /* p prime, a not 0 mod p */
    long long r=1, b=((a%p)+p)%p, e=p-2;
    while(e){ if(e&1) r=r*b%p; b=b*b%p; e>>=1; }
    return r;
}

/* q(n,k) computed from the definition: least prime p such that no n+i (1..k) is divisible by p */
static int q_of(u128 n, int k){
    for(int p=2;;p++){
        if(!is_prime_small(p)) continue;
        int ok=0;
        for(int i=1;i<=k;i++) if( (n+(u128)i) % (u128)p == 0 ){ ok=1; break; }
        if(!ok) return p;
    }
}

int main(int argc, char**argv){
    if(argc<4){ fprintf(stderr,"usage: %s k Qlo Qhi [cap]\n",argv[0]); return 1; }
    int k=atoi(argv[1]), Qlo=atoi(argv[2]), Qhi=atoi(argv[3]);
    long long cap = argc>4 ? atoll(argv[4]) : 8000000LL;
    long long maxcand = argc>5 ? atoll(argv[5]) : 0;   /* 0 = no limit; else abort the row (and stop) */
    for(int Q=Qlo; Q<=Qhi; Q++){
        if(!is_prime_small(Q)) continue;
        clock_t c0=clock();
        int S[200], m=0;
        for(int p=k+1;p<Q;p++) if(is_prime_small(p)) S[m++]=p;
        /* choose L = largest primes while k^|L| <= cap and prod L < 2^64 */
        int nL=0; long long cnt=1; u128 Wt=1;
        while(nL<m && cnt*(long long)k <= cap && Wt*(u128)S[m-1-nL] < ((u128)1<<64)){ Wt*=(u128)S[m-1-nL]; cnt*=k; nL++; }
        int L[200], R[200], nR=m-nL;
        for(int i=0;i<nL;i++) L[i]=S[m-1-i];
        for(int i=0;i<nR;i++) R[i]=S[i];          /* ascending: smallest primes first */
        /* build residues mod W */
        u128 W=1;
        uint64_t *res = (uint64_t*)malloc(sizeof(uint64_t)*(size_t)(cnt>0?cnt:1));
        long long nres=1; res[0]=0;
        for(int j=0;j<nL;j++){
            int p=L[j];
            long long Mi = (long long)(W % (u128)p);
            long long invM = inv_mod(Mi,p);
            long long newn = nres*k;
            /* in place expansion from the back */
            for(long long x=nres-1; x>=0; x--){
                uint64_t r=res[x]; long long rm=(long long)(r%(uint64_t)p);
                for(int i=1;i<=k;i++){
                    long long a=p-i;               /* n = -i mod p */
                    long long s=((a-rm)%p+p)%p*invM%p;
                    res[x*k+(i-1)] = (uint64_t)((u128)r + W*(u128)s);
                }
            }
            nres=newn; W*= (u128)p;
        }
        qsort(res, (size_t)nres, sizeof(uint64_t), cmp_u64);
        /* residues mod the first NB primes of R, as bytes (the others are computed on demand) */
        int NB = nR<4 ? nR : 4;
        unsigned char *rm = NULL;
        if(NB>0){
            rm=(unsigned char*)malloc((size_t)nres*NB);
            for(long long x=0;x<nres;x++) for(int i=0;i<NB;i++) rm[x*NB+i]=(unsigned char)(res[x]%(uint64_t)R[i]);
        }
        int Wm[200], bm[200], lo[200];
        for(int i=0;i<nR;i++){ Wm[i]=(int)(W%(u128)R[i]); bm[i]=0; lo[i]=R[i]-k; }
        u128 ans=0; long long cand=0; int found=0;
        for(unsigned long long t=0; !found; t++){
            for(long long x=0;x<nres;x++){
                cand++;
                const unsigned char* q=rm? rm+x*NB : NULL;
                int ok=1;
                for(int i=0;i<NB;i++){
                    int v=bm[i]+q[i]; if(v>=R[i]) v-=R[i];
                    if(v<lo[i]){ ok=0; break; }
                }
                if(ok) for(int i=NB;i<nR;i++){
                    int v=bm[i]+(int)(res[x]%(uint64_t)R[i]); if(v>=R[i]) v-=R[i];
                    if(v<lo[i]){ ok=0; break; }
                }
                if(ok){
                    u128 n=(u128)t*W+res[x];
                    if(n>=1){ ans=n; found=1; break; }
                }
            }
            for(int i=0;i<nR;i++){ bm[i]+=Wm[i]; if(bm[i]>=R[i]) bm[i]-=R[i]; }
            if(!found && maxcand>0 && cand>maxcand) break;
        }
        if(!found){ printf("%d %d %d ABORTED_after_%lld_candidates\n",k,Q,m,cand); fflush(stdout); free(res); free(rm); return 2; }
        int qq=q_of(ans,k);
        double sec=(double)(clock()-c0)/CLOCKS_PER_SEC;
        printf("%d %d %d ",k,Q,m); print_u128(ans); printf(" %d %.2f %lld\n",qq,sec,cand);
        fflush(stdout);
        free(res); free(rm);
    }
    return 0;
}
