/* Coordinator's independent check for #620 (written without reading the lane's verifica.py/circ.c/gs64.c).
   For each witness graph: K4-free? circulant (shift-invariant)? exact alpha_tri = max size of an induced triangle-free set,
   by branch and bound on 64-bit masks. For vertex-transitive (circulant) graphs vertex 0 is forced into the set. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static int n, best; static u64 adj[64]; static long long nodes;
static void rec(u64 S, u64 C, int sz){
  nodes++;
  if (sz + __builtin_popcountll(C) <= best) return;
  if (!C){ best = sz; return; }
  int v = __builtin_ctzll(C); u64 vb = 1ULL<<v;
  /* include v: drop w ~ v having a common neighbour with v inside S (that would close a triangle) */
  u64 C2 = C & ~vb, Cin = 0, t = C2;
  while (t){ int w = __builtin_ctzll(t); t &= t-1;
    if ((adj[v]>>w & 1) && (adj[w] & adj[v] & S)) continue;
    Cin |= 1ULL<<w; }
  rec(S|vb, Cin, sz+1);
  rec(S, C2, sz);
}
int main(int argc, char**argv){
  FILE*f=fopen(argv[1],"r"); char line[200000];
  while (fgets(line,sizeof line,f)){
    if (line[0]=='#' || strlen(line)<3) continue;
    char name[32]; int t, off; sscanf(line,"%31s %d %d%n",name,&n,&t,&off);
    memset(adj,0,sizeof adj); char*p=line+off; int u,v,ne=0,k;
    while (sscanf(p," %d-%d%n",&u,&v,&k)==2){ adj[u]|=1ULL<<v; adj[v]|=1ULL<<u; p+=k; ne++; }
    /* K4: edge uv with an edge inside N(u)&N(v) */
    int k4=0;
    for (u=0;u<n&&!k4;u++) for (v=u+1;v<n&&!k4;v++) if (adj[u]>>v&1){ u64 c=adj[u]&adj[v], c2=c;
        while (c2){ int w=__builtin_ctzll(c2); c2&=c2-1; if (adj[w]&c){k4=1;break;} } }
    /* circulant? and its connection set */
    int circ=1; for (u=0;u<n&&circ;u++) for (v=0;v<n;v++){ if (((adj[u]>>v)&1) != ((adj[(u+1)%n]>>((v+1)%n))&1)){circ=0;break;} }
    char cs[256]=""; if (circ){ for (int d=1; d<=n/2; d++) if (adj[0]>>d&1){ char b[8]; sprintf(b,"%d,",d); strcat(cs,b);} }
    u64 all = (n==64)?~0ULL:((1ULL<<n)-1);
    best = 0; nodes = 0;
    if (circ){ /* force vertex 0: by transitivity some maximum set contains 0 */
      best = 0; rec(1ULL, all & ~1ULL, 1);
    } else rec(0, all, 0);
    printf("%-4s n=%d edges=%d K4free=%s circulant=%s S={%s} alpha_tri=%d claimed t=%d %s  (nodes %lld)\n",
      name,n,ne,k4?"NO":"yes",circ?"yes":"no",cs,best,t,(best==t&&!k4)?"OK":"MISMATCH",nodes);
    fflush(stdout);
  }
  return 0;
}
