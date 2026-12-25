/* masksC.c -- Program C: literal enumeration of all 2^(2(d+1)) index subsets of the
   prefix {a_0..a_d, b_0..b_d} of each cell at fixed depth d (Gray-code order).
   Usage: masksC d K0 K1 M0 M1
   Prints per cell: K M S g W cert lb
     g   = largest m in [1, S/2] that is no subset sum (0 if none)
     W   = S-2g-2,  cert = 1 if the propagation criterion holds at this depth
     lb  = largest m in [1, 2K-1] that is no subset sum: a true exception for every
           pair of the cell (all unused terms are >= 2K), hence G >= lb on the cell. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char **argv) {
    int d = atoi(argv[1]); long K0 = atol(argv[2]), K1 = atol(argv[3]), M0 = atol(argv[4]), M1 = atol(argv[5]);
    int nt = 2 * (d + 1);
    for (long K = K0; K < K1; K++) for (long M = M0; M < M1; M++) {
        long t[64], S = 0;
        for (int n = 0; n <= d; n++) { t[2*n] = K >> (d - n); t[2*n+1] = M >> (d - n); S += t[2*n] + t[2*n+1]; }
        unsigned char *in = calloc(S + 1, 1);
        long sum = 0; unsigned long code = 0;
        in[0] = 1;
        for (unsigned long i = 1; i < (1UL << nt); i++) {
            int bit = __builtin_ctzl(i);             /* Gray code: flip one index */
            code ^= 1UL << bit;
            if (code >> bit & 1) sum += t[bit]; else sum -= t[bit];
            in[sum] = 1;
        }
        long g = 0; for (long m = S / 2; m >= 1; m--) if (!in[m]) { g = m; break; }
        long W = S - 2 * g - 2;
        int cert = (K + 1 <= M) && (M + 1 <= 2 * K) && (2 * K <= W) && (2 * M - 2 * K <= W) && (g < 2 * K);
        long lb = 0; for (long m = (2*K-1 < S ? 2*K-1 : S); m >= 1; m--) if (!in[m]) { lb = m; break; }
        printf("%ld %ld %ld %ld %ld %d %ld\n", K, M, S, g, W, cert, lb);
        free(in);
    }
    return 0;
}
