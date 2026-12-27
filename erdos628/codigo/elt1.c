// Erdos-Lovasz Tihany splittings for circulant graphs (program 1, generator of certificates).
// For each connection set S (one per multiplier class) of Z_n: k=chi(G), w=omega(G).
// If w<k and k>=3: for every a with 2<=a<=b, a+b=k+1, output a vertex set A with chi(G[A])>=a and chi(G-A)>=b.
// Output line: n S k w  [a:maskA_hex ...]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
static int n; static u64 adj[64]; static u64 FULL;
static u64 rs=0x9E3779B97F4A7C15ULL; static inline u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
#define pc __builtin_popcountll
static long nodes;
// DSATUR decision: can G[U + already coloured] be completed with at most c classes
static long budget; static int aborted;
static int dsat(u64 U,u64 *cls,int used,int c){
  if(aborted)return 0; if(!U)return 1; nodes++; if(--budget<0){aborted=1;return 0;}
  int best=-1,bs=-1,bd=-1; u64 T=U;
  while(T){int v=__builtin_ctzll(T);T&=T-1; int s=0; for(int i=0;i<used;i++)if(adj[v]&cls[i])s++;
    if(s==c)return 0; // no colour available (all c classes used & blocked) 
    int d=pc(adj[v]&U); if(s>bs||(s==bs&&d>bd)){bs=s;bd=d;best=v;} }
  int v=best; u64 bit=1ULL<<v;
  for(int i=0;i<used;i++)if(!(adj[v]&cls[i])){cls[i]|=bit; if(dsat(U&~bit,cls,used,c)){cls[i]&=~bit;return 1;} cls[i]&=~bit;}
  if(used<c){cls[used]=bit; if(dsat(U&~bit,cls,used+1,c)){cls[used]=0;return 1;} cls[used]=0;}
  return 0;
}
static int wbest; static u64 wset; static u64 *cadj;
static void clq(u64 R,u64 P,int sz){ if(sz>wbest){wbest=sz;wset=R;} while(P){ if(sz+pc(P)<=wbest)return; int v=__builtin_ctzll(P); P&=~(1ULL<<v); clq(R|1ULL<<v,P&cadj[v],sz+1);} }
static u64 nadj[64];
static int omega(u64 M){wbest=0;wset=0;cadj=adj;clq(0,M,0);return wbest;}
static int alpha(u64 M){wbest=0;wset=0;cadj=nadj;clq(0,M,0);return wbest;}
static long pre1,pre2;
static long fallbacks;
static int misc(u64 M,int c);
static int misrec(u64 M,u64 I,u64 P,u64 X,int c){ // extend I by candidates P; X = excluded vertices that still need a neighbour in I
  if(!P){ if(X)return 0; return misc(M&~I,c-1); }
  // choose candidate with most neighbours in P (branch: v in I first)
  int bv=-1,bd=-1; u64 T=P; while(T){int v=__builtin_ctzll(T);T&=T-1;int d=pc(adj[v]&P); if(d>bd){bd=d;bv=v;}}
  u64 b=1ULL<<bv;
  if(misrec(M,I|b,P&~b&~adj[bv],X&~adj[bv],c))return 1;
  if(!(adj[bv]&P))return 0;
  return misrec(M,I,P&~b,X|b,c);
}
static int misc(u64 M,int c){
  if(!M)return 1; if(c<=0)return 0; if(pc(M)<=c)return 1;
  if(c*alpha(M)<pc(M))return 0;
  int bv=-1,bd=-1; u64 T=M; while(T){int v=__builtin_ctzll(T);T&=T-1;int d=pc(adj[v]&M); if(d>bd){bd=d;bv=v;}}
  u64 b=1ULL<<bv; return misrec(M,b,M&~b&~adj[bv],0,c);
}

static int colourable(u64 M,int c){ if(!M)return 1; if(c<=0)return 0; if(pc(M)<=c)return 1;
  if(c*alpha(M)<pc(M)){pre1++;return 0;} if(omega(M)>c){pre2++;return 0;}
  u64 cls[64]; memset(cls,0,sizeof cls); budget=200000; aborted=0; int r=dsat(M,cls,0,c); if(!aborted)return r;
  fallbacks++; return misc(M,c); }
static int chi(u64 M,int lb){ int c=lb; while(!colourable(M,c))c++; return c; }
static u64 randclique(int a){ // random clique of size a (greedy randomized), 0 if fail
  u64 P=FULL,R=0; int sz=0; while(sz<a&&P){ int k=rnd()%pc(P); u64 T=P; while(k--)T&=T-1; int v=__builtin_ctzll(T); R|=1ULL<<v; P&=adj[v]; sz++; } return sz==a?R:0; }
int main(int argc,char**argv){
  n=atoi(argv[1]); int h=n/2; FULL=(n==64)?~0ULL:((1ULL<<n)-1);
  int units[64],nu=0; for(int u=1;u<=h;u++)if(gcd(u,n)==1)units[nu++]=u;
  long tot=0,vac=0,nonvac=0,pairs=0,fail=0; int kmax=0;
  for(unsigned long S=1;S<(1ul<<h);S++){
    int canon=1; for(int i=0;i<nu&&canon;i++){int u=units[i]; unsigned long T=0; for(int d=1;d<=h;d++)if(S>>(d-1)&1){int x=(int)((long)d*u%n); if(x>n-x)x=n-x; T|=1ul<<(x-1);} if(T<S)canon=0;}
    if(!canon)continue; tot++;
    for(int i=0;i<n;i++){adj[i]=0;for(int j=0;j<n;j++){int d=i>j?i-j:j-i; if(d>n-d)d=n-d; if(i!=j&&(S>>(d-1)&1))adj[i]|=1ULL<<j;}}
    for(int i=0;i<n;i++)nadj[i]=FULL&~adj[i]&~(1ULL<<i);
    int w=omega(FULL); int k=chi(FULL,w);
    printf("%d %lu %d %d",n,S,k,w);
    if(w>=k||k<3){vac++;printf("\n");continue;}
    nonvac++; if(k>kmax)kmax=k;
    for(int a=2;2*a<=k+1;a++){ int b=k+1-a; u64 A=0; int ok=0;
      for(int tr=0;tr<200&&!ok;tr++){
        if(w>=a&&tr<60){ A=randclique(a); if(!A)continue; if(!colourable(FULL&~A,b-1))ok=1; }
        else { // shrink B while chi(B)>=b ; A=complement
          u64 B=FULL; int ord[64]; for(int i=0;i<n;i++)ord[i]=i; for(int i=n-1;i>0;i--){int j=rnd()%(i+1);int t=ord[i];ord[i]=ord[j];ord[j]=t;}
          for(int i=0;i<n;i++){u64 B2=B&~(1ULL<<ord[i]); if(!colourable(B2,b-1))B=B2;}
          A=FULL&~B; if(!colourable(A,a-1))ok=1; }
      }
      if(ok){pairs++;printf(" %d:%llx",a,A);} else {fail++;printf(" %d:FAIL",a);fprintf(stderr,"FAIL n=%d S=%lu k=%d w=%d a=%d\n",n,S,k,w,a);}
    }
    printf("\n");
  }
  fprintf(stderr,"n=%d classes=%ld vacuous=%ld nonvacuous=%ld pairs=%ld kmax=%d fail=%ld nodes=%ld fallbacks=%ld\n",n,tot,vac,nonvac,pairs,kmax,fail,nodes,fallbacks);
  return 0;
}
