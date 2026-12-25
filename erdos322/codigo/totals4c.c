/* totals4c.c -- Program C (checksums), independent of the pair-sum method.
 * For X = 10^1 .. 10^J computes
 *   Ucount(X) = #{1<=a<=b<=c<=d : a^4+b^4+c^4+d^4 <= X}
 *   Rcount(X) = #{(x1,x2,x3,x4) in Z_{>0}^4 : sum x_i^4 <= X}
 * by direct loops over the first three variables and a monotone pointer for
 * the largest admissible last variable.  These must equal sum_{n<=X} u(n)
 * and sum_{n<=X} r(n) from programs A and B.
 * usage: totals4c J
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long U;
int main(int argc, char **argv) {
    int J = atoi(argv[1]);
    static U f[5000];
    U X = 1;
    for (int j = 1; j <= J; j++) {
        X *= 10;
        unsigned m = 0;
        while (1) { U t = m + 1; t = t * t * t * t; if (t > X) break; m++; f[m] = t; }
        U uc = 0, rc = 0;
        /* unordered: a<=b<=c, d from c to dmax */
        for (unsigned a = 1; a <= m && 4 * f[a] <= X; a++)
            for (unsigned b = a; b <= m && f[a] + 3 * f[b] <= X; b++) {
                unsigned d = m;   /* pointer: largest d with f[a]+f[b]+f[c]+f[d] <= X */
                for (unsigned c = b; c <= m && f[a] + f[b] + 2 * f[c] <= X; c++) {
                    U t = f[a] + f[b] + f[c];
                    while (t + f[d] > X) d--;
                    uc += d - c + 1;
                }
            }
        /* ordered: all x1,x2,x3 >= 1, count x4 */
        for (unsigned a = 1; a <= m && f[a] + 3 <= X; a++)
            for (unsigned b = 1; b <= m && f[a] + f[b] + 2 <= X; b++) {
                unsigned d = m;
                for (unsigned c = 1; c <= m && f[a] + f[b] + f[c] + 1 <= X; c++) {
                    U t = f[a] + f[b] + f[c];
                    while (t + f[d] > X) d--;
                    rc += d;
                }
            }
        printf("C-TOTALS X=%llu quads=%llu ordered=%llu\n", X, uc, rc);
        fflush(stdout);
    }
    return 0;
}
