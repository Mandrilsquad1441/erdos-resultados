/* Program A for Erdos #475 (Graham rearrangement), written for lane W6-03.
 * For prime p (<= 127) and k omissions, enumerates one representative of every
 * orbit of k-subsets C of F_p^* under multiplication by units, as necklaces of
 * gap words (FKM algorithm with a sum constraint) in exponent space w.r.t. a
 * primitive root g. For each representative it finds an ordering of
 * A = F_p^* \ C whose nonempty partial sums are pairwise distinct mod p, and
 * re-checks the ordering with a separate checker. Prints counts:
 * orbits found, sum of orbit sizes (must equal C(p-1,k)), failures.
 * Usage: gen_a p k [witness_every]   (witness_every>0: print every Nth witness)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128;
static int P, K, N;           /* N = P-1 */
static int g;                 /* primitive root */
static int gp[130];           /* g^e mod P */
static int a[140];            /* gap word, a[1..K] */
static u128 FULL;
static uint64_t orbits = 0, fails = 0, total_nodes = 0, restarts_used = 0, maxrestart = 0;
static u128 orbsum = 0;
static long witness_every = 0; static uint64_t max_orbits = 0;
static uint64_t rng = 88172645463325252ULL;
static inline uint64_t xr(void){ rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }

static inline u128 rotl(u128 m, int r){ /* rotate a P-bit mask left by r (0<=r<P): bit i -> bit (i+r)%P */
  if (r == 0) return m;
  return ((m << r) | (m >> (P - r))) & FULL;
}
static int popc(u128 m){ return __builtin_popcountll((uint64_t)m) + __builtin_popcountll((uint64_t)(m >> 64)); }
static int ctz128(u128 m){ uint64_t lo = (uint64_t)m; if (lo) return __builtin_ctzll(lo); return 64 + __builtin_ctzll((uint64_t)(m >> 64)); }
static int nth_bit(u128 m, int idx){ /* index of idx-th set bit (0-based) */
  for (int i = 0; i < idx; i++) m &= m - 1;
  return ctz128(m);
}

/* ---- search ---- */
static int t;                 /* |A| */
static int ord[140];
static long node_limit;
static long nodes;
/* DFS: depth d elements placed, current sum s, usedA mask of elements used,
   usedS mask of partial sums used (reserved total sum S included at start). */
static int dfs(int d, int s, u128 availA, u128 usedS, int S, int randomize){
  if (d == t) return 1;
  if (++nodes > node_limit) return 0;
  if (d == t - 1) {               /* last element is forced; its sum is S, reserved */
    int x = ctz128(availA);
    ord[d] = x; return 1;
  }
  /* allowed elements x with (s+x)%P not in usedS:  x in availA and bit x of rotl(usedS, P-s) clear */
  u128 forb = rotl(usedS, (P - s) % P);
  u128 cand = availA & ~forb;
  int c = popc(cand);
  if (c == 0) return 0;
  int start = randomize ? (int)(xr() % (uint64_t)c) : 0;
  for (int j = 0; j < c; j++) {
    int x = nth_bit(cand, (start + j) % c);
    int ns = (s + x) % P;
    ord[d] = x;
    if (dfs(d + 1, ns, availA & ~(((u128)1) << x), usedS | (((u128)1) << ns), S, randomize)) return 1;
    if (nodes > node_limit) return 0;
  }
  return 0;
}

static int check_ordering(const int *o, int tt, const unsigned char *inA){
  /* independent check: o is a permutation of A, nonempty partial sums distinct */
  unsigned char seen[130], sums[130];
  memset(seen, 0, sizeof seen); memset(sums, 0, sizeof sums);
  int cnt = 0; for (int x = 1; x < P; x++) cnt += inA[x];
  if (cnt != tt) return 0;
  int s = 0;
  for (int i = 0; i < tt; i++) {
    int x = o[i];
    if (x < 1 || x >= P || !inA[x] || seen[x]) return 0;
    seen[x] = 1;
    s = (s + x) % P;
    if (sums[s]) return 0;
    sums[s] = 1;
  }
  return 1;
}

static void process(int per){
  /* exponent set E from gap word: 0, a1, a1+a2, ... */
  unsigned char inA[130];
  for (int x = 0; x < P; x++) inA[x] = (x != 0);
  int e = 0;
  for (int i = 1; i <= K; i++) { inA[gp[e]] = 0; e += a[i]; }
  if (e != N) { fprintf(stderr, "sum error\n"); exit(2); }
  u128 availA = 0; int S = 0; t = 0;
  for (int x = 1; x < P; x++) if (inA[x]) { availA |= ((u128)1) << x; S = (S + x) % P; t++; }
  orbits++;
  if (max_orbits && orbits > max_orbits) { printf("RESULT-PARTIAL orbits=%llu nodes=%llu\n",(unsigned long long)max_orbits,(unsigned long long)total_nodes); exit(0);} 
  orbsum += (u128)((N * per) / K); /* orbit size N*per/K */
  if ((N * per) % K != 0) { fprintf(stderr, "orbit size not integral\n"); exit(2); }
  int ok = 0, r;
  for (r = 0; r < 2000 && !ok; r++) {
    nodes = 0; node_limit = (r < 1000) ? 1000 : 100000;
    ok = dfs(0, 0, availA, ((u128)1) << S, S, 1);
    total_nodes += nodes;
  }
  if (!ok) { nodes = 0; node_limit = (long)4e18; ok = dfs(0, 0, availA, ((u128)1) << S, S, 0); }
  if (r - 1 > (int)maxrestart) maxrestart = r - 1;
  restarts_used += (r - 1);
  if (!ok || !check_ordering(ord, t, inA)) {
    fails++;
    printf("FAIL p=%d k=%d E=", P, K);
    int ee = 0; for (int i = 1; i <= K; i++) { printf("%d ", ee); ee += a[i]; }
    printf("\n"); fflush(stdout);
    return;
  }
  if (witness_every > 0 && orbits % witness_every == 1) {
    printf("W C=");
    int ee = 0; for (int i = 1; i <= K; i++) { printf("%d%s", gp[ee], i < K ? "," : ""); ee += a[i]; }
    printf(" ord=");
    for (int i = 0; i < t; i++) printf("%d%s", ord[i], i < t - 1 ? "," : "");
    printf("\n");
  }
}

/* FKM with fixed sum N over alphabet {1..N}; a[0] is a sentinel = 1 */
static void gen(int tt, int per, int sum){
  if (tt == K) {
    int v = N - sum;
    int ref = a[tt - per];
    if (v < ref) return;
    a[tt] = v;
    int np = (v == ref) ? per : tt;
    if (K % np == 0) process(np);
    return;
  }
  int lo = a[tt - per];
  int hi = N - sum - (K - tt) * a[1 > tt - 1 ? 1 : 1]; /* placeholder, refined below */
  (void)hi;
  for (int v = lo; ; v++) {
    int amin = (tt == 1) ? v : a[1];
    if (sum + v + (K - tt) * amin > N) break;
    a[tt] = v;
    gen(tt + 1, (v == lo) ? per : tt, sum + v);
  }
}

static int is_prime(int n){ if (n < 2) return 0; for (int d = 2; d * d <= n; d++) if (n % d == 0) return 0; return 1; }

int main(int argc, char **argv){
  if (argc < 3) { fprintf(stderr, "usage: gen_a p k [witness_every]\n"); return 1; }
  P = atoi(argv[1]); K = atoi(argv[2]); if (argc > 3) witness_every = atol(argv[3]); if (argc > 4) max_orbits = strtoull(argv[4],0,10);
  if (!is_prime(P) || P > 127 || P < 5 || K < 1 || K > P - 2) { fprintf(stderr, "bad args\n"); return 1; }
  N = P - 1;
  FULL = (P == 128) ? ~(u128)0 : ((((u128)1) << P) - 1);
  for (g = 2; g < P; g++) {
    int x = 1, ok = 1;
    for (int e = 1; e < N; e++) { x = x * g % P; if (x == 1) { ok = 0; break; } }
    if (ok) break;
  }
  gp[0] = 1; for (int e = 1; e < N; e++) gp[e] = gp[e - 1] * g % P;
  a[0] = 1;
  if (K == 1) { a[1] = N; process(1); }
  else gen(1, 1, 0);
  unsigned long long os_lo = (unsigned long long)orbsum;
  printf("RESULT p=%d k=%d |A|=%d g=%d orbits=%llu orbit_size_sum=%llu fails=%llu nodes=%llu restarts=%llu maxrestart=%llu\n",
         P, K, N - K, g, (unsigned long long)orbits, os_lo, (unsigned long long)fails,
         (unsigned long long)total_nodes, (unsigned long long)restarts_used, (unsigned long long)maxrestart);
  return 0;
}
