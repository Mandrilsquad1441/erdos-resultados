// Erdos 689 -- program B (written separately from bbA.c; different representation and traversal).
//
// Shift formulation. Choosing classes a_p for the primes p_1..p_k is the same as choosing s mod P_k
// (P_k = p_1...p_k) with s == -a_p (mod p): then x lies in the class of p  <=>  p | s+x.
// Level k of the search holds every s in [0,P_k) that has not been excluded. From level k to k+1 each
// s is lifted to s+i*P_k, i=0..p_{k+1}-1. For a lifted shift:
//   hits(x) = #{j<=k+1 : p_j | s+x},  need(x) = max(0, r-hits(x)),  D = sum need(x),
//   G = sum over the remaining primes q of max_b #{x<=n : need(x)>0, x==b mod q}.
// The lift is discarded iff D > G (no completion can remove the deficit). If some lift has D=0 the
// instance is FEASIBLE. If a level becomes empty the instance is INFEASIBLE.
//
// Instance P(n,m,r): integers [1,n], primes <= m, every integer in at least r classes.
// usage: bbB m1 m2 primes_only off [r=2]   -> for every m in [m1,m2] (only prime m if primes_only=1) the
// instance with n=m-off (off may be negative).  One line per m:  m n verdict total_kept  kept per level ...
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int main(int argc,char**argv){
  int n1=atoi(argv[1]),n2=atoi(argv[2]),ponly=atoi(argv[3]),off=atoi(argv[4]); int r=argc>5?atoi(argv[5]):2;
  int top=n2+(off<0?-off:0)+2; char*comp=calloc(top+2,1);
  for(int i=2;(long)i*i<=top;i++) if(!comp[i]) for(int j=i*i;j<=top;j+=i) comp[j]=1;
  int *primes=malloc((top+2)*sizeof(int)); int *defl=malloc((top+2)*sizeof(int)); int *hist=malloc((top+2)*sizeof(int));
  for(int m=n1;m<=n2;m++){
    if(m<2 || (ponly && comp[m])) continue;
    int n=m-off; if(n<1) continue;
    int lim=m, K=0; for(int i=2;i<=lim;i++) if(!comp[i]) primes[K++]=i;
    u64 *cur=malloc(sizeof(u64)); cur[0]=0; long ncur=1; u64 Pk=1;
    long kept[64]; int levels=0; long total=1; int feasible=0; kept[levels++]=1;
    if(r*n==0) feasible=1;
    for(int k=0;k<K && ncur>0 && !feasible;k++){
      int p=primes[k]; u64 *nxt=malloc((size_t)ncur*p*sizeof(u64)+8); long nn=0;
      for(long t=0;t<ncur && !feasible;t++) for(int i=0;i<p && !feasible;i++){
        u64 s=cur[t]+(u64)i*Pk;
        long D=0; int nd=0;
        for(int x=1;x<=n;x++){ u64 v=s+x; int h=0; for(int j=0;j<=k;j++) if(v%primes[j]==0) h++;
          if(h<r){ D+=r-h; defl[nd++]=x; } }
        if(D==0){ feasible=1; printf("%d %d FEASIBLE shift %llu mod primorial of the first %d primes\n",m,n,s,k+1); break; }
        long G=0; for(int j=k+1;j<K;j++) G+=(n+primes[j]-1)/primes[j];   // crude total, then sharpened
        int keep=(G>=D);
        for(int j=k+1;j<K && keep;j++){ int q=primes[j];
          for(int b=0;b<q;b++) hist[b]=0;
          int best=0; for(int e=0;e<nd;e++){ int c=++hist[defl[e]%q]; if(c>best) best=c; }
          G-= (n+q-1)/q - best; if(G<D) keep=0; }
        if(keep) nxt[nn++]=s;
      }
      free(cur); cur=nxt; ncur=nn; Pk*=p; if(!feasible){ kept[levels++]=nn; total+=nn; }
      if(Pk>((u64)1<<56)){ printf("%d %d OVERFLOW\n",m,n); return 2; }
    }
    if(!feasible){ printf("%d %d %s %ld",m,n,ncur==0?"INFEASIBLE":"UNDECIDED",total); for(int l=0;l<levels;l++) if(kept[l]) printf(" %ld",kept[l]); printf("\n"); }
    fflush(stdout); free(cur);
  }
  return 0;
}
