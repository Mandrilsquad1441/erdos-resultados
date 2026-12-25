// kern_omega.c -- Program D3 (dense part, method 3: kernel enumeration).
// Every m with omega(m) >= k+1 is a multiple of a squarefree number s with exactly
// k+1 prime factors (e.g. the product of any k+1 of its primes).  We enumerate all such
// kernels s <= Y (choosing k+1 distinct primes), all multiples s*t <= Y, then sort and
// remove duplicates.  Different algorithm from dfs_omega.c (no prime-power recursion).
// Then prints |S|, the FNV hash and the k-bad intervals exactly as dfs_omega.c does.
// Usage: ./kern_omega k Y
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long u64;
static u64 Y; static int K1; static u64*pr; static int npr; static u64*S; static size_t nS=0,cap=0;
static void add(u64 v){ if(nS==cap){cap=cap?cap*2:1<<20; S=realloc(S,cap*8);} S[nS++]=v; }
static void kern(int idx,u64 s,int c){
  if(c==K1){ for(u64 m=s;m<=Y;m+=s) add(m); return; }
  for(int j=idx;j<npr;j++){
    // remaining K1-c primes, all >= pr[j]: need s*pr[j]*...*pr[j+K1-c-1] <= Y
    unsigned __int128 t=s; int ok=1; for(int r=0;r<K1-c;r++){ if(j+r>=npr){ok=0;break;} t*=pr[j+r]; if(t>Y){ok=0;break;} }
    if(!ok) break;
    kern(j+1,s*pr[j],c+1);
  }
}
static int cmp(const void*a,const void*b){u64 x=*(const u64*)a,y=*(const u64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  int k=atoi(argv[1]); Y=strtoull(argv[2],0,10); K1=k+1;
  // largest prime factor of an element of S is <= Y / (product of the k smallest primes)
  u64 P0=1; { int cnt=0; for(u64 q=2;cnt<k;q++){ int ip=1; for(u64 d=2;d*d<=q;d++) if(q%d==0){ip=0;break;} if(ip){P0*=q;cnt++;} } }
  u64 lim=Y/P0+100;
  char*c=calloc(lim+1,1); pr=malloc(sizeof(u64)*(lim/2+100)); npr=0;
  for(u64 i=2;i<=lim;i++){ if(!c[i]){ pr[npr++]=i; if(i<=lim/i) for(u64 j=i*i;j<=lim;j+=i) c[j]=1; } }
  free(c);
  u64 P=1; for(int i=0;i<k;i++) P*=pr[i];
  kern(0,1,0);
  qsort(S,nS,8,cmp); size_t w=0; for(size_t i=0;i<nS;i++) if(w==0||S[i]!=S[w-1]) S[w++]=S[i]; nS=w;
  u64 h=1469598103934665603ULL; char buf[32];
  for(size_t i=0;i<nS;i++){ int L=sprintf(buf,"%llu\n",S[i]); for(int t=0;t<L;t++){h^=(unsigned char)buf[t]; h*=1099511628211ULL;} }
  printf("k=%d P_k=%llu Y=%llu |S|=%zu fnv=%016llx first=%llu last=%llu\n",k,P,Y,nS,h,nS?S[0]:0,nS?S[nS-1]:0);
  u64 total=0,lastbad=0,prev=0; size_t nint=0;
  for(size_t i=0;i<=nS;i++){ u64 b=(i<nS)?S[i]:Y+1; if(b>=P && b-P>=prev+1){ u64 lo=prev+1,hi=b-P; total+=hi-lo+1; lastbad=hi; nint++; printf("BAD %llu %llu\n",lo,hi);} prev=b; }
  printf("SUMMARY k=%d Y=%llu bad_starts=%llu intervals=%zu last_bad=%llu\n",k,Y,total,nint,lastbad);
  return 0;
}
