// same as rfull_shift but prints non-representable n >= LO
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static u64 X; static int R;
static u64 *A; static size_t nA=0, capA=0;
static int *primes; static int np=0;
static void add(u64 v){ if(nA==capA){capA=capA?2*capA:1024; A=realloc(A,capA*sizeof(u64));} A[nA++]=v; }
static void dfs(int i, u64 v){ add(v);
  for(int j=i;j<np;j++){ u64 p=primes[j]; u64 w=v; int ok=1;
    for(int e=0;e<R;e++){ if(w > X/p){ok=0;break;} w*=p; }
    if(!ok) break; while(1){ dfs(j+1,w); if(w > X/p) break; w*=p; } } }
static int cmp(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  R=atoi(argv[1]); X=strtoull(argv[2],0,10); u64 LO=strtoull(argv[3],0,10);
  u64 lim=1; while(1){ u64 t=lim+1, w=1; int ok=1; for(int e=0;e<R;e++){ if(w > X/t){ok=0;break;} w*=t;} if(!ok)break; lim=t; }
  char *c=calloc(lim+2,1); primes=malloc(sizeof(int)*(lim+2));
  for(u64 i=2;i<=lim;i++){ if(!c[i]){primes[np++]=i; for(u64 j=i*i;j<=lim;j+=i)c[j]=1;} }
  dfs(0,1); qsort(A,nA,sizeof(u64),cmp);
  size_t W=(X>>6)+2; u64 *S=calloc(W,8), *T=calloc(W,8);
  S[0]|=1; for(size_t k=0;k<nA;k++) S[A[k]>>6] |= 1ULL<<(A[k]&63);
  for(int round=2; round<=R; round++){ memcpy(T,S,W*8);
    for(size_t k=0;k<nA;k++){ u64 a=A[k]; size_t ws=a>>6; int b=a&63;
      if(b==0){ for(size_t i=W-1;i>=ws;i--){ T[i]|=S[i-ws]; if(i==ws)break;} }
      else { for(size_t i=W-1;i>ws;i--) T[i] |= (S[i-ws]<<b)|(S[i-ws-1]>>(64-b)); T[ws] |= S[0]<<b; } }
    u64 *tmp=S;S=T;T=tmp; }
  for(u64 n=LO;n<=X;n++) if(!((S[n>>6]>>(n&63))&1)) printf("%llu\n",(unsigned long long)n);
  return 0;
}
