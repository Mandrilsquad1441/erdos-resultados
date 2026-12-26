// Erdos 689 -- program A: exhaustive branch and bound proving that NO double cover exists.
//
// P(n,m): is there a residue class a_p (mod p) for every prime p<=m such that every integer x in [1,n]
// lies in at least R=2 of the classes?   (Erdos 689 is P(n,n); the 1980 wording "integers < x" is P(x-1,x).)
//
// Primes are branched in increasing order p_1=2,p_2=3,... A node at depth k fixes the classes of p_1..p_k.
// need[x] = max(0, R - #{j<=k : x == a_{p_j} mod p_j}),  D = sum_x need[x].
// For a later prime p, whatever class is chosen, D drops by at most
//     g_p = max_b #{ x in [1,n] : x == b (mod p), need[x] > 0 }   (<= ceil(n/p)).
// Hence if D > sum_{j>k} g_{p_j} the node has no completion and is cut ("bound"). A node with D=0 would be
// a double cover. The search is exhaustive: every class of every prime is tried at every surviving node.
//
// usage: bbA m1 m2 primes_only off  -> one line per m in [m1,m2] (only prime m if primes_only=1), instance
//        P(n,m) with n=m-off:     m n verdict total_nodes  nodes per depth ...
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define R 2
static int n,K,pr[20000]; static long capsuf[20001];
static unsigned char *need;
static long long nodes[20001], total; static int found, sol[20000];
static int *cnt;
static int cut_node(const unsigned char*nd,int k,long D){ // 1 if D > sum of g_p over primes k..K-1
  long U=capsuf[k];              // upper bound, refined prime by prime
  if(U<D) return 1;
  for(int j=k;j<K;j++){ int p=pr[j];
    memset(cnt,0,p*sizeof(int));
    int res=1%p; for(int x=1;x<=n;x++){ if(nd[x]) cnt[res]++; if(++res==p) res=0; }
    int g=0; for(int b=0;b<p;b++) if(cnt[b]>g) g=cnt[b];
    U-= (n+p-1)/p - g;
    if(U<D) return 1; }
  return 0;
}
static void dfs(int k,long D){
  if(found) return;
  nodes[k]++; total++;
  if(D==0){ found=1; return; }
  if(k==K) return;
  const unsigned char*nd=need+(size_t)k*(n+1); unsigned char*ch=need+(size_t)(k+1)*(n+1);
  int p=pr[k];
  for(int b=0;b<p && !found;b++){
    memcpy(ch,nd,n+1); long D2=D;
    for(int x=(b==0?p:b);x<=n;x+=p) if(ch[x]){ ch[x]--; D2--; }
    if(D2>0 && cut_node(ch,k+1,D2)) continue;
    sol[k]=b; dfs(k+1,D2);
  }
}
int main(int argc,char**argv){
  int n1=atoi(argv[1]),n2=atoi(argv[2]),ponly=atoi(argv[3]),off=atoi(argv[4]),m;
  char*sv=calloc(n2+2,1); for(int i=2;i<=n2;i++) if(!sv[i]) for(long j=(long)i*i;j<=n2;j+=i) sv[j]=1;
  cnt=malloc((n2+1)*sizeof(int));
  for(m=n1;m<=n2;m++){ if(m<2||(ponly&&sv[m])) continue;
    n=m-off; if(n<1) continue;
    K=0; for(int i=2;i<=m;i++) if(!sv[i]) pr[K++]=i;
    capsuf[K]=0; for(int j=K-1;j>=0;j--) capsuf[j]=capsuf[j+1]+(n+pr[j]-1)/pr[j];
    need=malloc((size_t)(K+1)*(n+1)); for(int x=0;x<=n;x++) need[x]=R; need[0]=0;
    memset(nodes,0,(K+1)*sizeof(nodes[0])); total=0; found=0;
    long D=(long)R*n;
    if(cut_node(need,0,D)){ printf("%d %d INFEASIBLE 0 (cut at the root: 2n=%ld, plain capacity=%ld)\n",m,n,D,capsuf[0]); }
    else { dfs(0,D);
      printf("%d %d %s %lld",m,n,found?"FEASIBLE":"INFEASIBLE",total);
      for(int k=0;k<=K;k++) if(nodes[k]) printf(" %lld",nodes[k]);
      if(found){ printf(" witness"); for(int k=0;k<K;k++) printf(" %d:%d",pr[k],sol[k]); }
      printf("\n"); }
    fflush(stdout); free(need);
  }
  return 0;
}
