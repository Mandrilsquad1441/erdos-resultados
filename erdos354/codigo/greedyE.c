/* greedyE.c -- Program E: direct test on the FULL sequence for a pair (sqrt(A), sqrt(B)):
   for every m in [1, X], search a representation by backtracking from the largest term
   down (take a term if it fits, prune when the remaining terms cannot reach the target).
   Terms: floor(2^n sqrt(A)) = isqrt(4^n A), computed in exact integer arithmetic.
   Prints the number of non-representable m <= X, the largest one, and a checksum. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned long long u64;
static u64 isqrt_exact(u64 x) {
    u64 r = (u64)sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}
static long t[128], suf[129]; static int k;
static long calls;
static int rep(int i, long rem) {
    calls++;
    if (rem == 0) return 1;
    if (i == k || suf[i] < rem) return 0;
    if (t[i] <= rem && rep(i + 1, rem - t[i])) return 1;
    return rep(i + 1, rem);
}
int main(int argc, char **argv) {
    u64 A = atoll(argv[1]), B = atoll(argv[2]); long X = atol(argv[3]);
    long all[128]; int na = 0;
    for (int n = 0; n < 40; n++) {
        u64 a = isqrt_exact(A << (2 * n)), b = isqrt_exact(B << (2 * n));
        if ((long)a <= X) all[na++] = a;
        if ((long)b <= X) all[na++] = b;
        if ((long)a > X) break;
    }
    /* sort descending */
    for (int i = 0; i < na; i++) for (int j = i + 1; j < na; j++) if (all[j] > all[i]) { long z = all[i]; all[i] = all[j]; all[j] = z; }
    k = na; for (int i = 0; i < k; i++) t[i] = all[i];
    suf[k] = 0; for (int i = k - 1; i >= 0; i--) suf[i] = suf[i + 1] + t[i];
    long nmiss = 0, last = 0, chk = 0;
    for (long m = 1; m <= X; m++) {
        if (!rep(0, m)) { nmiss++; last = m; chk = (chk * 1000003 + m) % 1000000007; }
    }
    printf("pair sqrt(%llu),sqrt(%llu): terms<=X: %d; non-representable m<=%ld: %ld; largest %ld; checksum %ld; calls %ld\n",
           A, B, k, X, nmiss, last, chk, calls);
    return 0;
}
