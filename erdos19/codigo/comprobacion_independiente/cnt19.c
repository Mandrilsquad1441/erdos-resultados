// Independent count of cyclic linear spaces on Z_n (coordinator's check for Erdos #19).
// A cyclic linear space = partition of Z_n\{0} into difference sets of line orbits:
//  - short orbit: the cosets of a subgroup H (|H|>=2), covering H\{0};
//  - full orbit: translates of a block B whose ordered differences are pairwise distinct, covering B-B\{0}.
// Recursion on the smallest uncovered difference d: the orbit covering d is either a subgroup H with d in H,
// or the full orbit of the unique block containing 0 and d. Counts are memoised on the covered set.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n; static u64 ALL;
static u64 rot(u64 m, int s) { s %= n; if (!s) return m; return ((m << s) | (m >> (n - s))) & ALL; } // m+s
static u64 neg(u64 m) { u64 r = 0; for (int x = 0; x < n; x++) if (m >> x & 1) r |= 1ULL << ((n - x) % n); return r; }
#define HB 25
static u64 *hk, *hv; static long hn;
static int get(u64 k, u64 *v) { u64 i = (k * 0x9E3779B97F4A7C15ULL) >> (64 - HB);
  while (hk[i]) { if (hk[i] == k) { *v = hv[i]; return 1; } i = (i + 1) & ((1ULL << HB) - 1); } return 0; }
static void put(u64 k, u64 v) { if (hn > (1L << HB) * 3 / 4) return; u64 i = (k * 0x9E3779B97F4A7C15ULL) >> (64 - HB);
  while (hk[i]) i = (i + 1) & ((1ULL << HB) - 1); hk[i] = k; hv[i] = v; hn++; }
static u64 count(u64 cov);
// extend block B (elements as mask, list in el[]) whose difference set is D; candidates e > last added (in order of value)
static u64 ext(u64 cov, u64 D, int *el, int m, int from) {
  u64 tot = count(cov | D);
  for (int e = from; e < n; e++) {
    if (el[0] == e || el[1] == e) continue;
    u64 N = 0; int ok = 1;
    for (int i = 0; i < m && ok; i++) { int a = (e - el[i] + n) % n, b = (el[i] - e + n) % n;
      u64 ba = 1ULL << a, bb = 1ULL << b;
      if ((N & ba) || a == b) { ok = 0; break; } N |= ba;
      if (N & bb) { ok = 0; break; } N |= bb; }
    if (!ok || (N & (cov | D))) continue;
    el[m] = e; tot += ext(cov, D | N, el, m + 1, e + 1);
  }
  return tot;
}
static u64 count(u64 cov) {
  if (cov == (ALL & ~1ULL)) return 1;
  u64 v; if (get(cov, &v)) return v;
  int d = 1; while (cov >> d & 1) d++;
  u64 tot = 0;
  // subgroups containing d: H = <g> with g | n, g | d, g < n
  for (int g = 1; g < n; g++) if (n % g == 0 && d % g == 0) {
    u64 H = 0; for (int x = g; x < n; x += g) H |= 1ULL << x;
    if (!(H & cov)) tot += count(cov | H); }
  // full orbits: block containing 0 and d with distinct ordered differences
  if (2 * d != n) {
    u64 D = (1ULL << d) | (1ULL << (n - d));
    if (!(D & cov)) { int el[64]; el[0] = 0; el[1] = d;
      // elements added in increasing value order, skipping 0 and d
      tot += ext(cov, D, el, 2, 1); }
  }
  put(cov, tot);
  return tot;
}
int main(int argc, char **argv) {
  int a = atoi(argv[1]), b = atoi(argv[2]);
  hk = calloc(1ULL << HB, 8); hv = malloc(8ULL << HB);
  for (n = a; n <= b; n++) { ALL = (1ULL << n) - 1; memset(hk, 0, 8ULL << HB); hn = 0;
    printf("n=%d spaces=%llu memo=%ld\n", n, count(0), hn); fflush(stdout); }
}
