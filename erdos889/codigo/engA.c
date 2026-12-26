// Erdos #889, engine A: certify v0(n) >= 3 for every n in [A, B).
// v(n,k) = #{p prime : p | n+k, p > k};  v0(n) = max_k v(n,k).
// Blocks of length H = 2^h, Q = 2H.  If block j+1 contains m with three distinct
// prime factors >= Q, then every n in block j has v(n, m-n) >= 3 (0 <= m-n < 2H = Q).
// Witnesses: m = p1*p2*t, p1 < p2 primes in [Q, cQ), gpf(t) > p2 (so each m is produced once).
// Blocks not certified this way go to an exact local sieve (tier 2): a lower bound
// for v(n,k) from the primes <= Y plus "cofactor > 1".  Anything still open is printed.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef uint32_t u32;
static u32 *sp; static int nsp;           // primes <= Y for tier 2
static u64 unresolved = 0, tier2blocks = 0;
static void tier2(u64 lo, u64 len, u64 nlo, u64 nhi, u32 Y){
    // decide every n in [nlo, nhi) (subset of [lo, lo+len)) with witnesses m in [lo, lo+len)
    static u64 *rem = 0; static uint16_t *s = 0; static u64 cap = 0;
    if (len > cap){ cap = len; rem = realloc(rem, cap*8); s = realloc(s, cap*6); }
    for (u64 i = 0; i < len; i++) rem[i] = lo + i;
    memset(s, 0, len*6);
    for (int a = 0; a < nsp; a++){ u32 p = sp[a]; if (p > Y) break;
        u64 f = (lo + p - 1)/p*p - lo;
        for (u64 i = f; i < len; i += p){
            do rem[i] /= p; while (rem[i] % p == 0);
            s[3*i+2] = s[3*i+1]; s[3*i+1] = s[3*i]; s[3*i] = (uint16_t)p; } }
    // downward pass
    int64_t best = INT64_MAX; // min over m' >= m of m' - L3(m')
    for (u64 i = len; i-- > 0; ){
        u64 m = lo + i; if (m == 0) continue;
        u32 L3 = (rem[i] > 1) ? s[3*i+1] : s[3*i+2];
        if (L3){ int64_t v = (int64_t)m - L3; if (v < best) best = v; }
        if (m >= nlo && m < nhi && !(best < (int64_t)m)){ printf("OPEN %llu\n", (unsigned long long)m); unresolved++; }
    }
}
#ifdef AUDIT
static int is_prime_td(u64 x){ if (x < 2) return 0; for (u64 d = 2; d*d <= x; d++) if (x % d == 0) return 0; return 1; }
static u64 audited = 0;
static void audit(u64 m, u64 p1, u64 p2, u64 q, u64 Q, u64 lo, u64 hi){
    if (!(m % p1 == 0 && m % p2 == 0 && m % q == 0 && Q <= p1 && p1 < p2 && p2 < q && m >= lo && m < hi
          && is_prime_td(p1) && is_prime_td(p2) && is_prime_td(q))){ printf("AUDIT FAILED m=%llu\n", (unsigned long long)m); exit(3); }
    audited++; }
#endif
int main(int argc, char **argv){
    if (argc < 5){ fprintf(stderr, "usage: engA A B h c [segbits] [Y] [E]\n"); return 2; }
    u64 A = strtoull(argv[1],0,10), B = strtoull(argv[2],0,10);
    int h = atoi(argv[3]); double c = atof(argv[4]);
    int sb = argc > 5 ? atoi(argv[5]) : 24; u32 Y = argc > 6 ? atoi(argv[6]) : 5000; u64 E = argc > 7 ? strtoull(argv[7],0,10) : 1000;
    u64 H = 1ULL << h, Q = 2*H; u64 PH = (u64)(c*Q);
    // primes up to max(PH, Y)
    u64 lim = PH > Y ? PH : Y; char *comp = calloc(lim+1,1); u32 *pr = malloc(sizeof(u32)*(lim/2+10)); int np = 0;
    for (u64 i = 2; i <= lim; i++){ if (!comp[i]){ pr[np++] = (u32)i; for (u64 j = i*i; j <= lim; j += i) comp[j] = 1; } }
    sp = pr; nsp = np;
    int ia = 0; while (ia < np && pr[ia] < Q) ia++; int ib = ia; while (ib < np && pr[ib] < PH) ib++;
    u64 jA = A >> h, jB = (B-1) >> h;            // blocks to certify: jA..jB ; need witness in j+1
    u64 Tmax = ((jB+2) << h) / (Q*Q) + 2;
    u32 *gpf = calloc(Tmax+1, 4);
    for (u64 i = 2; i <= Tmax; i++) if (gpf[i] == 0 || 0) { if (gpf[i]==0) for (u64 j = i; j <= Tmax; j += i) gpf[j] = (u32)i; }
    // note: loop above visits i ascending; gpf[i]==0 iff i prime (no smaller prime marked it)... 
    // but later primes overwrite earlier ones, so gpf[j] ends as the largest prime factor.
    u32 *idx = malloc(4*(Tmax+2)); u32 ng = 0;
    for (u64 t = 0; t <= Tmax; t++){ idx[t] = ng; if (t >= 2 && gpf[t] >= Q) ng++; } idx[Tmax+1] = ng;
    u32 *gt = malloc(4*(ng+1)), *gq = malloc(4*(ng+1)); ng = 0;
    for (u64 t = 2; t <= Tmax; t++) if (gpf[t] >= Q){ gt[ng] = (u32)t; gq[ng] = gpf[t]; ng++; }
    u64 SB = 1ULL << sb; u64 *bm = malloc(SB/8);
    u64 hits = 0, blocks = 0, left = 0;
    for (u64 j0 = jA + 1; j0 <= jB + 1; j0 += SB){
        u64 j1 = j0 + SB; if (j1 > jB + 2) j1 = jB + 2;   // witness blocks [j0, j1)
        u64 lo = j0 << h, hi = j1 << h;
        memset(bm, 0, SB/8);
        for (int i1 = ia; i1 < ib; i1++){ u64 p1 = pr[i1]; if (p1*p1*Q >= hi) break;
            for (int i2 = i1+1; i2 < ib; i2++){ u64 p2 = pr[i2]; u64 d = p1*p2;
                u64 thi = (hi-1)/d; if (thi < Q) break;
                u64 tlo = (lo + d - 1)/d; if (tlo > thi) continue; if (thi > Tmax) thi = Tmax;
                u32 g1 = idx[thi+1];
                for (u32 g = idx[tlo]; g < g1; g++){ u32 q = gq[g]; if (q <= p2) continue;
                    
#ifdef AUDIT
                    audit(d*gt[g], p1, p2, q, Q, lo, hi);
#endif
                    u64 b = ((d*gt[g]) >> h) - j0; bm[b>>6] |= 1ULL << (b&63); hits++; } } }
        for (u64 j = j0; j < j1; j++){ blocks++; u64 b = j - j0;
            if (!((bm[b>>6] >> (b&63)) & 1)){ left++; tier2blocks++;
                u64 blo = (j-1) << h; u64 nlo = blo < A ? A : blo, nhi = blo + H > B ? B : blo + H;
                tier2(blo, H + E, nlo, nhi, Y); } }
    }
    printf("A=%llu B=%llu h=%d H=%llu Q=%llu c=%g primes[%u..%llu) n=%d Tmax=%llu good=%u Y=%u E=%llu\n",
        (unsigned long long)A,(unsigned long long)B,h,(unsigned long long)H,(unsigned long long)Q,c,pr[ia],(unsigned long long)PH,ib-ia,(unsigned long long)Tmax,ng,Y,(unsigned long long)E);
    printf("blocks=%llu hits=%llu tier2_blocks=%llu open=%llu\n",(unsigned long long)blocks,(unsigned long long)hits,(unsigned long long)left,(unsigned long long)unresolved);
#ifdef AUDIT
    printf("audited witnesses: %llu, all good\n", (unsigned long long)audited);
#endif
    printf(unresolved ? "RESULT: OPEN VALUES LISTED ABOVE\n" : "RESULT: v0(n)>=3 for every n in [A,B)\n");
    return 0;
}
