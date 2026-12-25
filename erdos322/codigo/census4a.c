/* census4a.c -- Program A for Erdos #322, k = 4.
 *
 * For every n <= X computes
 *   u(n) = #{(a,b,c,d) : 1 <= a <= b <= c <= d, a^4+b^4+c^4+d^4 = n}   (unordered)
 *   r(n) = #{(x1,x2,x3,x4) in Z_{>0}^4 : sum x_i^4 = n}                (ordered)
 * Method: sorted list of pair sums p = x^4+y^4 (x <= y).  Every quadruple
 * a<=b<=c<=d is produced exactly once by its canonical split {a,b} | {c,d}
 * (pair i = {a,b}, pair j = {c,d}, condition y_i <= x_j).  r(n) is obtained
 * by adding the number of distinct permutations of (a,b,c,d) (24,12,6,4,1).
 * Windows [W, W+D) over n; hits are written as 32-bit keys
 * (offset<<3 | pattern), bucketed by the high bits of the offset, and counted
 * in a small cache-resident array.  Output: histograms and first occurrences
 * of u and r, cumulative at every power of 10, plus totals (checksums).
 *
 * usage: census4a X [dumpfile]   (dumpfile: write "n u r" for all n, small X only)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

typedef unsigned long long u64;
typedef struct { u64 s; uint16_t x, y; } Pair;

static int cmp_pair(const void *A, const void *B) {
    const Pair *p = A, *q = B;
    if (p->s < q->s) return -1;
    if (p->s > q->s) return 1;
    if (p->x < q->x) return -1;
    if (p->x > q->x) return 1;
    return 0;
}

#define LOGD 27                 /* window size 2^27 */
#define LOGB 16                 /* bucket = 2^16 offsets */
#define NBUCK (1u << (LOGD - LOGB))
#define MAXV 65536              /* max value tracked for u and r */

static const unsigned PERM[8] = {24, 12, 12, 4, 12, 6, 4, 1};

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s X [dump]\n", argv[0]); return 1; }
    u64 X = strtoull(argv[1], 0, 10);
    FILE *dump = argc > 2 ? fopen(argv[2], "w") : NULL;
    clock_t t0 = clock();

    /* pair list: x <= y, x^4 + y^4 <= X - 2 */
    u64 cap = 1 << 20, np = 0;
    Pair *P = malloc(cap * sizeof(Pair));
    for (u64 x = 1; 2 * x * x * x * x <= X; x++) {
        u64 x4 = x * x * x * x;
        for (u64 y = x;; y++) {
            u64 s = x4 + y * y * y * y;
            if (s + 2 > X) break;
            if (np == cap) { cap *= 2; P = realloc(P, cap * sizeof(Pair)); }
            P[np].s = s; P[np].x = (uint16_t)x; P[np].y = (uint16_t)y; np++;
        }
    }
    qsort(P, np, sizeof(Pair), cmp_pair);
    u64 *S = malloc((np + 1) * sizeof(u64));
    uint16_t *PX = malloc((np + 1) * sizeof(uint16_t)), *PY = malloc((np + 1) * sizeof(uint16_t));
    for (u64 i = 0; i < np; i++) { S[i] = P[i].s; PX[i] = P[i].x; PY[i] = P[i].y; }
    S[np] = ~0ULL; PX[np] = PY[np] = 0;
    free(P);
    uint32_t *ptr = malloc((np + 1) * sizeof(uint32_t));
    fprintf(stderr, "pairs: %llu\n", np);

    u64 bufcap = 1u << 23;
    uint32_t *key = malloc(bufcap * 4), *key2 = malloc(bufcap * 4);
    uint32_t bcnt[NBUCK + 1];
    static uint32_t cr[1 << LOGB];
    static uint16_t cu[1 << LOGB];

    /* statistics */
    static u64 hist_u[MAXV], hist_r[MAXV], first_u[MAXV], first_r[MAXV];
    u64 tot_quads = 0, tot_ord = 0, tot_distinct = 0;

    u64 nextdec = 10; int dec = 1;
    u64 W = 1;
    u64 iact = 0;   /* number of active i (those with 2*S[i] < Wend) */
    while (W <= X) {
        u64 Wend = W + (1ULL << LOGD);
        if (Wend > X + 1) Wend = X + 1;
        if (Wend > nextdec + 1) Wend = nextdec + 1;   /* do not straddle 10^dec */
        /* activate new i */
        while (iact < np && 2 * S[iact] < Wend) { ptr[iact] = (uint32_t)iact; iact++; }
        u64 nk = 0;
        for (u64 i = 0; i < iact; i++) {
            u64 si = S[i];
            u64 j = ptr[i];
            u64 lim = Wend - si;            /* need S[j] < lim */
            unsigned xi = PX[i], yi = PY[i];
            while (S[j] < lim) {
                unsigned xj = PX[j];
                if (yi <= xj) {
                    unsigned yj = PY[j];
                    unsigned code = (xi == yi) | ((yi == xj) << 1) | ((xj == yj) << 2);
                    u64 off = si + S[j] - W;
                    if (nk == bufcap) { fprintf(stderr, "buffer overflow\n"); return 2; }
                    key[nk++] = (uint32_t)((off << 3) | code);
                }
                j++;
            }
            ptr[i] = (uint32_t)j;
        }
        /* bucket */
        memset(bcnt, 0, sizeof bcnt);
        for (u64 k = 0; k < nk; k++) bcnt[(key[k] >> (3 + LOGB)) + 1]++;
        for (unsigned b = 0; b < NBUCK; b++) bcnt[b + 1] += bcnt[b];
        {
            uint32_t pos[NBUCK];
            memcpy(pos, bcnt, sizeof pos);
            for (u64 k = 0; k < nk; k++) key2[pos[key[k] >> (3 + LOGB)]++] = key[k];
        }
        for (unsigned b = 0; b < NBUCK; b++) {
            for (u64 k = bcnt[b]; k < bcnt[b + 1]; k++) {
                uint32_t kk = key2[k], lo = (kk >> 3) & ((1u << LOGB) - 1);
                cr[lo] += PERM[kk & 7]; cu[lo]++;
            }
            for (u64 k = bcnt[b]; k < bcnt[b + 1]; k++) {
                uint32_t kk = key2[k], lo = (kk >> 3) & ((1u << LOGB) - 1);
                if (cu[lo]) {
                    u64 n = W + ((u64)b << LOGB) + lo;
                    unsigned uu = cu[lo], rr = cr[lo];
                    if (uu >= MAXV || rr >= MAXV) { fprintf(stderr, "value overflow\n"); return 3; }
                    tot_distinct++; tot_quads += uu; tot_ord += rr;
                    hist_u[uu]++; hist_r[rr]++;
                    if (!first_u[uu] || n < first_u[uu]) first_u[uu] = n;
                    if (!first_r[rr] || n < first_r[rr]) first_r[rr] = n;
                    if (dump) fprintf(dump, "%llu %u %u\n", n, uu, rr);
                    cu[lo] = 0; cr[lo] = 0;
                }
            }
        }
        W = Wend;
        if (W == nextdec + 1 || W == X + 1) {
            u64 lim = W - 1;
            unsigned maxu = 0, maxr = 0;
            for (unsigned v = 1; v < MAXV; v++) { if (first_u[v]) maxu = v; if (first_r[v]) maxr = v; }
            printf("DECADE X=%llu quads=%llu ordered=%llu distinct=%llu maxu=%u at %llu maxr=%u at %llu time=%.1f\n",
                   lim, tot_quads, tot_ord, tot_distinct, maxu, first_u[maxu], maxr, first_r[maxr],
                   (double)(clock() - t0) / CLOCKS_PER_SEC);
            printf("HISTU X=%llu", lim);
            for (unsigned v = 1; v < MAXV; v++) if (hist_u[v]) printf(" %u:%llu", v, hist_u[v]);
            printf("\n");
            fflush(stdout);
            if (W == nextdec + 1) { nextdec *= 10; dec++; }
        }
    }
    /* final first-occurrence tables */
    printf("FIRSTU");
    for (unsigned v = 1; v < MAXV; v++) if (first_u[v]) printf(" %u:%llu", v, first_u[v]);
    printf("\nFIRSTR");
    for (unsigned v = 1; v < MAXV; v++) if (first_r[v]) printf(" %u:%llu", v, first_r[v]);
    printf("\nHISTR");
    for (unsigned v = 1; v < MAXV; v++) if (hist_r[v]) printf(" %u:%llu", v, hist_r[v]);
    printf("\n");
    if (dump) fclose(dump);
    return 0;
}
