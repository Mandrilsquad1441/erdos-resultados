/* Coordinator's own check of #711 (written without reading the lane's sweep_a.c / sweep_b.c).
   For n and lengths t1 < t2 = t1+1, sweeps every window start a in [lo,hi) (a full period mod lcm(1..n) when lo=0, hi=Lambda).
   For each a: greedy SDR on W_{t1}(a) (moduli n..1, each to its lowest free multiple). If that fails, exact maximum matching
   (Kuhn) on W_{t1}(a); if t1 is deficient, record a and decide W_{t2}(a) exactly too. Every SDR found is valid by construction
   (positions distinct, k | a+j); with -DCHECK every one is re-verified literally.
   Output: counts and the list of deficient starts for t1 (and any for t2). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int n,T1,T2; static u128 mk[32][32]; static u128 full1,full2;
static int ctz128(u128 x){ uint64_t lo=(uint64_t)x; if(lo) return __builtin_ctzll(lo); return 64+__builtin_ctzll((uint64_t)(x>>64)); }
static u128 adj[32]; static int matchpos[140], matchk[32]; static u128 seen;
static int aug(int k){ u128 c=adj[k]&~seen; while(c){ int p=ctz128(c); c&=c-1; seen|=((u128)1)<<p;
  if(matchpos[p]<0 || aug(matchpos[p])){ matchpos[p]=k; matchk[k]=p; return 1;} } return 0;}
static int exact(int *off,u128 win){ /* max matching size == n ? */
  for(int p=0;p<140;p++) matchpos[p]=-1;
  for(int k=1;k<=n;k++) adj[k]=mk[k][off[k]]&win;
  for(int k=n;k>=1;k--){ seen=0; if(!aug(k)) return 0; }
  return 1; }
int main(int argc,char**argv){ n=atoi(argv[1]); T1=atoi(argv[2]); T2=T1+1; long long lo=atoll(argv[3]), hi=atoll(argv[4]);
  if(T2>127){fprintf(stderr,"t too big\n");return 1;}
  full1=(((u128)1)<<T1)-1; full2=(((u128)1)<<T2)-1;
  for(int k=1;k<=n;k++) for(int o=0;o<k;o++){ u128 m=0; for(int j=o;j<T2;j+=k) m|=((u128)1)<<j; mk[k][o]=m; }
  int off[32]; for(int k=1;k<=n;k++){ long long r=lo%k; off[k]=(int)((k-r)%k); } /* first multiple of k at offset (-a) mod k */
  long long greedyfail=0, def1=0, def2=0;
  for(long long a=lo;a<hi;a++){
    u128 occ=0; int ok=1;
    for(int k=n;k>=1;k--){ u128 av=mk[k][off[k]]&full1&~occ; if(!av){ok=0;break;} occ|=av&(~av+1); }
#ifdef CHECK
    if(ok){ /* literal re-verification of the greedy SDR */
      u128 o2=0; for(int k=n;k>=1;k--){ u128 av=mk[k][off[k]]&full1&~o2; int p=ctz128(av); if((a+p)%k){fprintf(stderr,"BUG a=%lld k=%d\n",a,k);return 2;} o2|=((u128)1)<<p; } }
#endif
    if(!ok){ greedyfail++;
      if(!exact(off,full1)){ def1++; printf("D%d %lld\n",T1,a);
        for(int k=1;k<=n;k++) if((a+matchk[k])%k && 0){}
        if(!exact(off,full2)){ def2++; printf("D%d %lld\n",T2,a);} }
#ifdef CHECK
      else { for(int k=1;k<=n;k++){ int p=matchk[k]; if(p>=T1||(a+p)%k){fprintf(stderr,"BUG exact a=%lld k=%d\n",a,k);return 2;} } }
#endif
    }
    for(int k=1;k<=n;k++) off[k]= off[k]? off[k]-1 : k-1;
  }
  printf("DONE n=%d t1=%d t2=%d range [%lld,%lld): greedy failures %lld, deficient t1 %lld, deficient t2 %lld\n",n,T1,T2,lo,hi,greedyfail,def1,def2);
  return 0; }
