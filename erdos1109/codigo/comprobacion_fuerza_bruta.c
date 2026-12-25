/* literal f(N): largest A ⊆ {1..N} with all a+b (a=b allowed) squarefree; plain backtracking, no reductions */
#include <stdio.h>
#include <stdlib.h>
static int N, best, cur[64], n;
static int sqf(long s) { for (long p = 2; p * p <= s; p++) if (s % (p * p) == 0) return 0; return 1; }
static void bt(int from) {
    if (n > best) best = n;
    for (int a = from; a <= N; a++) {
        if (n + 1 + (N - a) / 1 <= best) return;          /* cannot beat best even taking every later number */
        if (!sqf(2L * a)) continue;
        int ok = 1; for (int i = 0; i < n; i++) if (!sqf((long)cur[i] + a)) { ok = 0; break; }
        if (!ok) continue;
        cur[n++] = a; bt(a + 1); n--;
    }
}
int main(int c, char **v) { int M = atoi(v[1]); for (N = 1; N <= M; N++) { best = 0; n = 0; bt(1); printf("%d %d\n", N, best); } return 0; }
