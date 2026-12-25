/* Method 2 for Erdos #428, R(H) (site report eq. 4.1), written separately from m1.c.
   Primality: deterministic Miller-Rabin (bases 2,3,5,7: exact below 3.215e9), no sieve.
   Outer loop over m = H..2H-1.  c[d] = #{p in [ceil(m/2), m-1] : p, p+d prime} for all
   d = 1..2H-m, kept up to date as the window slides (add p=m, drop p=m/2).
   At every m (mode "all") or only at m=H and m-1 prime (mode "cand"), scan d=1..2H-m for
   the largest c[d] (first d attaining it).  Strict improvement only, so the answer is the
   largest ratio, then smallest m, then smallest n.
   Also prints S = sum over all (m,d) of c[d], and the per-m maximum to a file if asked.
   usage: m2 H all|cand [perm_file] */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
typedef uint64_t u64; typedef uint32_t u32; typedef int32_t i32; typedef unsigned __int128 u128;
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static u64 mulmod(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 powmod(u64 a,u64 e,u64 m){ u64 r=1; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static int isprime_mr(u64 n){
  if(n<2) return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37};
  for(int i=0;i<12;i++){ if(n==sp[i]) return 1; if(n%sp[i]==0) return 0; }
  u64 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  static const u64 bs[]={2,3,5,7};
  for(int i=0;i<4;i++){ u64 x=powmod(bs[i],d,n); if(x==1||x==n-1) continue; int ok=0;
    for(int r=1;r<s;r++){ x=mulmod(x,x,n); if(x==n-1){ok=1;break;} } if(!ok) return 0; }
  return 1; }
int main(int argc,char**argv){ u64 H=strtoull(argv[1],0,10); int all = argc>2 && !strcmp(argv[2],"all");
  FILE *pf = argc>3? fopen(argv[3],"w"):0;
  if(H>1500000000ull){ fprintf(stderr,"H too large for MR bases\n"); return 1; }
  double t0=now(); u64 M=2*H;
  unsigned char *ip=calloc(M+2,1); for(u64 x=0;x<=M;x++) ip[x]=(unsigned char)isprime_mr(x);
  /* list of primes up to 2H and pi */
  u64 np=0; for(u64 x=0;x<=M;x++) np+=ip[x];
  u32 *P=malloc(np*sizeof(u32)); np=0; for(u64 x=0;x<=M;x++) if(ip[x]) P[np++]=(u32)x;
  u32 *pi=malloc((M+2)*sizeof(u32)); u32 c0=0; for(u64 x=0;x<=M;x++){ c0+=ip[x]; pi[x]=c0; }
  /* idx[x] = number of primes < x  (= index of first prime >= x) */
  i32 *c=calloc(H+2,sizeof(i32));
  /* initial window for m=H: p in [ceil(H/2), H-1]; d in 1..H */
  u64 lo0=(H+1)/2;
  for(u64 k = (lo0>=1? pi[lo0-1]:0); k<np && P[k]<=H-1; k++){ u64 p=P[k];
    for(u64 j=k+1; j<np && P[j]<=p+H; j++) c[P[j]-p]++; }
  u64 bnum=0,bden=1,bm=0,bn=0; int have=0; u128 S=0; u64 tot=0; for(u64 d=1;d<=H;d++) tot+=(u64)c[d];
  for(u64 m=H; m<=2*H-1; m++){ u64 D=2*H-m; /* d in 1..D */
    if(all){ u64 s=0; for(u64 d=1;d<=D;d++) s+=(u64)c[d]; if(s!=tot){ fprintf(stderr,"total mismatch at m=%llu\n",(unsigned long long)m); return 2; } }
    S+=tot;
    if(all || m==H || ip[m-1]){
      i32 mx=0; for(u64 d=1;d<=D;d++) if(c[d]>mx) mx=c[d];
      u64 den=pi[m/2];
      if(pf) fprintf(pf,"%llu %d %llu\n",(unsigned long long)m,mx,(unsigned long long)den);
      if(!have || (u128)(u64)mx*bden > (u128)bnum*den){ u64 d=1; while(c[d]!=mx) d++;
        bnum=(u64)mx; bden=den; bm=m; bn=m+d; have=1; }
    }
    /* slide window to m+1: add p=m if prime (d <= 2H-m-1), drop p=m/2 if m even and m/2 prime */
    if(m+1>2*H-1) break;
    u64 Dn=2*H-m-1;
    tot -= (u64)c[D];
    if(ip[m]){ u64 p=m; for(u64 j=pi[p]; j<np && P[j]<=p+Dn; j++){ c[P[j]-p]++; tot++; } }
    if(!(m&1) && ip[m/2]){ u64 p=m/2; for(u64 j=pi[p]; j<np && P[j]<=p+Dn; j++){ c[P[j]-p]--; tot--; } }
  }
  if(pf) fclose(pf);
  printf("H=%llu pi(2H)=%llu R=%llu/%llu=%.9f m=%llu n=%llu d=%llu S=%llu mode=%s t=%.2fs\n",(unsigned long long)H,(unsigned long long)np,
    (unsigned long long)bnum,(unsigned long long)bden,(double)bnum/bden,(unsigned long long)bm,(unsigned long long)bn,(unsigned long long)(bn-bm),(unsigned long long)S,all?"all":"cand",now()-t0);
  return 0; }
