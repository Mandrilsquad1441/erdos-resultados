// dfs_omega.c -- Program D1 (dense part, method 1: enumeration).
// Enumerates S = { m <= Y : omega(m) >= k+1 } by depth-first search over
// prime factorisations, sorts it, and lists every k-bad start n with
// n + P_k - 1 <= Y, where n is k-bad iff omega(x) <= k for all x in [n, n+P_k).
// Usage: ./dfs_omega k Y [listfile]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u64 Y; static int K1;
static u64 *pr; static int npr;
static u64 *S; static size_t nS = 0, capS = 0;

static void push(u64 v){ if(nS==capS){capS=capS?2*capS:1<<20; S=realloc(S,capS*sizeof(u64)); if(!S){fprintf(stderr,"oom\n");exit(1);} } S[nS++]=v; }

// v: current value, c: number of distinct primes used, idx: next prime index allowed
static void dfs(int idx, u64 v, int c){
  int need_after = K1 - c - 1; if(need_after < 0) need_after = 0;
  for(int j = idx; j < npr; j++){
    u64 p = pr[j];
    // necessary: v * p^(1+need_after) <= Y
    u128 t = v; int ok = 1;
    for(int r = 0; r <= need_after; r++){ t *= p; if(t > Y){ ok = 0; break; } }
    if(!ok) break;
    u128 w = (u128)v * p;
    while(w <= Y){
      if(c + 1 >= K1) push((u64)w);
      dfs(j + 1, (u64)w, c + 1);
      w *= p;
    }
  }
}
static int cmp(const void*a,const void*b){ u64 x=*(const u64*)a,y=*(const u64*)b; return x<y?-1:x>y; }

int main(int argc, char**argv){
  if(argc < 3){ fprintf(stderr,"usage: k Y [listfile]\n"); return 1; }
  int k = atoi(argv[1]); Y = strtoull(argv[2],0,10); K1 = k + 1;
  // primes: need up to Y / P_k ; get first k primes too
  // simple sieve up to max(100, Y/P_k)
  u64 P = 1; { int cnt=0; for(u64 q=2; cnt<k; q++){ int isp=1; for(u64 d=2; d*d<=q; d++) if(q%d==0){isp=0;break;} if(isp){P*=q;cnt++;} } }
  u64 lim = Y / P + 2; if(lim < 100) lim = 100;
  char *cmp_ = calloc(lim+1,1); npr=0; pr = malloc(sizeof(u64)*(lim/2+10));
  for(u64 i=2;i<=lim;i++){ if(!cmp_[i]){ pr[npr++]=i; for(u64 j=i*i;j<=lim;j+=i) cmp_[j]=1; } }
  free(cmp_);
  dfs(0, 1, 0);
  qsort(S, nS, sizeof(u64), cmp);
  // de-dup check (should be none)
  size_t dup=0; for(size_t i=1;i<nS;i++) if(S[i]==S[i-1]) dup++;
  // FNV-1a hash of sorted list (as decimal lines)
  u64 h = 1469598103934665603ULL; char buf[32];
  for(size_t i=0;i<nS;i++){ int L=sprintf(buf,"%llu\n",S[i]); for(int t=0;t<L;t++){ h^=(unsigned char)buf[t]; h*=1099511628211ULL; } }
  printf("k=%d P_k=%llu Y=%llu |S|=%zu dup=%zu fnv=%016llx first=%llu last=%llu\n", k, P, Y, nS, dup, h, nS?S[0]:0, nS?S[nS-1]:0);
  if(argc>3){ FILE*f=fopen(argv[3],"w"); for(size_t i=0;i<nS;i++) fprintf(f,"%llu\n",S[i]); fclose(f); }
  // bad starts
  u64 total=0, lastbad=0; size_t nint=0; u64 prev=0;
  for(size_t i=0;i<=nS;i++){
    u64 b = (i<nS)? S[i] : Y+1;
    if(b >= P && b - P >= prev + 1){ u64 lo=prev+1, hi=b-P; total += hi-lo+1; lastbad=hi; nint++;
      printf("BAD %llu %llu\n", lo, hi); }
    prev = b;
  }
  printf("SUMMARY k=%d Y=%llu bad_starts=%llu intervals=%zu last_bad=%llu\n", k, Y, total, nint, lastbad);
  return 0;
}
