/* census4b.c -- Program B (written separately from census4a.c) for Erdos #322, k = 4.
 *
 * Same quantities u(n) (unordered, 1<=a<=b<=c<=d) and r(n) (ordered) for n <= X,
 * but a different canonical split: the quadruple a<=b<=c<=d is taken once as
 * OUTER pair {a,d} + INNER pair {b,c}.  For a hit (P,Q) of two pair sums the
 * test is: one pair contains a minimum and a maximum of the four numbers.
 * The number of orderings is computed from the run lengths of the sorted
 * quadruple (24 / prod(mult!)).  Counting: 64-bit keys (offset<<5 | perms),
 * LSD radix sort on the offset, then a scan of equal offsets.
 * With option "allhits" r(n) is computed instead from ALL hits with weights
 * w(P)w(Q) (w = number of ordered versions of a pair), independent of the
 * canonical choice; then u comes from the canonical hits only.
 *
 * usage: census4b X [allhits] [big=T] [dumpfile]   (big=T: list every n with u(n) >= T)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

typedef uint64_t U;

static U *SS; static uint32_t *XX, *YY;

static void radix_pairs(U *s, uint32_t *x, uint32_t *y, size_t n) {
    /* sort pairs by s using LSD radix sort, 8 bits at a time, stable */
    U *s2 = malloc(n * sizeof(U)); uint32_t *x2 = malloc(n * 4), *y2 = malloc(n * 4);
    for (int sh = 0; sh < 64; sh += 8) {
        size_t c[257]; memset(c, 0, sizeof c);
        for (size_t k = 0; k < n; k++) c[((s[k] >> sh) & 255) + 1]++;
        for (int b = 0; b < 256; b++) c[b + 1] += c[b];
        for (size_t k = 0; k < n; k++) {
            size_t p = c[(s[k] >> sh) & 255]++;
            s2[p] = s[k]; x2[p] = x[k]; y2[p] = y[k];
        }
        memcpy(s, s2, n * sizeof(U)); memcpy(x, x2, n * 4); memcpy(y, y2, n * 4);
    }
    free(s2); free(x2); free(y2);
}

static unsigned perms_of(unsigned a, unsigned b, unsigned c, unsigned d) {
    unsigned q[4] = {a, b, c, d};
    unsigned den = 1, run = 1;
    static const unsigned fact[5] = {1, 1, 2, 6, 24};
    for (int k = 1; k <= 4; k++) {
        if (k < 4 && q[k] == q[k - 1]) run++;
        else { den *= fact[run]; run = 1; }
    }
    return 24 / den;
}

#define LOGW 26
#define VMAX 70000

int main(int argc, char **argv) {
    U X = strtoull(argv[1], 0, 10);
    int allhits = 0; FILE *dump = NULL; unsigned big = 1000000;
    for (int k = 2; k < argc; k++) {
        if (!strcmp(argv[k], "allhits")) allhits = 1;
        else if (!strncmp(argv[k], "big=", 4)) big = (unsigned)atoi(argv[k] + 4);
        else dump = fopen(argv[k], "w");
    }
    clock_t t0 = clock();
    /* pairs */
    size_t n = 0, cap = 1000;
    SS = malloc(cap * sizeof(U)); XX = malloc(cap * 4); YY = malloc(cap * 4);
    U f4[4000]; unsigned m = 0;
    while (1) { U t = (U)(m + 1); t = t * t * t * t; if (t > X) break; m++; f4[m] = t; }
    for (unsigned x = 1; x <= m; x++)
        for (unsigned y = x; y <= m; y++) {
            U s = f4[x] + f4[y];
            if (s > X - 2) break;
            if (n == cap) { cap *= 2; SS = realloc(SS, cap * sizeof(U)); XX = realloc(XX, cap * 4); YY = realloc(YY, cap * 4); }
            SS[n] = s; XX[n] = x; YY[n] = y; n++;
        }
    radix_pairs(SS, XX, YY, n);
    fprintf(stderr, "B: %zu pairs, m=%u\n", n, m);
    uint32_t *lo = malloc((n + 1) * 4);   /* lo[i]: first j>=i with SS[i]+SS[j] >= current window start */
    size_t active = 0;

    size_t kcap = (size_t)1 << 24;
    U *K = malloc(kcap * sizeof(U)), *K2 = malloc(kcap * sizeof(U));
    U *hu = calloc(VMAX, sizeof(U)), *hr = calloc(VMAX, sizeof(U)), *fu = calloc(VMAX, sizeof(U)), *fr = calloc(VMAX, sizeof(U));
    U quads = 0, ordered = 0, distinct = 0, allsum = 0;

    U pow10 = 10;
    for (U W0 = 1; W0 <= X;) {
        U W1 = W0 + ((U)1 << LOGW);            /* window [W0, W1) */
        if (W1 > pow10 + 1) W1 = pow10 + 1;
        if (W1 > X + 1) W1 = X + 1;
        while (active < n && SS[active] + SS[active] < W1) { lo[active] = (uint32_t)active; active++; }
        size_t nk = 0;
        for (size_t i = 0; i < active; i++) {
            U si = SS[i];
            size_t j = lo[i];
            unsigned xi = XX[i], yi = YY[i];
            for (; j < n; j++) {
                U t = si + SS[j];
                if (t >= W1) break;
                unsigned xj = XX[j], yj = YY[j];
                int iout = (xi <= xj && yj <= yi), jout = (xj <= xi && yi <= yj);
                unsigned pr = 0;
                if (iout) pr = perms_of(xi, xj, yj, yi);
                else if (jout) pr = perms_of(xj, xi, yi, yj);
                if (allhits) {
                    unsigned w = (xi == yi ? 1 : 2) * (xj == yj ? 1 : 2) * (i == j ? 1 : 2);
                    /* key: offset<<6 | canon<<5 | w (w <= 8) */
                    if (nk == kcap) { fprintf(stderr, "overflow\n"); return 2; }
                    K[nk++] = ((t - W0) << 6) | ((U)(pr != 0) << 5) | w;
                } else if (pr) {
                    if (nk == kcap) { fprintf(stderr, "overflow\n"); return 2; }
                    K[nk++] = ((t - W0) << 6) | pr;
                }
            }
            lo[i] = (uint32_t)j;
        }
        /* LSD radix sort by offset (bits 6 .. 6+LOGW-1), two passes of 13 bits */
        for (int sh = 6; sh < 6 + LOGW; sh += 13) {
            static size_t c[(1 << 13) + 1];
            memset(c, 0, sizeof c);
            for (size_t k = 0; k < nk; k++) c[((K[k] >> sh) & 8191) + 1]++;
            for (int b = 0; b < 8192; b++) c[b + 1] += c[b];
            for (size_t k = 0; k < nk; k++) K2[c[(K[k] >> sh) & 8191]++] = K[k];
            U *tmp = K; K = K2; K2 = tmp;
        }
        for (size_t k = 0; k < nk;) {
            U off = K[k] >> 6;
            unsigned uu = 0, rr = 0;
            size_t k2 = k;
            while (k2 < nk && (K[k2] >> 6) == off) {
                if (allhits) { rr += K[k2] & 31; uu += (K[k2] >> 5) & 1; allsum++; }
                else { rr += K[k2] & 63; uu++; }
                k2++;
            }
            k = k2;
            U N = W0 + off;
            if (uu >= VMAX || rr >= VMAX) { fprintf(stderr, "vmax\n"); return 3; }
            distinct++; quads += uu; ordered += rr;
            hu[uu]++; hr[rr]++;
            if (!fu[uu]) fu[uu] = N;      /* windows and keys are in increasing n */
            if (!fr[rr]) fr[rr] = N;
            if (dump) fprintf(dump, "%llu %u %u\n", (unsigned long long)N, uu, rr);
            if (uu >= big) printf("BIG %llu %u %u\n", (unsigned long long)N, uu, rr);
        }
        W0 = W1;
        if (W0 == pow10 + 1 || W0 == X + 1) {
            unsigned mu = 0, mr = 0;
            for (unsigned v = 1; v < VMAX; v++) { if (fu[v]) mu = v; if (fr[v]) mr = v; }
            printf("B-DECADE X=%llu quads=%llu ordered=%llu distinct=%llu maxu=%u at %llu maxr=%u at %llu time=%.1f\n",
                   (unsigned long long)(W0 - 1), (unsigned long long)quads, (unsigned long long)ordered,
                   (unsigned long long)distinct, mu, (unsigned long long)fu[mu], mr, (unsigned long long)fr[mr],
                   (double)(clock() - t0) / CLOCKS_PER_SEC);
            printf("B-HISTU X=%llu", (unsigned long long)(W0 - 1));
            for (unsigned v = 0; v < VMAX; v++) if (hu[v]) printf(" %u:%llu", v, (unsigned long long)hu[v]);
            printf("\n"); fflush(stdout);
            if (W0 == pow10 + 1) pow10 *= 10;
        }
    }
    printf("B-FIRSTU");
    for (unsigned v = 0; v < VMAX; v++) if (fu[v]) printf(" %u:%llu", v, (unsigned long long)fu[v]);
    printf("\nB-FIRSTR");
    for (unsigned v = 0; v < VMAX; v++) if (fr[v]) printf(" %u:%llu", v, (unsigned long long)fr[v]);
    printf("\nB-HISTR");
    for (unsigned v = 0; v < VMAX; v++) if (hr[v]) printf(" %u:%llu", v, (unsigned long long)hr[v]);
    printf("\n");
    if (allhits) printf("B-ALLHITS %llu\n", (unsigned long long)allsum);
    if (dump) fclose(dump);
    return 0;
}
