/* p2.c (programa P2) -- independent second program for Erdos #153 (exact min of S(A)).
 * Written separately from p1.c, with a different design:
 *   - Sidon test through the set of positive differences (not sums);
 *   - fixed sums kept as a sorted array (insertion), costs recomputed from it;
 *   - next side chosen dynamically: low if l_a <= D - h_1, else high;
 *   - room test: k marks need length >= k(k-1)/2 (no Golomb-ruler table);
 *   - middle bound: the middle cost is at least the sum of the squared gaps of
 *     the fixed sums minus the Uc largest marginal gains L(i,len)-L(i+1,len)
 *     over all gaps (exact greedy with a heap; the gains of one gap decrease
 *     with i because L(m,s) = max_k [(2k+1)s - k(k+1)m] is convex in m).
 * Reflection symmetry: (second smallest mark) <= D - (second largest mark).
 * compile: cc -O3 -march=native -o p2 p2.c
 * usage: p2 n Dlo Dhi U   -- proves no Sidon n-set with diameter in [Dlo,Dhi]
 *                            has S < U (U lowered whenever a better set is found)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXN 20
#define MAXS 256   /* max number of sums */
#define MAXP 520

static int n, D, t, U;
static long long nodes;
static int low[MAXN], high[MAXN], nlow, nhigh;   /* low ascending; high ascending, high[nhigh-1]=D */
static unsigned char diffused[MAXP];             /* diffused[d]=1: difference d already used */
static int sums[MAXN + 2][MAXS], nsums[MAXN + 2];

/* least sum of squares of m positive integers adding to s (m <= s) */
static long long sqsplit(int m, int s) {
    long long q = s / m, r = s % m;
    return (m - r) * q * q + r * (q + 1) * (q + 1);
}

/* heap of (gain, interval) for the greedy */
typedef struct { long long g; int len, cnt, mult; } HE;
static HE heap[MAXS];
static int hn;
static void hpush(HE e) {
    int i = hn++;
    heap[i] = e;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p].g >= heap[i].g) break;
        HE tmp = heap[p]; heap[p] = heap[i]; heap[i] = tmp; i = p;
    }
}
static HE hpop(void) {
    HE top = heap[0];
    heap[0] = heap[--hn];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < hn && heap[l].g > heap[m].g) m = l;
        if (r < hn && heap[r].g > heap[m].g) m = r;
        if (m == i) break;
        HE tmp = heap[m]; heap[m] = heap[i]; heap[i] = tmp; i = m;
    }
    return top;
}

/* lower bound on S for the current partial set; sums[k] sorted, all fixed sums */
static long long bound(int k, int unknown, int lo_end, int hi_end) {
    int *s = sums[k], ns = nsums[k];
    long long locked = 0, mid = 0;
    int K = 0;
    for (int i = 0; i + 1 < ns; i++) {
        int g = s[i + 1] - s[i];
        if (s[i] >= lo_end && s[i + 1] <= hi_end) { mid += (long long)g * g; K++; }
        else locked += (long long)g * g;
    }
    int midlen = hi_end - lo_end;
    if (K + unknown > midlen) return 1LL << 40;   /* no room for the unknown sums */
    if (unknown == 0) return locked + mid;
    long long quick = locked + sqsplit(K + unknown, midlen);   /* all middle sums free */
    if (quick >= U) return quick;
    /* exact greedy: subtract the 'unknown' largest marginal gains.  The gains of
       one gap, d(i) = L(i,len) - L(i+1,len), do not increase with i because
       L(m,s) = max_k [(2k+1)s - k(k+1)m] is convex in m; so the largest gains are
       taken in order.  Gaps of equal length are handled together (one heap entry
       per distinct length, with its multiplicity). */
    static int mult[MAXP];
    int dl[MAXS], nd = 0;
    for (int i = 0; i + 1 < ns; i++) {
        int g = s[i + 1] - s[i];
        if (s[i] >= lo_end && s[i + 1] <= hi_end && g >= 2) {
            if (mult[g] == 0) dl[nd++] = g;
            mult[g]++;
        }
    }
    hn = 0;
    for (int i = 0; i < nd; i++) {
        int g = dl[i];
        heap[hn].g = (long long)g * g - sqsplit(2, g); heap[hn].len = g; heap[hn].cnt = 1;
        heap[hn].mult = mult[g]; mult[g] = 0; hn++;
    }
    for (int i = hn / 2 - 1; i >= 0; i--) {   /* heapify */
        int j = i;
        for (;;) {
            int l = 2 * j + 1, r = l + 1, m = j;
            if (l < hn && heap[l].g > heap[m].g) m = l;
            if (r < hn && heap[r].g > heap[m].g) m = r;
            if (m == j) break;
            HE tmp = heap[m]; heap[m] = heap[j]; heap[j] = tmp; j = m;
        }
    }
    long long c = locked + mid;
    int left = unknown;
    while (left > 0 && hn > 0) {
        HE e = hpop();
        int take = e.mult < left ? e.mult : left;
        c -= e.g * take;
        left -= take;
        e.cnt++;
        if (e.cnt + 1 <= e.len) {
            e.g = sqsplit(e.cnt, e.len) - sqsplit(e.cnt + 1, e.len);
            hpush(e);
        }
    }
    if (left > 0) return 1LL << 40;
    return c > quick ? c : quick;
}

/* try to add mark x; on success fill sums[k+1] and mark the differences; returns 1 if ok */
static int newd[MAXN + 2];
static int add_mark(int k, int x) {
    int nd = 0;
    for (int i = 0; i < nlow; i++) {
        int d = x - low[i];
        if (diffused[d]) goto fail;
        diffused[d] = 2;
        newd[nd++] = d;
    }
    for (int i = 0; i < nhigh; i++) {
        int d = high[i] - x;
        if (diffused[d]) goto fail;
        diffused[d] = 2;
        newd[nd++] = d;
    }
    for (int i = 0; i < nd; i++) diffused[newd[i]] = 1;
    /* new sums: x + every placed mark, and 2x; merge into sorted array */
    {
        int add[MAXN + 2], na = 0;
        for (int i = 0; i < nlow; i++) add[na++] = x + low[i];
        add[na++] = 2 * x;
        for (int i = 0; i < nhigh; i++) add[na++] = x + high[i];
        /* add[] is sorted because low < x < high */
        int *a = sums[k], *b = sums[k + 1];
        int i = 0, j = 0, o = 0;
        while (i < nsums[k] || j < na) {
            if (j >= na || (i < nsums[k] && a[i] < add[j])) b[o++] = a[i++];
            else b[o++] = add[j++];
        }
        nsums[k + 1] = o;
    }
    return 1;
fail:
    for (int i = 0; i < nd; i++) diffused[newd[i]] = 0;
    return 0;
}
static void remove_diffs(int x) {
    for (int i = 0; i < nlow; i++) diffused[x - low[i]] = 0;
    for (int i = 0; i < nhigh; i++) diffused[high[i] - x] = 0;
}

static void print_set(long long S) {
    printf("new best S=%lld D=%d A=", S, D);
    for (int i = 0; i < nlow; i++) printf("%d ", low[i]);
    for (int i = 0; i < nhigh; i++) printf("%d%c", high[i], i + 1 < nhigh ? ' ' : '\n');
    fflush(stdout);
}

static void search(int k) {   /* k = number of placed marks; sums[k] valid */
    nodes++;
    int a = low[nlow - 1], b = high[0];
    int left = n - k;          /* marks still to place, all in (a,b) */
    int side;                  /* 0 low, 1 high */
    if (nhigh == 1 && nlow >= 2) side = 1;          /* second largest mark next */
    else side = (a <= D - b) ? 0 : 1;
    for (int c = 1;; c++) {
        int x;
        if (side == 0) x = a + c; else x = b - c;
        if (x <= a || x >= b) break;
        /* room: the marks between the new mark and the far side, both included:
           left+1 marks in a segment, needs length >= C(left+1,2)  */
        int seg = (side == 0) ? (b - x) : (x - a);
        if (seg < left * (left + 1) / 2) break;
        if (side == 1 && nhigh == 1 && D - x < low[1]) continue;   /* reflection */
        if (!add_mark(k, x)) continue;
        if (side == 0) low[nlow++] = x;
        else {
            for (int i = nhigh; i > 0; i--) high[i] = high[i - 1];
            high[0] = x; nhigh++;
        }
        int unknown = t - nsums[k + 1];
        long long lb = bound(k + 1, unknown, low[nlow - 1], high[0] + D);
        if (lb < U) {
            if (left == 1) {      /* complete set: lb is exact (no unknown sums) */
                U = (int)lb;
                print_set(lb);
            } else search(k + 1);
        }
        if (side == 0) nlow--;
        else {
            for (int i = 0; i + 1 < nhigh; i++) high[i] = high[i + 1];
            nhigh--;
        }
        remove_diffs(x);
    }
}

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: p2 n Dlo Dhi U\n"); return 1; }
    n = atoi(argv[1]);
    int Dlo = atoi(argv[2]), Dhi = atoi(argv[3]);
    U = atoi(argv[4]);
    t = n * (n + 1) / 2;
    if (Dhi > 250 || n < 3 || n > MAXN - 2) return 1;
    clock_t c0 = clock();
    long long tot = 0;
    for (D = Dlo; D <= Dhi; D++) {
        if (sqsplit(t - 1, 2 * D) >= U) { printf("D=%d cut: L(t-1,2D)=%lld >= U=%d\n", D, sqsplit(t - 1, 2 * D), U); continue; }
        memset(diffused, 0, sizeof diffused);
        low[0] = 0; nlow = 1; high[0] = D; nhigh = 1;
        diffused[D] = 1;
        sums[2][0] = 0; sums[2][1] = D; sums[2][2] = 2 * D; nsums[2] = 3;
        nodes = 0;
        search(2);
        tot += nodes;
        printf("D=%d nodes=%lld total=%lld U=%d cpu=%.1f\n", D, nodes, tot, U, (double)(clock() - c0) / CLOCKS_PER_SEC);
        fflush(stdout);
    }
    printf("END n=%d D=%d..%d U=%d nodes=%lld\n", n, Dlo, Dhi, U, tot);
    return 0;
}
