/* brute1.c -- literal brute force from the definition, n <= X (X <= ~5e7):
 * smallest-prime-factor sieve up to X+1, full factorization of n and n+1,
 * collect ALL exponents of n(n+1), test pairwise distinctness directly
 * (O(k^2) comparison of the exponent list; no bitmask tricks).
 * usage: brute1 X > list */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static uint32_t *spf;
static int factor_exps(uint64_t v, int *ex, int k) {   /* append exponents of v to ex[k..] */
    while (v > 1) {
        uint32_t p = spf[v]; int e = 0;
        while (v % p == 0) { v /= p; e++; }
        ex[k++] = e;
    }
    return k;
}
int main(int argc, char **argv) {
    uint64_t X = strtoull(argv[1], NULL, 10), L = X + 1;
    spf = calloc(L + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= L; i++) if (!spf[i]) for (uint64_t j = i; j <= L; j += i) if (!spf[j]) spf[j] = (uint32_t)i;
    uint64_t cnt = 0;
    for (uint64_t n = 1; n <= X; n++) {
        int ex[64], k = 0;
        k = factor_exps(n, ex, k);
        k = factor_exps(n + 1, ex, k);
        int ok = 1;
        for (int i = 0; i < k && ok; i++) for (int j = i + 1; j < k; j++) if (ex[i] == ex[j]) { ok = 0; break; }
        if (ok) { cnt++; printf("%llu\n", (unsigned long long)n); }
    }
    fprintf(stderr, "brute1: C(%llu) = %llu\n", (unsigned long long)X, (unsigned long long)cnt);
    return 0;
}
