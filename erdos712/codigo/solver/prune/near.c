// near.c (SOLVER): modular graphs on 27 vertices, C5-free quotient, REGULAR parts (n_i,d_i) for which a C5-free regular
// graph exists, vertex degree s_i + d_i = 13 + delta_i, with sum n_i*delta_i^2 <= BUDGET (mono triples = 643.5 + half that sum).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int NV=27, D=13, h, BUDGET=7; static int n[32], dd[32]; static unsigned adj[32]; static int sdeg[32]; static int suf[33]; static int ps[32];
static unsigned long long sols=0; 
static int reg_ok(int nn,int d){ if(d<0||d>nn-1) return 0; if((nn*d)&1) return 0; if(nn%2==0) return 1; int m=(nn-1)/2; if(d!=m) return 1; if(m%4==0) return 1; if(m%4==2&&m>=10) return 1; return 0; }
static inline int E(int x,int y){ return (adj[x]>>y)&1; }
static inline int isC5(int a,int b,int c,int d,int e){ unsigned S=1u<<a|1u<<b|1u<<c|1u<<d|1u<<e; return __builtin_popcount(adj[a]&S)==2&&__builtin_popcount(adj[b]&S)==2&&__builtin_popcount(adj[c]&S)==2&&__builtin_popcount(adj[d]&S)==2&&__builtin_popcount(adj[e]&S)==2; }
static void row(int i,int cost);
static void fill(int i,int j,int s,int cost){
  int hi=D+2, lo=D-2-(n[i]-1); if(s>hi) return; if(s+suf[j]<lo) return;
  if(j==h){ if(i>0&&n[i]==n[i-1]&&s>sdeg[i-1]) return; sdeg[i]=s;
    for(int x=0;x<i;x++)for(int y=x+1;y<i;y++)for(int z=y+1;z<i;z++){ for(int w=z+1;w<h;w++){ if(w==i) continue; if(isC5(x,y,z,i,w)) return; } }
    for(int dl=-2;dl<=2;dl++){ int d=D+dl-s; if(!reg_ok(n[i],d)) continue; int c=cost+n[i]*dl*dl; if(c>BUDGET) continue; dd[i]=d; row(i+1,c); }
    return; }
  { int hij=D+2, loj=D-2-(n[j]-1); int pot=0; for(int k=i+1;k<h;k++) if(k!=j) pot+=n[k];
    adj[i]&=~(1u<<j); adj[j]&=~(1u<<i);
    if(ps[j]+pot>=loj) fill(i,j+1,s,cost);
    if(ps[j]+n[i]<=hij){ adj[i]|=1u<<j; adj[j]|=1u<<i; ps[j]+=n[i]; fill(i,j+1,s+n[j],cost); ps[j]-=n[i]; }
    adj[i]&=~(1u<<j); adj[j]&=~(1u<<i); } }
static void row(int i,int cost){ if(i==h){ sols++; printf("CAND %d %d",cost,h); for(int x=0;x<h;x++) printf(" %d %d",n[x],dd[x]); printf(" E"); for(int x=0;x<h;x++)for(int y=x+1;y<h;y++) if(E(x,y)) printf(" %d %d",x,y); printf("\n"); return; }
  int s=0; for(int j=0;j<i;j++) if(E(i,j)) s+=n[j]; fill(i,i+1,s,cost); }
static void parts(int i,int left,int mx){ if(i==h){ if(left==0){ for(int k=0;k<h;k++){adj[k]=0;ps[k]=0;} suf[h]=0; for(int k=h-1;k>=0;k--) suf[k]=suf[k+1]+n[k]; row(0,0);} return; } int rem=h-i; for(int v=(left<mx?left:mx); v>=1; v--){ if(v*rem<left) break; if(left-v<rem-1) continue; n[i]=v; parts(i+1,left-v,v); } }
int main(int argc,char**argv){ h=atoi(argv[1]); if(argc>2) BUDGET=atoi(argv[2]); if(argc>3){NV=atoi(argv[3]); D=(NV-1)/2;} parts(0,NV,NV); fprintf(stderr,"h=%d budget=%d candidates=%llu\n",h,BUDGET,sols); return 0; }
