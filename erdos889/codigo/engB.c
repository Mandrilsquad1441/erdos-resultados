// Erdos #889, engine B (written separately from engine A): certify v0(n) >= 3 on [A, B).
// Blocks of length H (any integer), Q = 3H.  A "witness" is m = s*p1*p2*p3 with primes
// Q <= p1 < p2 < p3 and any integer s >= 1.  If block j+1 or block j+2 holds a witness m,
// then for every n in block j: 0 <= m-n <= 3H-1 < Q, so p1,p2,p3 > m-n and v(n,m-n) >= 3.
// Other blocks: local sieve with the primes <= Y; coverage counted with a difference array.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned long long ull;
static unsigned *PR; static unsigned NPR;
static ull n_open = 0;
static void local_check(ull w, ull wl, ull a, ull b, unsigned Y){
    // window [w, w+wl); decide n in [a,b) inside it
    unsigned *t1 = calloc(wl, 4), *t2 = calloc(wl, 4), *t3 = calloc(wl, 4);
    ull *acc = malloc(wl*8); int *df = calloc(wl+2, sizeof(int));
    for (ull i = 0; i < wl; i++) acc[i] = 1;
    for (unsigned k = 0; k < NPR && PR[k] <= Y; k++){ ull p = PR[k];
        ull st = w % p ? p - w % p : 0;
        for (ull i = st; i < wl; i += p){ t3[i] = t2[i]; t2[i] = t1[i]; t1[i] = (unsigned)p; }
        for (ull pe = p; pe <= w + wl; pe *= p){
            ull s2 = w % pe ? pe - w % pe : 0;
            for (ull i = s2; i < wl; i += pe) acc[i] *= p; } }
    for (ull i = 0; i < wl; i++){ ull m = w + i; if (!m) continue;
        unsigned third = (acc[i] != m) ? t2[i] : t3[i];   // acc != m : a prime > Y divides m
        if (!third) continue;
        ull from = m - third + 1; if (from < w) from = w;   // n in [from, m] has v(n, m-n) >= 3
        df[from - w]++; df[i + 1]--; }
    int c = 0;
    for (ull i = 0; i < wl; i++){ c += df[i]; ull n = w + i;
        if (n >= a && n < b && c == 0){ printf("OPEN %llu\n", n); n_open++; } }
    free(t1); free(t2); free(t3); free(acc); free(df);
}
#ifdef AUDIT
static int is_prime_td(ull x){ if (x < 2) return 0; for (ull d = 2; d*d <= x; d++) if (x % d == 0) return 0; return 1; }
static ull audited = 0;
static void audit(ull m, ull p1, ull p2, ull q, ull Q, ull lo, ull hi){ /* q = p3 */
    if (!(m % p1 == 0 && m % p2 == 0 && m % q == 0 && Q <= p1 && p1 < p2 && p2 < q && m >= lo && m < hi
          && is_prime_td(p1) && is_prime_td(p2) && is_prime_td(q))){ printf("AUDIT FAILED m=%llu\n", m); exit(3); }
    audited++; }
#endif
int main(int argc, char **argv){
    if (argc < 5){ fprintf(stderr, "usage: engB A B H c [segblocks] [Y] [E]\n"); return 2; }
    ull A = strtoull(argv[1],0,10), B = strtoull(argv[2],0,10), H = strtoull(argv[3],0,10);
    double cf = atof(argv[4]);
    ull SB = argc > 5 ? strtoull(argv[5],0,10) : 50000000ULL; unsigned Y = argc > 6 ? (unsigned)atoi(argv[6]) : 6000; ull E = argc > 7 ? strtoull(argv[7],0,10) : 1200;
    ull Q = 3*H, PH = (ull)(cf*Q);
    int hs = -1; if ((H & (H-1)) == 0){ hs = 0; while ((1ULL << hs) < H) hs++; }   // H a power of two: shift instead of divide
    ull jA = A / H, jB = (B - 1) / H;
    ull top = (jB + 4) * H;
    ull Tmax = top / (Q*Q) + 2;
    ull lim = Tmax; if (lim < PH) lim = PH; if (lim < Y) lim = Y; lim += 2;
    // odd-only sieve
    unsigned char *odd = calloc(lim/2 + 2, 1);            // odd[i] : 2i+1 composite
    for (ull i = 1; (2*i+1)*(2*i+1) <= lim; i++) if (!odd[i]) for (ull j = (2*i+1)*(2*i+1)/2; 2*j+1 <= lim; j += 2*i+1) odd[j] = 1;
    unsigned *pi = malloc(4*(lim + 2)); PR = malloc(4*(lim/2 + 16)); NPR = 0;
    pi[0] = pi[1] = 0;
    for (ull x = 2; x <= lim; x++){ int isp = (x == 2) || ((x & 1) && !odd[x/2]); if (isp) PR[NPR++] = (unsigned)x; pi[x] = NPR; }
    unsigned ia = cf > 0 ? pi[Q-1] : 0, ib = cf > 0 ? pi[PH-1] : 0;  // cf = 0: every block goes to the local sieve                 // window primes PR[ia..ib)
    ull nbits = SB + 1; ull *bm = malloc((nbits/64 + 2)*8);
    ull marks = 0, nblocks = 0, nlocal = 0;
    for (ull j0 = jA; j0 <= jB; j0 += SB){               // decide blocks j0 .. j1-1
        ull j1 = j0 + SB; if (j1 > jB + 1) j1 = jB + 1;
        ull w0 = j0 + 1;                                  // witness blocks w0 .. w0+(j1-j0)
        ull lo = w0 * H, hi = (w0 + (j1 - j0) + 1) * H;   // witnesses m in [lo, hi)
        memset(bm, 0, (nbits/64 + 2)*8);
        for (unsigned i1 = ia; i1 < ib; i1++){ ull p1 = PR[i1]; if (p1*p1*p1 >= hi) break;
            for (unsigned i2 = i1 + 1; i2 < ib; i2++){ ull p2 = PR[i2], d = p1*p2;
                ull thi = (hi - 1) / d; if (thi <= p2) break;
                ull tlo = (lo + d - 1) / d;
                for (ull s = 1; ; s++){ ull xh = thi / s; if (xh <= p2) break;
                    ull xl = (tlo + s - 1) / s; if (xl <= p2) xl = p2 + 1;
                    if (xl > xh) continue;
                    ull ds = d * s;
                    for (unsigned k = pi[xl - 1]; k < pi[xh]; k++){ ull m = ds * PR[k];
                        
#ifdef AUDIT
                        audit(m, p1, p2, PR[k], Q, lo, hi);
#endif
                        ull bidx = (hs >= 0 ? m >> hs : m / H) - w0; bm[bidx >> 6] |= 1ULL << (bidx & 63); marks++; } } } }
        for (ull j = j0; j < j1; j++){ nblocks++; ull x = j - j0;   // bits x (block j+1) and x+1 (block j+2)
            int ok = ((bm[x >> 6] >> (x & 63)) & 1) | ((bm[(x+1) >> 6] >> ((x+1) & 63)) & 1);
            if (!ok){ nlocal++; ull a = j*H < A ? A : j*H, b = (j+1)*H > B ? B : (j+1)*H; local_check(j*H, H + E, a, b, Y); } }
    }
    printf("engB A=%llu B=%llu H=%llu Q=%llu window primes [%u..%llu) count=%u Tmax=%llu Y=%u E=%llu\n", A, B, H, Q, PR[ia], PH, ib - ia, Tmax, Y, E);
    printf("blocks=%llu marks=%llu local_blocks=%llu open=%llu\n", nblocks, marks, nlocal, n_open);
#ifdef AUDIT
    printf("audited witnesses: %llu, all good\n", audited);
#endif
    puts(n_open ? "RESULT: OPEN VALUES LISTED ABOVE" : "RESULT: v0(n)>=3 for every n in [A,B)");
    return 0;
}
