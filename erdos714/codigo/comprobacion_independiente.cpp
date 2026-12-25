// m714.cpp -- independent check for Erdos #714 (own code, no nauty).
// H on n=2r+h vertices is "r-joined" iff for every h-set S, no union of components of H-S has exactly r vertices.
// m_h(r) = min e(H). Exhaustive generation by removing a MAXIMUM-degree vertex: every H with E edges and
// max degree D comes from P = H - v (E-D edges, max degree <= D) plus a vertex joined to D vertices of
// P-degree <= D-1; r-joinedness is inherited by P (level h-1). Isomorph rejection: my own canonical form
// (components, individualization-refinement with twin pruning). Usage:
//   m714 count N            -> number of graphs on N vertices by edges (sanity test, no property)
//   m714 cell r h E [out]   -> number of r-joined graphs on 2r+h vertices with E edges (up to iso)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <map>
#include <tuple>
#include <unordered_set>
#include <algorithm>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
static int R = 1000;
struct Gr { int n; u32 adj[32]; };
static long long leaves = 0;

// ---------- canonical form ----------
static int K; static u32 LA[32];
static vector<u32> best; static bool haveBest;
static void refine(vector<vector<int>>& cells) {
    for (;;) {
        int nc = cells.size(); u32 cm[32];
        for (int c = 0; c < nc; c++) { cm[c] = 0; for (int v : cells[c]) cm[c] |= 1u << v; }
        vector<vector<int>> out; bool changed = false;
        for (int c = 0; c < nc; c++) {
            if (cells[c].size() == 1) { out.push_back(cells[c]); continue; }
            vector<pair<vector<int>, int>> sv;
            for (int v : cells[c]) { vector<int> s(nc); for (int d = 0; d < nc; d++) s[d] = __builtin_popcount(LA[v] & cm[d]); sv.push_back({s, v}); }
            stable_sort(sv.begin(), sv.end(), [](const pair<vector<int>,int>& a, const pair<vector<int>,int>& b){ return a.first < b.first; });
            size_t i = 0;
            while (i < sv.size()) { size_t j = i; vector<int> g; while (j < sv.size() && sv[j].first == sv[i].first) g.push_back(sv[j++].second); out.push_back(g); i = j; }
            if (out.size() - (size_t)0 > 0 && false) {}
        }
        if (out.size() != cells.size()) changed = true;
        cells.swap(out);
        if (!changed) return;
    }
}
static void search(vector<vector<int>> cells) {
    refine(cells);
    int t = -1; for (size_t c = 0; c < cells.size(); c++) if (cells[c].size() > 1) { t = c; break; }
    if (t < 0) {
        leaves++;
        int lab[32], pos[32]; for (int i = 0; i < K; i++) { lab[i] = cells[i][0]; pos[lab[i]] = i; }
        vector<u32> rows(K);
        for (int i = 0; i < K; i++) { u32 m = LA[lab[i]], row = 0; while (m) { int w = __builtin_ctz(m); m &= m - 1; row |= 1u << pos[w]; } rows[i] = row; }
        if (!haveBest || rows < best) { best = rows; haveBest = true; }
        return;
    }
    vector<int> tried;
    for (int v : cells[t]) {
        bool tw = false;
        for (int u : tried) if ((LA[u] & ~(1u << v)) == (LA[v] & ~(1u << u))) { tw = true; break; }
        if (tw) continue;
        tried.push_back(v);
        vector<vector<int>> nc; nc.reserve(cells.size() + 1);
        for (size_t c = 0; c < cells.size(); c++) {
            if ((int)c != t) { nc.push_back(cells[c]); continue; }
            nc.push_back({v}); vector<int> rest; for (int w : cells[c]) if (w != v) rest.push_back(w); nc.push_back(rest);
        }
        search(nc);
    }
}
static string canon(const Gr& g) {
    u32 all = g.n == 32 ? 0xffffffffu : ((1u << g.n) - 1), seen = 0;
    vector<vector<u32>> comps;
    for (int s = 0; s < g.n; s++) {
        if (seen >> s & 1) continue;
        u32 c = 1u << s, f = c;
        while (f) { int v = __builtin_ctz(f); f &= f - 1; u32 nw = g.adj[v] & ~c; c |= nw; f |= nw; }
        seen |= c;
        int loc[32], k = 0, gl[32]; u32 m = c; while (m) { int v = __builtin_ctz(m); m &= m - 1; loc[v] = k; gl[k++] = v; }
        K = k; for (int i = 0; i < k; i++) { u32 a = g.adj[gl[i]], la = 0; while (a) { int w = __builtin_ctz(a); a &= a - 1; la |= 1u << loc[w]; } LA[i] = la; }
        haveBest = false; vector<int> c0(k); for (int i = 0; i < k; i++) c0[i] = i;
        search({c0});
        vector<u32> code; code.push_back(k); code.insert(code.end(), best.begin(), best.end());
        comps.push_back(code);
    }
    (void)all;
    sort(comps.begin(), comps.end());
    string s; for (auto& c : comps) s.append((const char*)c.data(), c.size() * 4);
    return s;
}
// ---------- property ----------
static bool joined(const Gr& g) {
    int n = g.n; if (n < 2 * R) return true;
    int h = n - 2 * R; u32 full = (n == 32) ? 0xffffffffu : ((1u << n) - 1);
    // enumerate h-subsets with Gosper's hack (h may be 0)
    u64 S = (h == 0) ? 0 : ((1ull << h) - 1);
    for (;;) {
        u32 mask = full & ~(u32)S; u64 sums = 1;
        while (mask) {
            int s = __builtin_ctz(mask); u32 c = 1u << s, f = c;
            while (f) { int v = __builtin_ctz(f); f &= f - 1; u32 nw = g.adj[v] & mask & ~c; c |= nw; f |= nw; }
            mask &= ~c; sums |= sums << __builtin_popcount(c);
        }
        if (sums >> R & 1) return false;
        if (h == 0) return true;
        u64 cc = S & -S, rr = S + cc; S = (((rr ^ S) >> 2) / cc) | rr;
        if (S >> n) return true;
    }
}
// ---------- generation ----------
static map<tuple<int,int,int>, vector<Gr>> memo;
static const vector<Gr>& X(int n, int E, int D) {   // joined (when n>=2R) graphs, n vertices, E edges, max degree exactly D
    auto key = make_tuple(n, E, D);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    vector<Gr> res;
    if (n == 1) { if (E == 0 && D == 0) { Gr g; g.n = 1; g.adj[0] = 0; res.push_back(g); } }
    else if (D <= n - 1 && E >= D && 2 * E <= n * D && !(D == 0 && E > 0) && E <= n * (n - 1) / 2) {
        unordered_set<string> seen;
        for (int Dp = 0; Dp <= D; Dp++) {
            if (E - D < 0) break;
            const vector<Gr>& par = X(n - 1, E - D, Dp);
            for (const Gr& P : par) {
                int cand[32], nc = 0;
                for (int v = 0; v < n - 1; v++) if (__builtin_popcount(P.adj[v]) <= D - 1) cand[nc++] = v;
                if (nc < D) continue;
                // enumerate D-subsets of cand
                int idx[32]; for (int i = 0; i < D; i++) idx[i] = i;
                for (;;) {
                    Gr c; c.n = n; memcpy(c.adj, P.adj, sizeof(u32) * (n - 1)); c.adj[n - 1] = 0;
                    for (int i = 0; i < D; i++) { int v = cand[idx[i]]; c.adj[v] |= 1u << (n - 1); c.adj[n - 1] |= 1u << v; }
                    if (joined(c)) { string k = canon(c); if (seen.insert(k).second) res.push_back(c); }
                    int i = D - 1; while (i >= 0 && idx[i] == nc - D + i) i--;
                    if (i < 0) break;
                    idx[i]++; for (int j = i + 1; j < D; j++) idx[j] = idx[j - 1] + 1;
                }
            }
        }
    }
    return memo[key] = res;
}
static void g6(const Gr& g, FILE* f) {
    int n = g.n; string s; s += (char)(63 + n);
    int bits = 0, cur = 0;
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { cur = cur << 1 | ((g.adj[i] >> j) & 1); if (++bits == 6) { s += (char)(63 + cur); bits = cur = 0; } }
    if (bits) s += (char)(63 + (cur << (6 - bits)));
    fprintf(f, "%s\n", s.c_str());
}
int main(int argc, char** argv) {
    if (argc >= 3 && !strcmp(argv[1], "count")) {
        int N = atoi(argv[2]); long long tot = 0;
        for (int E = 0; E <= N * (N - 1) / 2; E++) { long long c = 0; for (int D = 0; D < N; D++) c += X(N, E, D).size(); printf("n=%d E=%d count=%lld\n", N, E, c); tot += c; }
        printf("n=%d total=%lld leaves=%lld\n", N, tot, leaves); return 0;
    }
    if (argc >= 5 && !strcmp(argv[1], "cell")) {
        R = atoi(argv[2]); int h = atoi(argv[3]), E = atoi(argv[4]), n = 2 * R + h;
        FILE* f = argc > 5 ? fopen(argv[5], "w") : nullptr; long long c = 0;
        for (int D = 0; D < n; D++) { const vector<Gr>& L = X(n, E, D); c += L.size(); if (f) for (auto& g : L) g6(g, f); }
        if (f) fclose(f);
        printf("r=%d h=%d n=%d E=%d joined=%lld leaves=%lld\n", R, h, n, E, c, leaves); return 0;
    }
    if (argc >= 4 && !strcmp(argv[1], "min")) {   // smallest E with an r-joined graph on 2r+h vertices, and how many
        R = atoi(argv[2]); int h = atoi(argv[3]), n = 2 * R + h;
        for (int E = 0; E <= n * (n - 1) / 2; E++) { long long c = 0; for (int D = 0; D < n; D++) c += X(n, E, D).size();
            if (c) { printf("r=%d h=%d n=%d m=%d ex=%d extremal=%lld leaves=%lld\n", R, h, n, E, n*(n-1)/2 - E, c, leaves);
                     if (argc > 4) { FILE* f = fopen(argv[4], "w"); for (int D = 0; D < n; D++) for (auto& g : X(n, E, D)) g6(g, f); fclose(f); }
                     return 0; } }
        return 0;
    }
    if (argc >= 3 && !strcmp(argv[1], "canon")) {   // read graph6 lines, print sorted distinct canonical codes (hex) and the count
        FILE* f = fopen(argv[2], "r"); char buf[4096]; vector<string> out; long long lines = 0;
        while (fgets(buf, sizeof buf, f)) {
            int L = strlen(buf); while (L && (buf[L-1] == '\n' || buf[L-1] == '\r')) buf[--L] = 0; if (!L) continue;
            Gr g; g.n = buf[0] - 63; memset(g.adj, 0, sizeof g.adj); int k = 1, bit = 6, cur = 0;
            for (int j = 1; j < g.n; j++) for (int i = 0; i < j; i++) { if (bit == 6) { cur = buf[k++] - 63; bit = 0; } int b = (cur >> (5 - bit)) & 1; bit++; if (b) { g.adj[i] |= 1u << j; g.adj[j] |= 1u << i; } }
            string c = canon(g), hx; char t[3]; for (unsigned char ch : c) { snprintf(t, 3, "%02x", ch); hx += t; } out.push_back(hx); lines++;
        }
        sort(out.begin(), out.end()); out.erase(unique(out.begin(), out.end()), out.end());
        for (auto& x : out) printf("%s\n", x.c_str()); fprintf(stderr, "lines=%lld distinct=%zu\n", lines, out.size()); return 0;
    }
    if (argc >= 5 && !strcmp(argv[1], "check")) {   // check r h file.g6: edges and r-joinedness of each graph (literal, all h-subsets)
        R = atoi(argv[2]); int h = atoi(argv[3]); FILE* f = fopen(argv[4], "r"); char buf[4096]; int ok = 0, bad = 0;
        while (fgets(buf, sizeof buf, f)) {
            int L = strlen(buf); while (L && (buf[L-1] == '\n' || buf[L-1] == '\r')) buf[--L] = 0; if (!L) continue;
            Gr g; g.n = buf[0] - 63; memset(g.adj, 0, sizeof g.adj); int k = 1, bit = 6, cur = 0, e = 0;
            for (int j = 1; j < g.n; j++) for (int i = 0; i < j; i++) { if (bit == 6) { cur = buf[k++] - 63; bit = 0; } int b = (cur >> (5 - bit)) & 1; bit++; if (b) { g.adj[i] |= 1u << j; g.adj[j] |= 1u << i; e++; } }
            bool jn = g.n == 2 * R + h && joined(g); printf("n=%d edges=%d joined=%d ex=%d\n", g.n, e, (int)jn, g.n*(g.n-1)/2 - e); if (jn) ok++; else bad++;
        }
        fprintf(stderr, "joined=%d not=%d\n", ok, bad); return 0;
    }
    fprintf(stderr, "usage\n"); return 1;
}
