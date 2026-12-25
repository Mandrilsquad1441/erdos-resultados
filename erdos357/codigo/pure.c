/* Third program: plain backtracking with NO pruning rule (only validity of the prefix).
   Prints, for given n and Nmax, the number of valid n-term sequences with last term exactly N, N=n..Nmax. */
#include <stdio.h>
#include <stdlib.h>
static int n, Nmax; static unsigned char used[4096]; static int a[64]; static unsigned long long cnt[200];
static void go(int j, int last) {
    if (j == n) { cnt[last]++; return; }
    for (int x = last + 1; x <= Nmax - (n - j - 1); x++) {
        int t = 0, ok = 1, k;
        for (k = j - 1; k >= -1; k--) { t += (k == j - 1) ? x : a[k + 1]; if (used[t]) { ok = 0; break; } }
        if (!ok) continue;
        a[j] = x; t = 0;
        for (k = j; k >= 0; k--) { t += a[k]; used[t] = 1; }
        go(j + 1, x);
        t = 0; for (k = j; k >= 0; k--) { t += a[k]; used[t] = 0; }
    }
}
int main(int c, char **v) { n = atoi(v[1]); Nmax = atoi(v[2]); go(0, 0);
    for (int N = n; N <= Nmax; N++) printf("%d %d %llu\n", n, N, cnt[N]); return 0; }
