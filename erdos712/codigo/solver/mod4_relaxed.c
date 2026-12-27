// mod2.c  (SOLVER, Claude Fable 5.2)  modular constructions of an (almost) D-regular NV-vertex graph without induced C5.
// A solution = sizes n_0>=...>=n_{h-1}>=1 (sum NV) + a twin-free host graph A on h vertices without induced C5 such that,
// with s_i = sum_{j~i} n_j and d_i = D - s_i, every part is "regular-feasible" except exactly one "special" part.
// usage: mod2 h [NV] [notwin=1]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int NV=27, D=13, h, NOTWIN=1; static int n[32]; static unsigned adj[32]; static int sdeg[32]; static int suf[33]; static int ps[32]; /* ps[k]: sum of n_j over decided neighbours j of k */
static unsigned long long nodes=0, sols=0, rowsdone=0; static long nparts=0; static int printed=0;
static int reg_ok(int nn,int d){ if(d<0||d>nn-1) return 0; if((nn*d)&1) return 0; return 1; }
static int alm_ok(int nn,int d){ if(d<0||d>nn-1) return 0; if(!((nn&1)&&(d&1))) return 0; return 1; }
static int status(int i,int s){ int d=D-s; if(reg_ok(n[i],d)) return 0; if(alm_ok(n[i],d)) return 1; if(n[i]==1&&(d==1||d==-1)) return 1; return -1; }
static inline int E(int x,int y){ return (adj[x]>>y)&1; }
static inline int isC5(int a,int b,int c,int d,int e){ unsigned S=1u<<a|1u<<b|1u<<c|1u<<d|1u<<e; return __builtin_popcount(adj[a]&S)==2&&__builtin_popcount(adj[b]&S)==2&&__builtin_popcount(adj[c]&S)==2&&__builtin_popcount(adj[d]&S)==2&&__builtin_popcount(adj[e]&S)==2; }
static void row(int i,int nsp);
static void fill(int i,int j,int s,int nsp){ nodes++;
  int hi = D + (n[i]==1 ? 1 : 0), lo = D+1-n[i] - (n[i]==1 ? 1 : 0);
  if(s>hi) return; if(s+suf[j]<lo) return;
  if(j==h){ int st=status(i,s); if(st<0) return; if(nsp+st>1) return;
    // symmetry (mod4): labelling with lex-max column string; for consecutive equal-size parts x-1,x (x-1>i) the vector
    // N(x-1) restricted to [0..i] must not be lex-smaller (index 0 most significant) than N(x) restricted to [0..i]
    for(int x=i+2;x<h;x++){ if(n[x]!=n[x-1]) continue; for(int k=0;k<=i;k++){ int a=(adj[x-1]>>k)&1, b=(adj[x]>>k)&1; if(a!=b){ if(a<b) return; break; } } }
    sdeg[i]=s;
    if(NOTWIN){ for(int k=0;k<i;k++){ unsigned m=~(1u<<i|1u<<k); if(((adj[i]^adj[k])&m&((1u<<h)-1))==0) return; } }
    // induced C5 with all pairs decided: i, three vertices below i, one arbitrary other vertex
    for(int x=0;x<i;x++)for(int y=x+1;y<i;y++)for(int z=y+1;z<i;z++){ for(int w=z+1;w<h;w++){ if(w==i) continue; if(isC5(x,y,z,i,w)) return; } }
    rowsdone++; row(i+1,nsp+st); return; }
  { int hij = D + (n[j]==1 ? 1 : 0), loj = D+1-n[j] - (n[j]==1 ? 1 : 0);
    // undecided potential neighbours of j after this decision: rows i+1..j-1 and columns j+1..h-1
    int pot=0; for(int k=i+1;k<h;k++) if(k!=j) pot+=n[k];
    adj[i]&=~(1u<<j); adj[j]&=~(1u<<i);
    if(ps[j]+pot>=loj) fill(i,j+1,s,nsp);
    if(ps[j]+n[i]<=hij){ adj[i]|=1u<<j; adj[j]|=1u<<i; ps[j]+=n[i]; fill(i,j+1,s+n[j],nsp); ps[j]-=n[i]; }
    adj[i]&=~(1u<<j); adj[j]&=~(1u<<i); } }
static void row(int i,int nsp){ if(i==h){ if(nsp!=1) return; sols++; if(printed<200){ printed++; printf("SOL h=%d parts:",h); for(int x=0;x<h;x++) printf(" (%d,%d)",n[x],D-sdeg[x]); printf(" | edges:"); for(int x=0;x<h;x++)for(int y=x+1;y<h;y++) if(E(x,y)) printf(" %d-%d",x,y); printf("\n"); fflush(stdout);} return; }
  int s=0; for(int j=0;j<i;j++) if(E(i,j)) s+=n[j]; fill(i,i+1,s,nsp); }
static void parts(int i,int left,int mx){ if(i==h){ if(left==0){ nparts++; for(int k=0;k<h;k++){adj[k]=0;ps[k]=0;} suf[h]=0; for(int k=h-1;k>=0;k--) suf[k]=suf[k+1]+n[k]; row(0,0);} return; } int rem=h-i; for(int v=(left<mx?left:mx); v>=1; v--){ if(v*rem<left) break; if(left-v<rem-1) continue; n[i]=v; parts(i+1,left-v,v); } }
int main(int argc,char**argv){ h=atoi(argv[1]); if(argc>2){NV=atoi(argv[2]); D=(NV-1)/2;} if(argc>3) NOTWIN=atoi(argv[3]); parts(0,NV,NV); printf("RESULT NV=%d D=%d h=%d notwin=%d partitions=%ld nodes=%llu rows=%llu solutions=%llu\n",NV,D,h,NOTWIN,nparts,nodes,rowsdone,sols); return 0; }
