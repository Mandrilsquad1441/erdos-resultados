// Erdos #1143, method A: complete cyclic scan.
// For the first u primes (product M), and window lengths L in
// {2P+1, floor(5P/2), 3P, 4P, 5P, 6P, 8P, 10P} (P = p_u), compute
//   F_L = min over s in [s0, s1) of #{ n in [s, s+L) : gcd(n, M) > 1 }.
// Full scan: s0 = 0, s1 = M.  usage: scanA u [s0 s1]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static const int PR[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
#define B 60000
#define NL 8
int main(int argc, char **argv) {
    int u = atoi(argv[1]);
    uint64_t M = 1; for (int i = 0; i < u; i++) M *= PR[i];
    int P = PR[u-1];
    int L[NL] = {2*P+1, (5*P)/2, 3*P, 4*P, 5*P, 6*P, 8*P, 10*P};
    int Lmax = 10*P;
    uint64_t s0 = 0, s1 = M;
    if (argc >= 4) { s0 = strtoull(argv[2],0,10); s1 = strtoull(argv[3],0,10); }
    static uint8_t c[B + 512];
    static uint16_t S[B + 512];
    uint32_t best[NL]; uint64_t arg[NL];
    for (int j = 0; j < NL; j++) { best[j] = 1u<<30; arg[j] = 0; }
    for (uint64_t n0 = s0; n0 < s1; n0 += B) {
        uint64_t nb = (s1 - n0 < B) ? (s1 - n0) : B;   // number of starts in this block
        int len = (int)nb + Lmax;                       // positions n0 .. n0+len-1
        memset(c, 0, len);
        for (int i = 0; i < u; i++) {
            int p = PR[i];
            int r = (int)(n0 % p);
            for (int k = r ? p - r : 0; k < len; k += p) c[k] = 1;
        }
        uint16_t acc = 0; S[0] = 0;
        for (int k = 0; k < len; k++) { acc += c[k]; S[k+1] = acc; }
        for (int j = 0; j < NL; j++) {
            int l = L[j]; uint16_t m = 65535;
            for (int k = 0; k < (int)nb; k++) { uint16_t d = S[k+l] - S[k]; if (d < m) m = d; }
            if (m < best[j]) {
                best[j] = m;
                for (int k = 0; k < (int)nb; k++) if ((uint16_t)(S[k+l]-S[k]) == m) { arg[j] = n0 + k; break; }
            }
        }
    }
    printf("u=%d P=%d M=%llu range=[%llu,%llu)\n", u, P, (unsigned long long)M, (unsigned long long)s0, (unsigned long long)s1);
    for (int j = 0; j < NL; j++) printf("L=%d F=%u first_s=%llu\n", L[j], best[j], (unsigned long long)arg[j]);
    return 0;
}
