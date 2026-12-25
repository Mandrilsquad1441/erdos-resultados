// Control for the two generators: for every n <= M, counts the k in [2, n/2] with at most one
// carry in base 2 (resp. base 3) by a direct loop over all k, using carry counting by explicit
// digit-by-digit addition (not digit sums), and prints the totals.  The scan programs must
// report the same candidate totals for X = M.
#include <stdio.h>
#include <stdlib.h>
static int carries(int a, int b, int base) {
    int c = 0, cnt = 0;
    while (a || b || c) { int s = a % base + b % base + c; c = s >= base; cnt += c; a /= base; b /= base; }
    return cnt;
}
int main(int argc, char **argv) {
    int M = atoi(argv[1]);
    long long t2 = 0, t3 = 0;
    for (int n = 4; n <= M; n++)
        for (int k = 2; 2 * k <= n; k++) {
            if (carries(k, n - k, 2) <= 1) t2++;
            if (carries(k, n - k, 3) <= 1) t3++;
        }
    printf("M=%d base2_le1=%lld base3_le1=%lld\n", M, t2, t3);
    return 0;
}
