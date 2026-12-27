// sym.c (SOLVER, Claude Fable 5.2): exhaustive search for a graph on N = a*p + f vertices invariant under the
// permutation sigma = a cycles of length p (vertex k*p+i -> k*p+(i+1 mod p)) and f fixed points, with no induced C5,
// all degrees D except the LAST vertex (a fixed point, "v0") whose degree must be D0.   (dev=0: all degrees D.)
// usage: sym p a f D D0 dev [maxsol] [nodelimit]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 32
#define MAXV 600
static int p,a,f,N,D,D0,dev; static int tgt[MAXN];
static int nv; static int vlen[MAXV]; static unsigned char vu[MAXV][64], vw[MAXV][64];
static uint32_t A1[MAXN], A0[MAXN]; static int c1[MAXN], c0[MAXN];
static unsigned long long nodes=0, sols=0, nodelimit=0; static int maxsol=1;
static int val[MAXV];
static void addvar(int n,int *us,int *ws){ vlen[nv]=n; for(int i=0;i<n;i++){vu[nv][i]=us[i];vw[nv][i]=ws[i];} nv++; }
static int c5_edge(int u,int v){ // u~v just set: look for decided induced C5 u-v-w-x-y-u
  uint32_t W=A1[v]&A0[u], Y=A1[u]&A0[v]; if(!W||!Y) return 0; uint32_t Xb=A0[u]&A0[v];
  for(uint32_t t=W;t;t&=t-1){ int w=__builtin_ctz(t); uint32_t Yw=Y&A0[w]; for(uint32_t r=Yw;r;r&=r-1){ int y=__builtin_ctz(r); if(Xb&A1[w]&A1[y]) return 1; } } return 0; }
static int c5_non(int u,int v){ // u,v just set non-adjacent: C5 u-w-v-x-y-u
  uint32_t Wm=A1[u]&A1[v]; if(!Wm) return 0; uint32_t X=A1[v]&A0[u], Y=A1[u]&A0[v]; if(!X||!Y) return 0;
  for(uint32_t t=X;t;t&=t-1){ int x=__builtin_ctz(t); uint32_t Yx=Y&A1[x]; for(uint32_t r=Yx;r;r&=r-1){ int y=__builtin_ctz(r); if(Wm&A0[x]&A0[y]) return 1; } } return 0; }
static int assign(int k,int b){ // returns 1 if consistent
  int n=vlen[k]; int ok=1;
  for(int i=0;i<n;i++){ int u=vu[k][i], w=vw[k][i]; if(b){ A1[u]|=1u<<w; A1[w]|=1u<<u; c1[u]++; c1[w]++; } else { A0[u]|=1u<<w; A0[w]|=1u<<u; c0[u]++; c0[w]++; } }
  for(int i=0;i<n&&ok;i++){ int u=vu[k][i], w=vw[k][i]; if(c1[u]>tgt[u]||c1[w]>tgt[w]||c0[u]>N-1-tgt[u]||c0[w]>N-1-tgt[w]) ok=0; }
  if(ok){ int u=vu[k][0], w=vw[k][0]; if(b? c5_edge(u,w): c5_non(u,w)) ok=0; }
  return ok; }
static void undo(int k,int b){ int n=vlen[k]; for(int i=0;i<n;i++){ int u=vu[k][i], w=vw[k][i]; if(b){ A1[u]&=~(1u<<w); A1[w]&=~(1u<<u); c1[u]--; c1[w]--; } else { A0[u]&=~(1u<<w); A0[w]&=~(1u<<u); c0[u]--; c0[w]--; } } }
static void out(){ sols++; printf("SOLUTION %llu (N=%d) adjacency rows hex:",sols,N); for(int i=0;i<N;i++) printf(" %x",A1[i]); printf("\n"); fflush(stdout); }
static int stop=0;
static void dfs(int k){ if(stop) return; nodes++; if(nodelimit&&nodes>nodelimit){ stop=2; return; } if(k==nv){ out(); if((int)sols>=maxsol) stop=1; return; }
  for(int b=1;b>=0;b--){ if(assign(k,b)){ val[k]=b; dfs(k+1); } undo(k,b); if(stop) return; } }
int main(int argc,char**argv){ if(argc<7){ fprintf(stderr,"usage\n"); return 2; } p=atoi(argv[1]); a=atoi(argv[2]); f=atoi(argv[3]); D=atoi(argv[4]); D0=atoi(argv[5]); dev=atoi(argv[6]); if(argc>7) maxsol=atoi(argv[7]); if(argc>8) nodelimit=strtoull(argv[8],0,10);
  N=a*p+f; if(N>MAXN){ fprintf(stderr,"N too big\n"); return 2; } for(int i=0;i<N;i++) tgt[i]=D; if(dev) tgt[N-1]=D0;
  // variable order: vertex by vertex over representatives: fixed points first (v0 = last index first), then orbits
  int us[64], ws[64];
  // order of "rows": fixed points from N-1 down to a*p, then orbit 0..a-1
  // fixed-fixed
  for(int x=N-1;x>=a*p;x--){ for(int y=x-1;y>=a*p;y--){ us[0]=x; ws[0]=y; addvar(1,us,ws); }
    for(int k=0;k<a;k++){ for(int i=0;i<p;i++){ us[i]=x; ws[i]=k*p+i; } addvar(p,us,ws); } }
  for(int k=0;k<a;k++){ for(int dl=1; dl<=(p-1)/2; dl++){ for(int i=0;i<p;i++){ us[i]=k*p+i; ws[i]=k*p+(i+dl)%p; } addvar(p,us,ws); }
    if(p==2){ us[0]=k*p; ws[0]=k*p+1; addvar(1,us,ws); }
    for(int l=k+1;l<a;l++) for(int c=0;c<p;c++){ for(int i=0;i<p;i++){ us[i]=k*p+i; ws[i]=l*p+(i+c)%p; } addvar(p,us,ws); } }
  // sanity: number of pairs covered
  long tot=0; for(int k=0;k<nv;k++) tot+=vlen[k]; if(tot!=(long)N*(N-1)/2){ fprintf(stderr,"pair count mismatch %ld\n",tot); return 3; }
  dfs(0);
  printf("RESULT p=%d a=%d f=%d N=%d D=%d D0=%d dev=%d vars=%d nodes=%llu solutions=%llu status=%s\n",p,a,f,N,D,D0,dev,nv,nodes,sols,stop==2?"NODE-LIMIT":(stop==1?"stopped-at-maxsol":"EXHAUSTED")); return 0; }
