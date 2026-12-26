/* Programa B (C, solo enteros). Escrito aparte del programa A.
 * Para cada d calcula la menor N tal que la combinacion de
 *   LRS (k <= (1+sqrt(2d))/2), cota relativa gamma^2 (N-1-d) <= (d+1)(N-1),
 *   Bu et al. (k = 2, d >= 9: a lo sumo B_d),
 *   Lee-Yu (d impar, (a,b) con ab = 2 mod 4): la cadena n - 2(d+1) <= 2*floor(C(d-1,2)/2)
 *        y, en la igualdad, 4 | n  (la cota se recalcula aqui, sin la tabla c_d),
 *   Lopez (d = 1 mod 4, d >= 5: a lo sumo B_d + 1)
 * excluye todo conjunto de dos distancias con N puntos. Entonces g(d) <= N-1 y
 * iso(d) <= max(N-1, M(d)+1, M(d-1)+3) con M(n) = n(n+1)/2 si n no es (2j+1)^2-3. */
#include <stdio.h>
#include <stdlib.h>

static long Bf(long d) { return d * (d + 1) / 2; }
static int excep(long n) { for (long j = 1; (2*j+1)*(2*j+1) - 3 <= n; j++) if ((2*j+1)*(2*j+1) - 3 == n) return 1; return 0; }

/* cota de Lee-Yu recalculada desde la cadena de rangos */
static long leeyu(long d) {
    long q = (d - 1) * (d - 2) / 2;          /* C(d-1,2): t <= d-1 par, R <= 2 floor(C(t,2)/2) */
    long A = 2 * (d + 1) + 2 * (q / 2);
    return (A % 4 == 0) ? A : A - 1;          /* n = A fuerza 4 | n */
}

/* 1 si ningun conjunto con razon (k-1):k y N puntos existe en R^d segun los teoremas citados */
static int excluded_k(long d, long k, long N) {
    if (k == 2 && d >= 9 && N > Bf(d)) return 1;                     /* Bu et al. */
    if ((k == 2 || k == 3) && (d % 2 == 1) && d >= 3) {              /* ab = 2 o 6 */
        if (d % 4 == 1 && d >= 5 && N > Bf(d) + 1) return 1;         /* Lopez */
        if (N > leeyu(d)) return 1;                                  /* Lee-Yu */
    }
    return 0;
}

int main(int argc, char **argv) {
    long lo = argc > 1 ? atol(argv[1]) : 24, hi = argc > 2 ? atol(argv[2]) : 45;
    for (long d = lo; d <= hi; d++) {
        if (excep(d) || excep(d - 1)) { printf("%ld EXCLUIDA\n", d); continue; }
        long low = Bf(d) + 1; if (Bf(d - 1) + 3 > low) low = Bf(d - 1) + 3;
        long Nfail = -1;
        for (long N = 2 * d + 4; N <= Bf(d + 1) + 1; N++) {
            int all = 1;
            for (long k = 2; (2*k-1)*(2*k-1) <= 2*d; k++) {               /* LRS */
                long g2 = (2*k-1)*(2*k-1);
                if (g2 * (N - 1 - d) > (d + 1) * (N - 1)) continue;     /* cota relativa */
                if (!excluded_k(d, k, N)) { all = 0; break; }
            }
            if (all) { Nfail = N; break; }
        }
        long gup = (Nfail < 0) ? Bf(d + 1) : Nfail - 1;               /* Blokhuis si no hay nada mejor */
        long up = gup > low ? gup : low;
        if (up == low) printf("%ld iso = %ld\n", d, low);
        else printf("%ld %ld <= iso <= %ld\n", d, low, up);
    }
    return 0;
}
