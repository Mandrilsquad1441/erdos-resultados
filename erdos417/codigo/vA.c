/* Method A: V'(x)=#{phi(m): m<=x} and V(x)=#{phi(m)<=x} by a parallel segmented sieve.
   phi via ph=n, ph-=ph/p for each prime p|n (p<=sqrt), then the one large prime factor.
   Values <= X are marked in a shared bitmap with atomic OR.
   usage: vA X N threads   (sieve n=1..N; V'(g) reported for grid g<=min(X,N);
                            V(g) reported only when N >= floor(g*R(g)) [capture lemma]) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 X, N; static int T; static u64 *bm; static u64 nw;
static u64 *pr; static size_t np;
static volatile u64 next_seg, phase_hi, phase_lo;
#define S (1u<<20)
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static void seg(u64 lo,u64 hi,u64*ph,u64*rem){ /* n in [lo,hi) */
  u64 len=hi-lo;
  for(u64 i=0;i<len;i++){ph[i]=lo+i;rem[i]=lo+i;}
  for(size_t j=0;j<np;j++){u64 p=pr[j]; if(p*p>=hi) { if(p*p>hi-1) break; }
    u64 m=(lo+p-1)/p*p;
    for(;m<hi;m+=p){u64 i=m-lo; ph[i]-=ph[i]/p; u64 r=rem[i]/p; while(r%p==0) r/=p; rem[i]=r;}
  }
  for(u64 i=0;i<len;i++){ u64 r=rem[i]; if(r>1) ph[i]-=ph[i]/r; u64 v=ph[i];
    if(v<=X) __atomic_fetch_or(&bm[v>>6],1ull<<(v&63),__ATOMIC_RELAXED);}
}
static void* worker(void*a){ u64*ph=malloc(S*8),*rem=malloc(S*8);
    for(;;){ u64 s=__atomic_fetch_add(&next_seg,S,__ATOMIC_RELAXED); u64 lo=phase_lo+s; if(lo>phase_hi) break;
      u64 hi=lo+S; if(hi>phase_hi+1) hi=phase_hi+1; seg(lo,hi,ph,rem);}
  free(ph);free(rem);return 0;}
static u64 popc_upto(u64 g){ /* bits 1..g */ u64 c=0,w=g>>6; for(u64 i=0;i<w;i++) c+=__builtin_popcountll(bm[i]);
  u64 b=(g&63)+1; u64 mask=(b==64)?~0ull:((1ull<<b)-1); c+=__builtin_popcountll(bm[w]&mask); return c - (bm[0]&1);}
static u64 mix(u64 z){z+=0x9e3779b97f4a7c15ull;z=(z^(z>>30))*0xbf58476d1ce4e5b9ull;z=(z^(z>>27))*0x94d049bb133111ebull;return z^(z>>31);}
static u64 hash_upto(u64 g){ u64 h=0,w=g>>6; for(u64 i=0;i<=w;i++){u64 x=bm[i]; if(i==w){u64 b=(g&63)+1; if(b<64) x&=(1ull<<b)-1;} if(i==0) x&=~1ull; h+=mix(x^(i*0x632be59bd9b4e019ull));} return h;}
static int smallp[]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
static u64 N0(u64 g){ u128 num=1,den=1; u64 prodm1=1; for(int i=0;i<16;i++){u64 q=smallp[i]; if((u128)prodm1*(q-1)>g) break; prodm1*=q-1; num*=q; den*=q-1;}
  return (u64)((u128)g*num/den);}
int main(int c,char**v){ X=strtoull(v[1],0,10); N=strtoull(v[2],0,10); T=atoi(v[3]);
  nw=X/64+2; bm=calloc(nw,8); if(!bm){fprintf(stderr,"oom\n");return 1;}
  u64 L=1; while(L*L<=N) L++; char*cp=calloc(L+1,1); for(u64 i=2;i<=L;i++) if(!cp[i]){ for(u64 j=i*i;j<=L;j+=i) cp[j]=1;}
  pr=malloc(8*(L+1)); np=0; for(u64 i=2;i<=L;i++) if(!cp[i]) pr[np++]=i;
  u64 grid[200]; int ng=0; for(u64 d=1; d<=X && ng<190; d*=10){ u64 m[3]={1,2,5}; for(int k=0;k<3;k++){u64 g=d*m[k]; if(g<=X) grid[ng++]=g; if(d>X/10 && k==2) break;} if(d>X/10) break;}
  pthread_t th[64];
  double t0=now(); u64 lo=1;
  for(int j=0;j<=ng;j++){ u64 hi = (j<ng)?grid[j]:N; if(j<ng && hi>N) continue; if(hi<lo) continue;
    phase_lo=lo; phase_hi=hi; next_seg=0; for(int i=0;i<T;i++) pthread_create(&th[i],0,worker,0); for(int i=0;i<T;i++) pthread_join(th[i],0); lo=hi+1;
    if(j<ng) printf("Vp %llu %llu hash %016llx t=%.1f\n",(unsigned long long)hi,(unsigned long long)popc_upto(hi),(unsigned long long)hash_upto(hi),now()-t0);
    fflush(stdout);}
  for(int j=0;j<ng;j++){ u64 g=grid[j]; u64 need=N0(g); if(N>=need) printf("V %llu %llu N0=%llu\n",(unsigned long long)g,(unsigned long long)popc_upto(g),(unsigned long long)need); else printf("V %llu uncertified N0=%llu\n",(unsigned long long)g,(unsigned long long)need);}
  printf("hashX %016llx total %.1fs\n",(unsigned long long)hash_upto(X),now()-t0); return 0;}
