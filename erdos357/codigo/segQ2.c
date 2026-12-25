#ifndef SEGQ_BODY
/* Erdos #357 / OEIS A364132 -- engine Q (bitsets, shared D, 64/128-bit windows, chain tables shared between parent and child).
   Question: is there an increasing sequence s_1<...<s_n in {1..N} (N<=126) whose segment sums
   s_i+...+s_k are pairwise distinct?   mode first: stop at the first one;  mode count: count all.

   NODE = valid prefix s_1<...<s_j, r = n-j terms missing, P_a = s_1+...+s_a.
     D   segment sums of the prefix = { P_b - P_a }
     B   { b>=1 : (P_j - P_a) + b in D for some a in 0..j }  (x can be appended <=> x not in B; D subset of B)
     C   { v in (s_j,N] : v not in D }                      ("free" values)
     u->w (u<w in C) is an edge iff u+w not in D;  L(u) = number of terms of the longest path from u
   RULES (soundness proved in the write-up)
     R1 (chain rule, r>=2): x is a child only if x in C\B and there is v>x in C with x+v not in B and L(v)>=r-1.
     R2 (three terms, r>=3): moreover there is w>v in C with v+w not in D, x+v+w not in B and L(w)>=r-2.
     R3 (forced runs, r>=3): let X be the set of x kept by R1,R2.  If L(x)=r for every x in X, put
        Q_1 = X, Q_2 = { v : L(v)=r-1, x+v not in B for some x<v in Q_1 },
        Q_{i+1} = { w : L(w)=r-i, u+w not in D for some u<w in Q_i }.
        Then the i-th new term of every solution lies in Q_i.  If Q_i = {f_i} for i in a run a..b, the sums
        f_u+...+f_v (a<=u<v<=b) and, when a=1, (P_j-P_k)+f_1+...+f_v (k<j) are sums of distinct segments not
        inside the prefix: if one of them is in D, or two coincide, or one equals a forced term, the node
        has no solution below it and gets no children.
     r=1: the children are all x in C\B (each is a solution).
   Tasks = prefixes of length SPLIT kept by the rules; one log line each (append + resume).
   Usage: segQ n N split first|count threads [logfile]
   Build: cc -O3 -march=native -o segQ segQ.c -lpthread      options: -DR2=0, -DR3=0
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
typedef uint64_t u64;
typedef unsigned __int128 u128;
#define MAXN 48
#define WMAX 64
#ifndef R2
#define R2 1
#endif
#ifndef R3
#define R3 1
#endif
static int n, N, SPLIT, countmode, B64;
/* table of the chain lengths of a node: E[l] = { u : L(u) = l } (bit i <-> value base0+i), lev[u] = L(u) or 0 */
typedef struct { u64 E[72]; int top; unsigned char lev[128]; } Tab64;
typedef struct { u128 E[132]; int top; unsigned char lev[128]; } Tab128;
static volatile int g_found = 0;
typedef struct { u64 B[MAXN+2][WMAX+8]; int nw[MAXN+2]; u64 D[WMAX+8]; u64 S[WMAX+8]; int P[MAXN+2]; int s[MAXN+2];
                 u64 nodes, sols; int found; int wit[MAXN+2];
                 int collect; int ntask, captask; int *task; u64 dep[MAXN+2]; u64 k3;
                 Tab64 t64[MAXN+2]; Tab128 t128[MAXN+2]; void *tp[MAXN+2]; int tt[MAXN+2]; u64 nshare, ncomp; } Ctx;
static inline int tst(const u64 *D, int t){ return (int)((D[t>>6] >> (t&63)) & 1); }
static inline u128 win128(const u64 *D, int t) {      /* bits [t, t+128) */
    int w = t >> 6, sh = t & 63;
    u128 r = (((u128)D[w+1] << 64) | D[w]) >> sh;
    r |= (((u128)D[w+2] << 64) << 1) << (63 - sh);
    return r;
}
static inline u64 win64(const u64 *D, int t) {        /* bits [t, t+64) */
    int w = t >> 6, sh = t & 63;
    return (D[w] >> sh) | ((D[w+1] << 1) << (63 - sh));
}
static inline int pop128(u128 v){ return __builtin_popcountll((u64)v)+__builtin_popcountll((u64)(v>>64)); }
static inline int hi128(u128 v){ return ((u64)(v>>64)) ? 127-__builtin_clzll((u64)(v>>64)) : 63-__builtin_clzll((u64)v); }
static inline int lo128(u128 v){ return ((u64)v) ? __builtin_ctzll((u64)v) : 64+__builtin_ctzll((u64)(v>>64)); }
static inline int pop64(u64 v){ return __builtin_popcountll(v); }
static inline int hi64(u64 v){ return 63-__builtin_clzll(v); }
static inline int lo64(u64 v){ return __builtin_ctzll(v); }
static void dfs(Ctx *c, int j);

/* append x to the prefix of length j: D gets the new sums, B[j+1] = (B[j] >> x) | D */
static inline void push(Ctx *c, int j, int x) {
    int Pn = c->P[j] + x; c->P[j+1] = Pn; c->s[j] = x;
    for (int a = 0; a <= j; a++) { int v = Pn - c->P[a]; c->D[v>>6] |= 1ULL << (v&63); }
    int nwq = (Pn >> 6) + 1; if (nwq < 10) nwq = 10;
    const u64 *pb = c->B[j]; u64 *qb = c->B[j+1]; int nwp = c->nw[j];
    int ws = x >> 6, bs = x & 63;
    for (int w = 0; w < nwq; w++) {
        u64 lo = (w+ws < nwp) ? pb[w+ws] : 0, hi = (w+ws+1 < nwp) ? pb[w+ws+1] : 0;
        qb[w] = (lo >> bs) | ((hi << 1) << (63-bs)) | c->D[w];
    }
    qb[nwq] = qb[nwq+1] = qb[nwq+2] = qb[nwq+3] = 0;
    c->nw[j+1] = nwq;
}
static inline void pop_(Ctx *c, int j) {
    int Pn = c->P[j+1];
    for (int a = 0; a <= j; a++) { int v = Pn - c->P[a]; c->D[v>>6] &= ~(1ULL << (v&63)); }
}
/* R3 check on the forced terms f[0..nf-1] at positions lev[0..nf-1] (1-based); returns 1 if the node is dead */
static int forced_dead(Ctx *c, int j, const int *f, const int *lev, int nf) {
    int list[MAXN*MAXN+MAXN]; int nl = 0; int dead = 0;
    for (int u = 0; u < nf; u++) { int t = f[u]; c->S[t>>6] |= 1ULL << (t&63); list[nl++] = t; }
    for (int a = 0; a < nf && !dead; ) {
        int b = a; while (b+1 < nf && lev[b+1] == lev[b]+1) b++;
        for (int u = a; u <= b && !dead; u++) { int t = f[u];
            for (int v = u+1; v <= b; v++) { t += f[v];
                if (tst(c->D, t) || tst(c->S, t)) { dead = 1; break; }
                c->S[t>>6] |= 1ULL << (t&63); list[nl++] = t; } }
        if (lev[a] == 1 && !dead) { int t0 = 0;
            for (int v = a; v <= b && !dead; v++) { t0 += f[v];
                for (int k = 0; k < j; k++) { int t = c->P[j] - c->P[k] + t0;
                    if (tst(c->D, t) || tst(c->S, t)) { dead = 1; break; }
                    c->S[t>>6] |= 1ULL << (t&63); list[nl++] = t; } } }
        a = b + 1;
    }
    for (int i = 0; i < nl; i++) c->S[list[i]>>6] = 0;
    return dead;
}
#define SEGQ_BODY
#define T u64
#define WIN win64
#define POP pop64
#define HIB hi64
#define LOB lo64
#define NODEFN node64
#define TBITS 64
#define TAB Tab64
#define TABARR t64
#define BASE0 B64
#include "segQ2.c"
#undef T
#undef WIN
#undef POP
#undef HIB
#undef LOB
#undef NODEFN
#undef TBITS
#undef TAB
#undef TABARR
#undef BASE0
#define T u128
#define WIN win128
#define POP pop128
#define HIB hi128
#define LOB lo128
#define NODEFN node128
#define TBITS 128
#define TAB Tab128
#define TABARR t128
#define BASE0 1
#include "segQ2.c"
#undef SEGQ_BODY

static void dfs(Ctx *c, int j) {
    c->nodes++; c->dep[j]++;
    if (j == n) { c->sols++; if (!c->found) { c->found = 1; memcpy(c->wit, c->s, sizeof(int)*n); } if (!countmode) g_found = 1; return; }
    int last = j ? c->s[j-1] : 0;
#ifdef FORCE128
    node128(c, j, last);
#else
    if (N - last <= 64) node64(c, j, last); else node128(c, j, last);
#endif
}

static int nt; static int *tasks; static char *done; static int nextt = 0;
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static u64 total = 0, totsols = 0; static int anyfound = 0; static int gwit[MAXN+2];
static FILE *logf = NULL; static u64 gdep[MAXN+2]; static u64 gk3, gsh, gcp;
static void ctx_reset(Ctx *c) { c->nodes = 0; c->sols = 0; c->found = 0; memset(c->dep, 0, sizeof c->dep); c->k3 = 0; c->nshare = c->ncomp = 0; }
static Ctx *ctx_new(void) { Ctx *c = calloc(1, sizeof(Ctx)); c->nw[0] = 10; return c; }
static void *worker(void *arg) {
    Ctx *c = ctx_new();
    for (;;) {
        pthread_mutex_lock(&mu);
        while (nextt < nt && done[nextt]) nextt++;
        int t = (nextt < nt) ? nextt++ : -1;
        pthread_mutex_unlock(&mu);
        if (t < 0 || g_found) break;
        ctx_reset(c);
        for (int i = 0; i < SPLIT; i++) { push(c, i, tasks[(size_t)SPLIT*t + i]); c->tt[i] = 0; }
        dfs(c, SPLIT);
        for (int i = SPLIT-1; i >= 0; i--) pop_(c, i);
        pthread_mutex_lock(&mu);
        int complete = !(g_found && !c->found);
        char buf[1024]; int o = snprintf(buf, sizeof buf, "task");
        for (int i = 0; i < SPLIT; i++) o += snprintf(buf+o, sizeof buf - o, " %d", tasks[(size_t)SPLIT*t+i]);
        o += snprintf(buf+o, sizeof buf - o, " %llu %llu %s", (unsigned long long)c->nodes, (unsigned long long)c->sols,
                      c->found ? "FOUND" : (complete ? "none" : "interrupted"));
        if (c->found && !countmode) { o += snprintf(buf+o, sizeof buf - o, " :"); for (int i = 0; i < n; i++) o += snprintf(buf+o, sizeof buf - o, " %d", c->wit[i]); }
        o += snprintf(buf+o, sizeof buf - o, "\n");
        if (complete && logf) { fputs(buf, logf); fflush(logf); }
        if (c->found && !anyfound) { anyfound = 1; memcpy(gwit, c->wit, sizeof(int)*n); }
        total += c->nodes; totsols += c->sols; gk3 += c->k3; gsh += c->nshare; gcp += c->ncomp;
        for (int i = 0; i <= n; i++) gdep[i] += c->dep[i];
        pthread_mutex_unlock(&mu);
    }
    free(c); return NULL;
}
int main(int argc, char **argv) {
    if (argc < 6) { fprintf(stderr, "usage: segQ n N split first|count threads [logfile]\n"); return 2; }
    n = atoi(argv[1]); N = atoi(argv[2]); SPLIT = atoi(argv[3]); countmode = !strcmp(argv[4], "count");
    int nth = atoi(argv[5]);
    long long maxtot = 0; for (int i = 0; i < n; i++) maxtot += N - i;
    if (n < 3 || n > MAXN-2 || N < n || N > 126 || maxtot/64 + 12 > WMAX || SPLIT < 1 || SPLIT >= n || nth < 1 || nth > 64) { fprintf(stderr, "parameters out of range\n"); return 2; }
    B64 = N - 63; if (B64 < 1) B64 = 1;
    Ctx *c0 = ctx_new(); ctx_reset(c0);
    c0->collect = 1; c0->ntask = 0; c0->captask = 1024; c0->task = malloc(sizeof(int)*SPLIT*c0->captask);
    dfs(c0, 0);
    nt = c0->ntask; tasks = c0->task; done = calloc(nt+1, 1);
    total = c0->nodes; for (int i = 0; i <= n; i++) gdep[i] = c0->dep[i]; gk3 = c0->k3;
    int ndone = 0;
    if (argc > 6) {
        FILE *f = fopen(argv[6], "r");
        if (f) {
            char line[1024];
            while (fgets(line, sizeof line, f)) {
                if (strncmp(line, "task ", 5)) continue;
                size_t ln = strlen(line); if (ln == 0 || line[ln-1] != '\n') continue;     /* torn last line */
                int v[16]; char *q = line + 4;
                for (int i = 0; i < SPLIT; i++) v[i] = (int)strtol(q, &q, 10);
                unsigned long long nd = strtoull(q, &q, 10), so = strtoull(q, &q, 10);
                int isnone = strstr(q, "none") != NULL, isfound = strstr(q, "FOUND") != NULL;
                if (!isnone && !isfound) continue;
                for (int t = 0; t < nt; t++) if (!done[t] && !memcmp(tasks + (size_t)SPLIT*t, v, sizeof(int)*SPLIT)) {
                    done[t] = 1; ndone++; total += nd; totsols += so; if (isfound && !countmode) anyfound = 2; break; }
            }
            fclose(f);
        }
        logf = fopen(argv[6], "a");
        if (logf && ndone == 0) { fprintf(logf, "segQ n=%d N=%d split=%d tasks=%d top_nodes=%llu mode=%s R2=%d R3=%d\n", n, N, SPLIT, nt, (unsigned long long)c0->nodes, argv[4], R2, R3); fflush(logf); }
    }
    printf("segQ n=%d N=%d split=%d tasks=%d top_nodes=%llu threads=%d mode=%s R2=%d R3=%d resumed=%d\n", n, N, SPLIT, nt, (unsigned long long)c0->nodes, nth, argv[4], R2, R3, ndone);
    fflush(stdout);
    if (anyfound != 2 || countmode) {
        pthread_t th[64];
        for (int i = 0; i < nth; i++) pthread_create(&th[i], NULL, worker, NULL);
        for (int i = 0; i < nth; i++) pthread_join(th[i], NULL);
    }
    char res[1024]; int o;
    if (anyfound == 1 && !countmode) { o = snprintf(res, sizeof res, "RESULT found %d %d nodes>=%llu :", n, N, (unsigned long long)total); for (int i = 0; i < n; i++) o += snprintf(res+o, sizeof res - o, " %d", gwit[i]); }
    else if (anyfound == 2) snprintf(res, sizeof res, "RESULT found (in resumed log) %d %d", n, N);
    else snprintf(res, sizeof res, "RESULT %s %d %d nodes=%llu sols=%llu", totsols ? "count" : "none", n, N, (unsigned long long)total, (unsigned long long)totsols);
    puts(res); if (logf) { fprintf(logf, "%s\n", res); fclose(logf); }
    if (getenv("DEPTHS")) { printf("R3 kills %llu shared %llu computed %llu\n", (unsigned long long)gk3,(unsigned long long)gsh,(unsigned long long)gcp);
        for (int i = 0; i <= n; i++) printf("depth %d %llu\n", i, (unsigned long long)gdep[i]); }
    return 0;
}
#else
/* ---------------- node body, compiled twice (T = u64 when N - s_j <= 64, and T = u128) ----------------
   bit i of a T mask  <->  value base0+i  (base0 fixed: max(1,N-63) for u64, 1 for u128)                  */
static void NODEFN(Ctx *c, int j, int last) {
    const int r = n - j, base0 = BASE0;
    const u64 *D = c->D, *B = c->B[j];
    T full = (~(T)0 << (last + 1 - base0)) & ((N - base0 >= TBITS - 1) ? ~(T)0 : ((((T)1) << (N - base0 + 1)) - 1));
    T C = ~WIN(D, base0) & full;
    T cand;
    c->tt[j] = 0;
    if (r == 1) {
        cand = C & ~WIN(B, base0);
#ifdef LASTN
        cand &= (T)1 << (N - base0);
#endif
        if (!cand) return;
        if (countmode) { int k = POP(cand); c->sols += k; c->nodes += k; c->dep[n] += k;
            if (!c->found) { c->found = 1; c->s[j] = base0 + LOB(cand); memcpy(c->wit, c->s, sizeof(int)*n); } return; }
    } else {
        if (POP(C) < r) return;
        TAB *tb = NULL;
#ifndef NOSHARE
        if (j > 0 && c->tt[j-1] == TBITS) {
            /* The parent's table stays valid for the values > s_j unless one of the new sums
               t = s_a+...+s_j (at least two terms) removes a free value or the only edge u->w that
               realises L(u) (u+w = t).  Checked exactly; otherwise the table is recomputed. */
            TAB *pt = (TAB *)c->tp[j-1]; const unsigned char *lv = pt->lev; int changed = 0;
            for (int a = j-2; a >= 0 && !changed; a--) {
                int t = c->P[j] - c->P[a];
                if (t > 2*N - 1) break;
                if (t <= N && lv[t]) { changed = 1; break; }
                if (t >= 2*last + 3) {
                    int ulo = t - N; if (ulo < last + 1) ulo = last + 1;
                    for (int u = ulo; 2*u < t; u++) {
                        int w = t - u;
                        if (lv[u] && lv[w] && lv[u] == lv[w] + 1) {
                            T ub = (T)1 << (u - base0);
                            T succ = C & ~WIN(D, base0 + u) & ~((ub << 1) - 1);
                            if (!(succ & pt->E[lv[w]])) { changed = 1; break; }
                        }
                    }
                }
            }
            if (!changed) { tb = pt; c->nshare++; }
        }
#endif
        if (!tb) {
            tb = &c->TABARR[j]; c->ncomp++;
            T *E = tb->E; int top = 0;
            memset(tb->lev, 0, sizeof tb->lev);
            T rest = C;
            while (rest) {
                int ui = HIB(rest); T ub = (T)1 << ui; rest ^= ub;
                T succ = C & ~WIN(D, 2*base0 + ui) & ~((ub << 1) - 1);
                int l = top;
                while (l >= 1 && !(succ & E[l])) l--;
#ifdef LASTN
                if (l == 0 && base0 + ui != N) { C ^= ub; continue; }   /* chains must end at N */
#endif
                l++;
                if (l > top) { top = l; E[l] = 0; }
                E[l] |= ub; tb->lev[base0 + ui] = (unsigned char)l;
            }
            tb->top = top;
        }
        c->tp[j] = tb; c->tt[j] = TBITS;
        const T *E = tb->E; const int top = tb->top;
        if (top < r) return;      /* a child x has an edge x->v with L(v)>=r-1, hence L(x)>=r */
        T gt_r = 0; for (int l = r+1; l <= top; l++) gt_r |= E[l];
        gt_r &= full;
        T ge_r = (E[r] & full) | gt_r;
        T good = (E[r-1] & full) | ge_r;
#if R2
        T good2 = good; if (r >= 3) good2 |= E[r-2] & full;
#endif
        T xs = ge_r & ~WIN(B, base0); cand = 0;
        while (xs) {
            int xi = LOB(xs); T xb = (T)1 << xi; xs ^= xb;
            T vs = good & ~WIN(B, 2*base0 + xi) & ~((xb << 1) - 1);
#if R2
            if (r >= 3) {
                while (vs) { int vi = LOB(vs); T vb = (T)1 << vi; vs ^= vb;
                    if (good2 & ~(WIN(D, 2*base0 + vi) | WIN(B, 3*base0 + xi + vi)) & ~((vb << 1) - 1)) { cand |= xb; break; } }
            } else
#endif
            if (vs) cand |= xb;
        }
        if (!cand) return;
#if R3
        if (r >= 3 && !(cand & gt_r)) {
            int f[MAXN+2], lev[MAXN+2]; int nf = 0;
            T Q = cand, Qn = 0;
            if (!(Q & (Q-1))) { f[nf] = base0 + LOB(Q); lev[nf] = 1; nf++; }
            T vs = E[r-1] & full;
            while (vs) { int vi = LOB(vs); T vb = (T)1 << vi; vs ^= vb;
                if (Q & (vb - 1) & ~WIN(B, 2*base0 + vi)) Qn |= vb; }
            Q = Qn; if (!(Q & (Q-1))) { f[nf] = base0 + LOB(Q); lev[nf] = 2; nf++; }
            for (int i = 2; i < r; i++) {
                T ws = E[r-i] & full; Qn = 0;
                while (ws) { int wi = LOB(ws); T wb = (T)1 << wi; ws ^= wb;
                    if (Q & (wb - 1) & ~WIN(D, 2*base0 + wi)) Qn |= wb; }
                Q = Qn; if (!(Q & (Q-1))) { f[nf] = base0 + LOB(Q); lev[nf] = i+1; nf++; }
            }
            if (nf >= 2 && forced_dead(c, j, f, lev, nf)) { c->k3++; return; }
        }
#endif
    }
    while (cand) {
        int x = base0 + LOB(cand); cand &= cand - 1;
        if (c->collect && j == SPLIT-1) {
            c->s[j] = x;
            if (c->ntask == c->captask) { c->captask *= 2; c->task = realloc(c->task, sizeof(int)*SPLIT*c->captask); }
            memcpy(c->task + (size_t)SPLIT*c->ntask, c->s, sizeof(int)*SPLIT); c->ntask++; continue;
        }
        push(c, j, x);
        dfs(c, j+1);
        pop_(c, j);
        if (g_found) return;
    }
}
#endif
