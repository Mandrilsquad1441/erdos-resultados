/* Coordinator's independent check for Erdos #41 thresholds Y*(c,X), c=p/q.
   Enumerates every chain 1=a_1<a_2<... that is B_3 (all a+b+c, a<=b<=c, distinct)
   with a_m <= t_m, t_m = max(X, floor((m-1)^3 q^3 / p^3) + 1). Counts chains per length.
   Written from the definition; does not share code with the lane's programs. */
#include <stdio.h>
#include <stdlib.h>
#define SMAX (1<<17)
static unsigned char used[SMAX];
static long long t[80], cnt[80];
static int A[80], kstar = 0, maxlen;
static void dfs(int m) {               /* m elements chosen: A[0..m-1] */
    cnt[m]++; if (m > kstar) kstar = m;
    if (m >= maxlen) return;
    long long dl = t[m + 1];
    int tmp[4000];
    for (long long x = A[m - 1] + 1; x <= dl; x++) {
        int ns = 0, ok = 1, s;
        s = 3 * x; if (used[s]) ok = 0; else { used[s] = 1; tmp[ns++] = s; }
        for (int i = 0; ok && i < m; i++) { s = 2 * x + A[i]; if (used[s]) ok = 0; else { used[s] = 1; tmp[ns++] = s; } }
        for (int i = 0; ok && i < m; i++)
            for (int j = i; ok && j < m; j++) { s = x + A[i] + A[j]; if (used[s]) ok = 0; else { used[s] = 1; tmp[ns++] = s; } }
        if (ok) { A[m] = (int)x; dfs(m + 1); }
        for (int k = 0; k < ns; k++) used[tmp[k]] = 0;
    }
}
int main(int argc, char **argv) {
    long long p = atoll(argv[1]), q = atoll(argv[2]), X = atoll(argv[3]); maxlen = argc > 4 ? atoi(argv[4]) : 40;
    for (int m = 1; m < 80; m++) { long long a = (long long)(m - 1) * (m - 1) * (m - 1) * q * q * q / (p * p * p) + 1; t[m] = a > X ? a : X; }
    if (3 * t[maxlen + 1] >= SMAX) { fprintf(stderr, "SMAX too small\n"); return 1; }
    A[0] = 1; used[3] = 1; dfs(1);
    printf("c=%lld/%lld X=%lld", p, q, X);
    for (int m = 1; m <= kstar; m++) printf(" %lld", cnt[m]);
    printf(" | Kstar=%d Ystar=%lld\n", kstar, t[kstar + 1] - 1);
    return 0;
}
