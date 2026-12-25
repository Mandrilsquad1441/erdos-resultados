// Program 1 (exploratory/main): S_r(X) = #{1<=n<=X : n is a sum of at most r r-full numbers}
// r-full: p | n => p^r | n ; 1 is r-full ; "at most r" means summands from A u {0}.
// Method: generate r-full numbers by DFS over prime factorisations; sumset by r-1 rounds of word shift-OR.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static u64 X; static int R;
static u64 *A; static size_t nA=0, capA=0;
static int *primes; static int np=0;
static void add(u64 v){ if(nA==capA){capA=capA?2*capA:1024; A=realloc(A,capA*sizeof(u64));} A[nA++]=v; }
static void dfs(int i, u64 v){ // v is r-full using primes < primes[i]
  add(v);
  for(int j=i;j<np;j++){
    u64 p=primes[j];
    // p^R * v <= X ?
    u64 w=v; int ok=1;
    for(int e=0;e<R;e++){ if(w > X/p){ok=0;break;} w*=p; }
    if(!ok) break; // larger primes also fail
    while(1){ dfs(j+1,w); if(w > X/p) break; w*=p; }
  }
}
static int cmp(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  R=atoi(argv[1]); X=strtoull(argv[2],0,10);
  // primes up to X^(1/R)
  u64 lim=1; while(1){ u64 t=lim+1, w=1; int ok=1; for(int e=0;e<R;e++){ if(w > X/t){ok=0;break;} w*=t;} if(!ok)break; lim=t; }
  char *c=calloc(lim+2,1); primes=malloc(sizeof(int)*(lim+2));
  for(u64 i=2;i<=lim;i++){ if(!c[i]){primes[np++]=i; for(u64 j=i*i;j<=lim;j+=i)c[j]=1;} }
  dfs(0,1); qsort(A,nA,sizeof(u64),cmp);
  fprintf(stderr,"r=%d X=%llu r-full count (incl 1) = %zu\n",R,(unsigned long long)X,nA);
  size_t W=(X>>6)+2; u64 *S=calloc(W,8), *T=calloc(W,8);
  S[0]|=1; // 0
  for(size_t k=0;k<nA;k++) S[A[k]>>6] |= 1ULL<<(A[k]&63); // sums of at most 1
  for(int round=2; round<=R; round++){
    memcpy(T,S,W*8);
    for(size_t k=0;k<nA;k++){ u64 a=A[k]; size_t ws=a>>6; int b=a&63;
      if(b==0){ for(size_t i=W-1;i>=ws;i--){ T[i]|=S[i-ws]; if(i==ws)break;} }
      else { for(size_t i=W-1;i>ws;i--) T[i] |= (S[i-ws]<<b)|(S[i-ws-1]>>(64-b)); T[ws] |= S[0]<<b; }
    }
    u64 *tmp=S;S=T;T=tmp;
  }
  // count, checkpoints at powers of 10 and largest non-representable
  u64 cnt=0, next=10, lastmiss=0; u64 nmiss=0;
  for(u64 n=1;n<=X;n++){
    if((S[n>>6]>>(n&63))&1) cnt++; else {nmiss++; lastmiss=n;}
    if(n==next || n==X){ printf("r=%d N=%llu S=%llu miss=%llu lastmiss<=N=%llu\n",R,(unsigned long long)n,(unsigned long long)cnt,(unsigned long long)nmiss,(unsigned long long)lastmiss); if(n==next) next*=10; }
  }
  return 0;
}
