// brute.c -- literal brute force, no pruning: for N = 0..NMAX (N <= 63) compute q(N) by testing
// every j-subset of {0..N} for j = 1, 2, ... until one covers {0..N}.
// (Testing size exactly j suffices: if a smaller cover existed, adding elements keeps it a cover.)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static uint64_t S[64], FULL;
static int N;
static long long tested;

// enumerate j-subsets of {start..N}; acc = union of chosen translates
static int rec(int start, int j, uint64_t acc) {
    if (j == 0) { tested++; return acc == FULL; }
    for (int d = start; d <= N - j + 1; d++)
        if (rec(d + 1, j - 1, acc | S[d])) return 1;
    return 0;
}

int main(int argc, char **argv) {
    int NMAX = argc > 1 ? atoi(argv[1]) : 40;
    int prevq = 1;
    for (N = 0; N <= NMAX; N++) {
        FULL = (N == 63) ? ~0ULL : ((1ULL << (N + 1)) - 1);
        for (int d = 0; d <= N; d++) { S[d] = 0; for (int m = 0; d + m * m <= N; m++) S[d] |= 1ULL << (d + m * m); }
        // start at j = prevq - 1 >= 1 to also re-test the size below the previous value
        int j = prevq > 1 ? prevq - 1 : 1;
        long long tot = 0;
        for (;; j++) { tested = 0; int ok = rec(0, j, 0); tot += tested; if (ok) break; }
        printf("N=%d q=%d subsets_tested=%lld\n", N, j, tot);
        fflush(stdout);
        if (j < prevq) { printf("NONMONOTONE?\n"); }
        prevq = j;
    }
    return 0;
}
