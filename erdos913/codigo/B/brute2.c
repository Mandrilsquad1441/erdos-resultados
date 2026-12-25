/* brute2.c -- segmented brute force from the definition for all n <= X (X <= ~4e9).
 * Every v in [1, X+1] is factored completely by a segmented sieve: for each prime
 * p <= sqrt(X+1) and every multiple v of p in the segment, p is divided out of rem[v]
 * fully and its exponent e recorded; at the end rem[v] > 1 is a prime with exponent 1.
 * For each v we keep the bitmask of exponents and a flag "some exponent repeats".
 * n is a solution iff neither n nor n+1 has a repeated exponent and their masks are
 * disjoint (n and n+1 are coprime, so this is exactly the definition).
 * usage: brute2 X > list */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

int main(int argc, char **argv) {
    uint64_t X = strtoull(argv[1], NULL, 10), L = X + 1;
    uint64_t sq = (uint64_t)sqrt((double)L) + 2;
    char *c = calloc(sq + 1, 1); uint32_t *P = malloc(sizeof(uint32_t) * (sq + 1)); int np = 0;
    for (uint64_t i = 2; i <= sq; i++) if (!c[i]) { P[np++] = (uint32_t)i; for (uint64_t j = i * i; j <= sq; j += i) c[j] = 1; }
    const uint64_t SEG = 1 << 20;
    uint64_t *rem = malloc(SEG * sizeof(uint64_t));
    uint64_t *msk = malloc(SEG * sizeof(uint64_t));
    unsigned char *bad = malloc(SEG);
    uint64_t prevmask = 0; int prevbad = 1;   /* state of v = lo-1 ; v=0 -> treat as bad */
    uint64_t cnt = 0;
    for (uint64_t lo = 1; lo <= L; lo += SEG) {
        uint64_t hi = lo + SEG; if (hi > L + 1) hi = L + 1;
        uint64_t len = hi - lo;
        for (uint64_t i = 0; i < len; i++) { rem[i] = lo + i; msk[i] = 0; bad[i] = 0; }
        for (int t = 0; t < np; t++) {
            uint64_t p = P[t];
            if (p * p > hi - 1) break;
            uint64_t st = (lo + p - 1) / p * p;
            for (uint64_t v = st; v < hi; v += p) {
                uint64_t i = v - lo, r = rem[i]; int e = 0;
                while (r % p == 0) { r /= p; e++; }
                rem[i] = r;
                uint64_t b = 1ULL << e;
                if (msk[i] & b) bad[i] = 1;
                msk[i] |= b;
            }
        }
        for (uint64_t i = 0; i < len; i++) {
            if (rem[i] > 1) { if (msk[i] & 2) bad[i] = 1; msk[i] |= 2; }
            uint64_t v = lo + i;          /* test n = v-1 */
            if (v >= 2 && !prevbad && !bad[i] && !(prevmask & msk[i])) { cnt++; printf("%llu\n", (unsigned long long)(v - 1)); }
            prevmask = msk[i]; prevbad = bad[i];
        }
    }
    fprintf(stderr, "brute2: C(%llu) = %llu\n", (unsigned long long)X, (unsigned long long)cnt);
    return 0;
}
