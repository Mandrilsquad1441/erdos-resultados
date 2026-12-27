// Independent verifier (program 2) for Erdos-Lovasz Tihany certificates on circulant graphs.
// Input lines: n S k w [a:hexmask ...].  For each line it checks, with its own routines:
//   chi(G)=k  (G is k-colourable and not (k-1)-colourable),  omega(G)=w,
//   if w<k and k>=3: for EVERY a with 2<=a<=(k+1)/2 a set A is given with
//        G[A] not (a-1)-colourable  and  G-A not (k-a)-colourable   (so chi>=a and chi>=k+1-a);
//   finally: every nonempty connection set is multiplier-equivalent to a verified one.
// Colourability test: Lawler-type recursion on maximal independent sets containing the lowest vertex,
// with the bound c*alpha < |M|  (different from the DSATUR search of program 1).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n; static u64 nb[64], All;
static int cnt(u64 x){return __builtin_popcountll(x);}
static int low(u64 x){return __builtin_ctzll(x);}
// max independent set size in G[M]
static int abest;
static void mis(u64 M,int sz){ if(sz+cnt(M)<=abest)return; if(!M){abest=sz;return;}
  // pick vertex of max degree in M
  int bv=-1,bd=-1; u64 T=M; while(T){int v=low(T);T&=T-1;int d=cnt(nb[v]&M); if(d>bd){bd=d;bv=v;}}
  if(bd==0){ abest=sz+cnt(M); return; }
  mis(M&~nb[bv]&~(1ULL<<bv),sz+1); mis(M&~(1ULL<<bv),sz); }
static int alphaOf(u64 M){abest=0;mis(M,0);return abest;}
static int col(u64 M,int c); static long fuel; static int stopped;
// enumerate maximal independent sets of G[M] that contain I, candidates P, excluded X
static int enumI(u64 M,u64 I,u64 P,u64 X,int c){
  if(!P){ if(X)return 0; return col(M&~I,c-1); }
  // pivot-free simple branching: take lowest candidate v: either in I or not
  int v=low(P); u64 b=1ULL<<v;
  if(enumI(M,I|b,P&~b&~nb[v],X&~nb[v],c))return 1;
  // v not in I: then some neighbour of v must be in I eventually (maximality) -> keep v in X
  if(!(nb[v]&P))return 0; // v could never be dominated
  return enumI(M,I,P&~b,X|b,c);
}
static int col(u64 M,int c){
  if(stopped)return 0;
  if(!M)return 1; if(c==0)return 0; if(cnt(M)<=c)return 1;
  if(--fuel<0){stopped=1;return 0;}
  if(c*alphaOf(M)<cnt(M))return 0;
  int v=low(M); u64 b=1ULL<<v;
  return enumI(M,b,M&~b&~nb[v],0,c);
}
// second engine (used only when the first runs out of fuel): plain vertex colouring by backtracking,
// always colouring an uncoloured vertex with the fewest admissible classes (ties: lowest index).
static int seq(u64 U,u64 *K,int used,int c){
  if(!U)return 1; int bv=-1,bf=99; u64 T=U;
  while(T){int v=low(T);T&=T-1; int f=0; for(int i=0;i<used;i++)if(!(nb[v]&K[i]))f++; if(used<c)f++; if(f==0)return 0; if(f<bf){bf=f;bv=v;} }
  u64 b=1ULL<<bv;
  for(int i=0;i<used;i++)if(!(nb[bv]&K[i])){K[i]|=b; int r=seq(U&~b,K,used,c); K[i]&=~b; if(r)return 1;}
  if(used<c){K[used]=b; int r=seq(U&~b,K,used+1,c); K[used]=0; if(r)return 1;}
  return 0; }
static long nfall;
static int colourable(u64 M,int c){ fuel=20000; stopped=0; int r=col(M,c); if(!stopped)return r; nfall++; u64 K[64]; memset(K,0,sizeof K); return seq(M,K,0,c); }
static int wb; static void cl(u64 P,int sz){ if(sz>wb)wb=sz; while(P){ if(sz+cnt(P)<=wb)return; int v=low(P); P&=~(1ULL<<v); cl(P&nb[v],sz+1);} }
static int g(int a,int b){return b?g(b,a%b):a;}
int main(int argc,char**argv){
  n=atoi(argv[1]); int h=n/2; All=(1ULL<<n)-1; char *line=malloc(1<<16); unsigned char *seen=calloc((size_t)1<<h,1);
  long nl=0,vac=0,nonvac=0,pairs=0; int kmax=0; long hist[64]; memset(hist,0,sizeof hist);
  while(fgets(line,1<<16,stdin)){ char *p=line; int nn=strtol(p,&p,10); unsigned long S=strtoul(p,&p,10); int k=strtol(p,&p,10); int w=strtol(p,&p,10);
    if(nn!=n||S==0||S>=(1ul<<h)){fprintf(stderr,"bad line\n");return 2;}
    for(int i=0;i<n;i++){nb[i]=0;for(int j=0;j<n;j++)if(i!=j){int d=(i-j+n)%n; if(d>n-d)d=n-d; if((S>>(d-1))&1)nb[i]|=1ULL<<j;}}
    wb=0; cl(All,0); if(wb!=w){fprintf(stderr,"REJECT omega n=%d S=%lu\n",n,S);return 3;}
    if(!colourable(All,k)||colourable(All,k-1)){fprintf(stderr,"REJECT chi n=%d S=%lu\n",n,S);return 4;}
    if(w>k){fprintf(stderr,"REJECT w>k\n");return 4;}
    if(w==k||k<3){ vac++; }
    else { nonvac++; if(k>kmax)kmax=k; hist[k]++;
      for(int a=2;2*a<=k+1;a++){ while(*p==' ')p++; int aa=strtol(p,&p,10); if(aa!=a||*p!=':'){fprintf(stderr,"REJECT missing pair a=%d n=%d S=%lu\n",a,n,S);return 5;} p++;
        u64 A=strtoull(p,&p,16); if(A&~All){fprintf(stderr,"REJECT mask\n");return 5;}
        if(colourable(A,a-1)){fprintf(stderr,"REJECT chi(A)<a n=%d S=%lu a=%d\n",n,S,a);return 6;}
        if(colourable(All&~A,k-a)){fprintf(stderr,"REJECT chi(G-A)<b n=%d S=%lu a=%d\n",n,S,a);return 7;}
        pairs++; } }
    seen[S]=1; nl++; }
  int un[64],nu=0; for(int u=1;u<n;u++)if(g(u,n)==1)un[nu++]=u; unsigned long miss=0;
  for(unsigned long S=1;S<(1ul<<h);S++){ int ok=seen[S]; for(int i=0;i<nu&&!ok;i++){unsigned long T=0; for(int d=1;d<=h;d++)if((S>>(d-1))&1){int x=(d*un[i])%n; if(x>n-x)x=n-x; T|=1ul<<(x-1);} if(seen[T])ok=1;} if(!ok)miss++; }
  if(miss){fprintf(stderr,"REJECT coverage n=%d missing %lu\n",n,miss);return 8;}
  printf("n=%d VERIFIED: %ld classes cover all %lu connection sets; vacuous (omega=chi or chi<=2): %ld; with omega<chi, chi>=3: %ld; pairs (a,b) certified: %ld; max chi: %d; by chi:",n,nl,(1ul<<h)-1,vac,nonvac,pairs,kmax);
  for(int k=3;k<64;k++)if(hist[k])printf(" %d:%ld",k,hist[k]); printf(" [second-engine calls: %ld]\n",nfall); return 0; }
