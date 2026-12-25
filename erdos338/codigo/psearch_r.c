// psearch.c: exhaustive search over eventually periodic sets mod m:
// tail residues S (infinitely many elements each), one finite exceptional element
// in each residue of E (E disjoint from S).  ord = least h such that every residue
// is a sum of <=h residues from S u E (repetition, >=1 from S); rord = least t such
// that every residue is (sum of a>=1 residues of S, repetition) + (subset sum of E),
// with a+|D|<=t.  Reports configs with ord<=H maximizing rord.
// Usage: psearch m H emax smax
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int m,H,emax,smax,robust; static u64 FULL;
static inline u64 rot(u64 x,int a){ a%=m; if(!a) return x; return ((x<<a)|(x>>(m-a)))&FULL; }
static inline u64 sumset(u64 A,u64 B){ u64 o=0; while(B){ int i=__builtin_ctzll(B); B&=B-1; o|=rot(A,i);} return o; }
static int best=0; static long nbest=0;
static int S[64],ns; static int E[64],ne; static int dS[64];
static void eval(void){
  u64 Sm=0,Em=0; for(int i=0;i<ns;i++) Sm|=1ULL<<S[i]; for(int i=0;i<ne;i++) Em|=1ULL<<E[i];
  u64 U=Sm|Em, R=Sm, cov=Sm; int t=1; while(cov!=FULL && t<H){ R=sumset(R,U); cov|=R; t++; }
  if(cov!=FULL) return;
  int ordv=t;
  // restricted
  int rd[64]; for(int r=0;r<m;r++) rd[r]=1000;
  for(int mask=0;mask<(1<<ne);mask++){ int s=0,c=0; for(int i=0;i<ne;i++) if(mask>>i&1){ s+=E[i]; c++; } s%=m;
    for(int r=0;r<m;r++){ int x=r-s; if(x<0)x+=m; int v=dS[x]; if(v<1000 && c+v<rd[r]) rd[r]=c+v; } }
  int mx=0; for(int r=0;r<m;r++){ if(rd[r]>mx) mx=rd[r]; }
  if(mx>=1000) return;
  if(mx>best){ best=mx; nbest=0; }
  if(mx==best){ nbest++; if(nbest<=5){ printf("m=%d ord=%d rord=%d S={",m,ordv,mx); for(int i=0;i<ns;i++) printf("%d%s",S[i],i<ns-1?",":""); printf("} E={"); for(int i=0;i<ne;i++) printf("%d%s",E[i],i<ne-1?",":""); printf("}\n"); fflush(stdout);} }
}
static int inS[64];
static void recE(int start){
  if(ne>0) eval();
  if(ne==emax) return;
  for(int x=start;x<m;x++){ if(inS[x]) continue; E[ne++]=x; recE(x+1); ne--; }
}
static int gcd(int a,int b){ while(b){int t=a%b;a=b;b=t;} return a; }
static void doS(void){
  if(robust){ int g=m; for(int i=0;i<ns;i++){ int a=g,b=S[i]; while(b){int t=a%b;a=b;b=t;} g=a; } if(g!=1) return; }
  // compute dS
  u64 Sm=0; for(int i=0;i<ns;i++) Sm|=1ULL<<S[i];
  for(int r=0;r<m;r++) dS[r]=1000;
  u64 R=Sm; for(int a=1;a<=m+1;a++){ u64 x=R; while(x){ int i=__builtin_ctzll(x); x&=x-1; if(dS[i]==1000) dS[i]=a; } R=sumset(R,Sm); }
  memset(inS,0,sizeof inS); for(int i=0;i<ns;i++) inS[S[i]]=1;
  ne=0; recE(1);
}
// normalized S: canonical under multiplication by units: keep S if it is lexicographically minimal in its unit orbit
static int canonS(void){
  int a[64]; for(int i=0;i<ns;i++) a[i]=S[i];
  for(int u=1;u<m;u++){ if(gcd(u,m)!=1) continue; int b[64]; for(int i=0;i<ns;i++) b[i]=(S[i]*u)%m;
    // sort b
    for(int i=0;i<ns;i++) for(int j=i+1;j<ns;j++) if(b[j]<b[i]){int t=b[i];b[i]=b[j];b[j]=t;}
    for(int i=0;i<ns;i++){ if(b[i]<a[i]) return 0; if(b[i]>a[i]) break; } }
  return 1;
}
static void recS(int start){
  if(ns>0 && canonS()) doS();
  if(ns==smax) return;
  for(int x=start;x<m;x++){ S[ns++]=x; recS(x+1); ns--; }
}
int main(int argc,char**argv){ m=atoi(argv[1]); H=atoi(argv[2]); emax=atoi(argv[3]); smax=atoi(argv[4]); robust=argc>5?atoi(argv[5]):0; FULL=(m==64)?~0ULL:((1ULL<<m)-1);
  ns=0; recS(0); printf("DONE m=%d H=%d emax=%d smax=%d best=%d count=%ld\n",m,H,emax,smax,best,nbest); return 0; }
