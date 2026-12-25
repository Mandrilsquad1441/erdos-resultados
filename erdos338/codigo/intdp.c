// intdp.c: integer-level check of an eventually periodic set, no residue reasoning.
// A = E u {m*q+s : q>=1, s in S}.  g(n) = least number of elements of A with sum n
// (repetition allowed); r(n) = least number of DISTINCT elements with sum n (0/1 knapsack).
// Prints max g, max r on [N0,N], last n<=N with g(n) > max g resp. r(n) > max r,
// the residues attaining max r, and whether g and r are periodic mod m on [N0,N].
// Usage: intdp m S(comma) E(comma) N N0 [p]   (p: also print g,r per residue for the last period)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int parse(const char*s,int*o){int n=0; char*b=strdup(s),*t=strtok(b,","); while(t){o[n++]=atoi(t); t=strtok(0,",");} free(b); return n;}
int main(int argc,char**argv){
  int m=atoi(argv[1]); int S[64],E[64]; int ns=parse(argv[2],S), ne=parse(argv[3],E); long N=atol(argv[4]), N0=atol(argv[5]);
  long *A=malloc(sizeof(long)*(N+ne+8)); long na=0; char*in=calloc(N+1,1);
  for(int i=0;i<ne;i++) if(E[i]<=N && !in[E[i]]){in[E[i]]=1;}
  for(long q=1;m*q<=N+m;q++) for(int i=0;i<ns;i++){ long v=m*q+S[i]; if(v<=N) in[v]=1; }
  for(long v=1;v<=N;v++) if(in[v]) A[na++]=v;
  const int INF=1<<29; int*g=malloc(sizeof(int)*(N+1)),*r=malloc(sizeof(int)*(N+1));
  for(long n=0;n<=N;n++){g[n]=INF;r[n]=INF;} g[0]=0; r[0]=0;
  for(long n=1;n<=N;n++){ int b=INF; for(long i=0;i<na && A[i]<=n;i++){ int v=g[n-A[i]]; if(v<b) b=v; } g[n]= b<INF? b+1: INF; }
  for(long i=0;i<na;i++){ long a=A[i]; for(long n=N;n>=a;n--){ int v=r[n-a]+1; if(v<r[n]) r[n]=v; } }
  int G=0,R=0; for(long n=N0;n<=N;n++){ if(g[n]>G) G=g[n]; if(r[n]>R) R=r[n]; }
  long lg=0,lr=0; for(long n=1;n<=N;n++){ if(g[n]>G) lg=n; if(r[n]>R) lr=n; }
  int per=1; for(long n=N0+m;n<=N;n++) if(g[n]!=g[n-m]||r[n]!=r[n-m]) {per=0;break;}
  printf("m=%d |A cap [1,N]|=%ld n in [%ld,%ld]: max ordinary=%d max restricted=%d; last n with ordinary>%d: %ld; last n with restricted>%d: %ld; periodic=%d; residues with restricted=%d:",m,na,N0,N,G,R,G,lg,R,lr,per,R);
  for(int k=0;k<m;k++){ long n=N0+((k-N0%m)+m)%m; if(n<=N && r[n]==R) printf(" %d",k);} printf("\n");
  if(argc>6) for(long n=N-m+1;n<=N;n++) printf("RES %ld %d %d\n",n%m,g[n],r[n]);
  return 0; }
