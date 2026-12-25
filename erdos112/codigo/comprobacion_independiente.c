/* Coordinator's own exhaustive circulant search for #112 (written without reading bt3/bt3s/bt3b).
   Question: is there S in Z_N\{0} with S and -S disjoint, S sum-free (s1+s2 not in S, s1=s2 allowed), and
   alpha(Cay(Z_N, S u -S)) <= A ?  (A = n-1: no independent n-set.)
   Facts used (re-derived): out-neighbourhood S is independent in a transitive-triangle-free oriented graph, so |S| <= A.
   WLOG (multiplying by a unit, and by -1, which reverses all arcs): S contains g, where g = min over s in S of gcd(s,N)
   (as an integer), and every s in S has gcd(s,N) >= g.
   Search: decide the pairs {r, N-r}, r = 1..floor((N-1)/2), in increasing r: absent, r in S, or N-r in S.
   Prune (a) sum-freeness; (b) |S| <= A; (c) interval bound: after deciding all r' <= r, the vertices {0..r} have all their
   differences decided, so if they contain an independent set of size A+1 now, they always will -> prune.
   Leaf: exact alpha of the whole circulant (vertex 0 fixed) <= A. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int N,A,g, H; static int inS[256], inD[256]; static int Sl[64], ns, FS[64], fns; static long long nodes, leaves, found;
static int pc(u128 x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
static int ctz(u128 x){uint64_t l=(uint64_t)x; return l?__builtin_ctzll(l):64+__builtin_ctzll((uint64_t)(x>>64));}
static int gcdi(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
/* decision: independent set of size >= target among vertex set P with non-adjacency masks nadj */
static u128 nadj[256]; static int target;
static int indep(u128 P,int size){
  if(size>=target) return 1; if(!P) return 0;
  if(size+pc(P)<target) return 0;
  int col[128],ord[128],no=0; u128 U=P; int c=0;
  while(U){ c++; u128 Q=U; while(Q){ int v=ctz(Q); u128 b=((u128)1)<<v; Q&=~b; Q&=~nadj[v]; U&=~b; /* colour class = clique of G */ ord[no]=v; col[no]=c; no++; } }
  for(int i=no-1;i>=0;i--){ if(size+col[i]<target) return 0; int v=ord[i]; if(indep(P&nadj[v],size+1)) return 1; P&=~(((u128)1)<<v); }
  return 0; }
static void buildnadj(int m){ /* vertices 0..m-1, edge iff difference (mod N) in D */
  for(int v=0;v<m;v++){ u128 x=0; for(int u=0;u<m;u++){ if(u==v) continue; int d=((u-v)%N+N)%N; if(!inD[d]) x|=((u128)1)<<u; } nadj[v]=x; } }
static int interval_ok(int r){ /* vertices 0..r ; returns 1 if alpha <= A */
  int m=r+1; if(m<=A) return 1; buildnadj(m); target=A+1; u128 P=(m==128)?~(u128)0:((((u128)1)<<m)-1);
  return !indep(P,0); }
static int full_ok(void){ buildnadj(N); target=A+1; /* vertex 0 fixed */ return !indep(nadj[0],1); }
static int canadd(int x){ /* x in S? needs -x not in S, x not 0, sum-free with current S and itself */
  if(inS[(N-x)%N]) return 0; if(gcdi(x,N)<g) return 0;
  if(inS[(2*x)%N]) return 0; /* x+x */
  for(int i=0;i<ns;i++){ int s=Sl[i]; if(inS[(s+x)%N]) return 0; /* s+x in S */
    if((s+x)%N==x) return 0; /* impossible unless s=0 */
    if(inS[((x-s)%N+N)%N]) return 0; /* s + (x-s) = x : s and x-s in S */
    if(((s-x)%N+N)%N==x) return 0; /* x + x = s */
    if(inS[((s-x)%N+N)%N]) return 0; /* x + (s-x) = s */ }
  return 1; }
static void add(int x){ inS[x]=1; inD[x]=1; inD[N-x]=1; Sl[ns++]=x; }
static void rem(int x){ inS[x]=0; inD[x]=0; inD[N-x]=0; ns--; }
static int dfs(int r){ nodes++;
  if(r>H){ leaves++; if(full_ok()){ found++; fns=ns; memcpy(FS,Sl,sizeof(int)*ns); return 1; } return 0; }
  int opts[3],no=0; opts[no++]=0; if(ns<A){ if(canadd(r)) opts[no++]=r; if(N-r!=r && canadd(N-r)) opts[no++]=N-r; }
  if(r==g){ /* g must be in S */ no=0; if(ns<A && canadd(g)) opts[no++]=g; }
  for(int i=0;i<no;i++){ int x=opts[i]; if(x) add(x);
    int ok=interval_ok(r); if(ok && dfs(r+1)) { if(x) rem(x); return 1; }
    if(x) rem(x); }
  return 0; }
int main(int argc,char**argv){ int n=atoi(argv[1]); A=n-1; int N0=atoi(argv[2]), N1=atoi(argv[3]);
  for(N=N0;N<=N1;N++){ H=(N-1)/2; int any=0; long long totn=0; 
    for(g=1; g<=H && !any; g++){ if(N%g) continue; memset(inS,0,sizeof inS); memset(inD,0,sizeof inD); ns=0; nodes=0; leaves=0; found=0;
      if(dfs(1)) any=1; totn+=nodes; }
    printf("n=%d N=%d: %s  nodes=%lld",n,N,any?"EXISTS":"none",totn);
    if(any){ printf("  S="); for(int i=0;i<fns;i++) printf(" %d",FS[i]); }
    printf("\n"); fflush(stdout); }
  return 0; }
