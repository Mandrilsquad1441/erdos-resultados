// Program A for Erdos #940 tails.
// Computes E_r(X) = { 1 <= n <= X : n is NOT a sum of at most r r-full numbers } for r = 5 or 6.
// r-full: p | n => p^r | n; 1 is r-full; 0 allowed as summand (= "at most r").
// Decomposition: S_r = S_4 + T, S_4 = S_2 + S_2, where S_2 = A0 + A0 (A0 = {0} u r-full),
// T = A0 (r=5) or T = S_2 (r=6).  S_4 is built window by window as a bitmap on [L-B, L+W);
// n in window is covered if n - t in S_4 for some t in T with t <= B (word-parallel early exit);
// remaining candidates are checked against every t in T with t > B, with membership of
// m = n - t in S_4 decided by a hash table of S_2 (m in S_4 iff m - s in S_2 for some s in S_2).
// Usage: e940a r X [log2W log2B [log2Y [L0]]]  -> exceptions (one per line) to stdout, summary to stderr.
//   Defaults W = B = 2^30, Y = min(X, 2^31) (S_4 is also kept as a bitmap on [0, Y] for fast membership);
//   L0 (a multiple of W) starts the scan at n = L0 instead of 0.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static u64 X; static int R;
static u64 *A; static size_t nA=0, capA=0;
static u64 *P; static size_t nP=0;
static void add(u64 v){ if(nA==capA){capA=capA?2*capA:1024; A=realloc(A,capA*sizeof(u64));} A[nA++]=v; }
static void dfs(size_t i, u64 v){ add(v);
  for(size_t j=i;j<nP;j++){ u64 p=P[j]; u64 w=v; int ok=1;
    for(int e=0;e<R;e++){ if(w > X/p){ok=0;break;} w*=p; }
    if(!ok) break; while(1){ dfs(j+1,w); if(w > X/p) break; w*=p; } } }
static int cmp(const void*a,const void*b){u64 x=*(const u64*)a,y=*(const u64*)b;return x<y?-1:x>y;}
static size_t uniq(u64*v,size_t n){ if(!n)return 0; qsort(v,n,8,cmp); size_t k=1; for(size_t i=1;i<n;i++) if(v[i]!=v[k-1]) v[k++]=v[i]; return k; }
// hash set of S2
static u64 *H; static u64 Hmask;
static void hins(u64 v){ u64 h=(v*0x9E3779B97F4A7C15ULL)&Hmask; while(H[h]!=~0ULL){ if(H[h]==v) return; h=(h+1)&Hmask;} H[h]=v; }
static int hhas(u64 v){ u64 h=(v*0x9E3779B97F4A7C15ULL)&Hmask; while(H[h]!=~0ULL){ if(H[h]==v) return 1; h=(h+1)&Hmask;} return 0; }
static u64 *S2; static size_t nS2;
static u64 *G; static u64 Y; // bitmap of S4 on [0,Y]
static int inS4(u64 m){ // m = s + s' with s <= s', s,s' in S2
  if(m<=Y) return (G[m>>6]>>(m&63))&1;
  for(size_t i=0;i<nS2 && S2[i]<=m-S2[i] ;i++){ if(hhas(m-S2[i])) return 1; }
  return 0;
}
static size_t lbound(const u64*v,size_t n,u64 x){ size_t lo=0,hi=n; while(lo<hi){size_t m=(lo+hi)/2; if(v[m]<x) lo=m+1; else hi=m;} return lo; }
int main(int argc,char**argv){
  R=atoi(argv[1]); X=strtoull(argv[2],0,10);
  u64 W=1ULL<<30, B=1ULL<<30; if(argc>3){W=1ULL<<atoi(argv[3]); B=1ULL<<atoi(argv[4]);}
  u64 lim=1; while(1){ u64 t=lim+1, w=1; int ok=1; for(int e=0;e<R;e++){ if(w > X/t){ok=0;break;} w*=t;} if(!ok)break; lim=t; }
  char *c=calloc(lim+2,1); P=malloc(8*(lim+2));
  for(u64 i=2;i<=lim;i++){ if(!c[i]){P[nP++]=i; for(u64 j=i*i;j<=lim;j+=i)c[j]=1;} }
  dfs(0,1); nA=uniq(A,nA);
  u64 *A0=malloc(8*(nA+1)); A0[0]=0; memcpy(A0+1,A,8*nA); size_t nA0=nA+1;
  fprintf(stderr,"r=%d X=%llu #r-full(incl 1)=%zu\n",R,(unsigned long long)X,nA);
  // S2
  S2=malloc(8*(nA0*(nA0+1)/2+1)); nS2=0;
  for(size_t i=0;i<nA0;i++) for(size_t j=i;j<nA0;j++){ u64 s=A0[i]+A0[j]; if(s<=X) S2[nS2++]=s; }
  nS2=uniq(S2,nS2);
  fprintf(stderr,"#S2=%zu\n",nS2);
  u64 hs=1; while(hs<4*nS2) hs<<=1; H=malloc(8*hs); memset(H,0xff,8*hs); Hmask=hs-1;
  for(size_t i=0;i<nS2;i++) hins(S2[i]);
  Y = X < (1ULL<<31) ? X : (1ULL<<31); if(argc>5) Y=1ULL<<atoi(argv[5]); G=calloc(Y/64+2,8);
  for(size_t i=0;i<nS2;i++){ u64 s=S2[i]; if(2*s>Y) break; for(size_t j=i;j<nS2;j++){ u64 v=s+S2[j]; if(v>Y) break; G[v>>6]|=1ULL<<(v&63);} }
  u64 *T; size_t nT;
  if(R==5){ T=A0; nT=nA0; } else if(R==6){ T=S2; nT=nS2; } else { fprintf(stderr,"r must be 5 or 6\n"); return 1; }
  size_t nTsmall=lbound(T,nT,B+1); // t <= B
  // window bitmap
  u64 nbits=W+B+128; u64 *bm=malloc((nbits/64+2)*8);
  u64 total=0; u64 nextck=10; u64 lastexc=0; u64 cand_total=0;
  u64 L0=0; if(argc>6) L0=strtoull(argv[6],0,10); if(L0%W){fprintf(stderr,"start must be a multiple of W\n");return 1;}
  if(L0) while(nextck<=L0) nextck*=10;
  for(u64 L=L0; L<=X; L+=W){
    u64 lo = (L>=B)? L-B : 0; u64 hi = L+W-1; if(hi>X) hi=X;
    memset(bm,0,(nbits/64+2)*8);
    // mark S4 = S2+S2 on [lo,hi]
    for(size_t i=0;i<nS2;i++){ u64 s=S2[i]; if(2*s>hi) break;
      u64 need = (lo> s)? lo-s : 0; if(need<s) need=s;
      size_t j=lbound(S2,nS2,need);
      for(;j<nS2;j++){ u64 v=s+S2[j]; if(v>hi) break; u64 o=v-lo; bm[o>>6]|=1ULL<<(o&63); } }
    u64 nlo = (L==0)?1:L;
    for(u64 n=nlo;n<=hi;n++){
      // quick scalar early exit with small t; window offsets
      int cov=0;
      for(size_t k=0;k<nTsmall;k++){ u64 t=T[k]; if(t>n) break; u64 m=n-t; if(m<lo) break; u64 o=m-lo; if((bm[o>>6]>>(o&63))&1){cov=1;break;} }
      if(!cov){
        cand_total++;
        for(size_t k=0;k<nT && !cov;k++){ u64 t=T[k]; if(t>n) break; u64 m=n-t; if(m>=lo && t<=B) continue; // already tested
          if(inS4(m)) cov=1; }
        if(!cov){ total++; lastexc=n; printf("%llu\n",(unsigned long long)n); }
      }
      while(n==nextck){ fprintf(stderr,"N=%llu exceptions=%llu last=%llu\n",(unsigned long long)n,(unsigned long long)total,(unsigned long long)lastexc); nextck*=10; }
    }
    fprintf(stderr,"window L=%llu done: exceptions so far %llu last %llu candidates %llu\n",(unsigned long long)L,(unsigned long long)total,(unsigned long long)lastexc,(unsigned long long)cand_total);
  }
  fprintf(stderr,"FINAL r=%d X=%llu exceptions=%llu last=%llu\n",R,(unsigned long long)X,(unsigned long long)total,(unsigned long long)lastexc);
  return 0;
}
