/* Coordinator's own check of the dense layers of #475 (p=61): every A = F_61^* minus k residues (k=1..6) has a valid ordering.
   One representative per orbit under multiplication (the lexicographically least set of omitted residues; it contains 1).
   Valid ordering found by randomised DFS with restarts, then replayed. Usage: dense475 k part nparts */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define P 61
typedef uint64_t u64;
static int inv[P]; static u64 rng=0x9E3779B97F4A7C15ULL; static inline u64 xr(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return rng;}
static int A[64],na,ord[64],used[64]; static long nodes,limit;
static int dfs(int d,int s,u64 vis){ if(d==na) return 1; if(++nodes>limit) return 0;
  int st=xr()%na; for(int t=0;t<na;t++){int k=(st+t)%na; if(used[k])continue; int ns=(s+A[k])%P; if(vis>>ns&1)continue;
    used[k]=1; ord[d]=A[k]; if(dfs(d+1,ns,vis|(1ULL<<ns)))return 1; used[k]=0; if(nodes>limit)return 0;} return 0;}
static int cmpi(const void*a,const void*b){return *(int*)a-*(int*)b;}
int main(int argc,char**argv){int k=atoi(argv[1]),part=atoi(argv[2]),np=atoi(argv[3]);
  for(int x=1;x<P;x++)for(int y=1;y<P;y++)if(x*y%P==1)inv[x]=y;
  int C[8]; long orbits=0,sizesum=0,fails=0,idx=0; long maxatt=0;
  /* enumerate k-subsets of {1..60} containing 1: C[0]=1, C[1..k-1] increasing in 2..60 */
  int c[8]; c[0]=1; for(int i=1;i<k;i++)c[i]=i+1;
  while(1){
    /* canonical test: for each element e, the set inv(e)*C sorted must be >= C lexicographically; count stabiliser */
    int canon=1,stab=0; 
    for(int g=1;g<P&&canon;g++){ int D[8]; for(int i=0;i<k;i++)D[i]=c[i]*g%P; qsort(D,k,sizeof(int),cmpi);
       int cmp=0; for(int i=0;i<k&&!cmp;i++) cmp=(D[i]>c[i])-(D[i]<c[i]); if(cmp<0)canon=0; if(cmp==0)stab++; }
    if(canon){ orbits++; sizesum+=60/stab;
      if((idx++)%np==part){
        na=0; u64 Cm=0; for(int i=0;i<k;i++)Cm|=1ULL<<c[i]; for(int x=1;x<P;x++) if(!(Cm>>x&1)) A[na++]=x;
        int ok=0; long att;
        for(att=0;att<100000&&!ok;att++){ for(int i=0;i<na;i++)used[i]=0; nodes=0; limit=4000; ok=dfs(0,0,0);}
        if(att>maxatt)maxatt=att;
        if(ok){ /* replay */ int s=0; u64 seen=0; int cnt[P]={0}; for(int i=0;i<na;i++){cnt[ord[i]]++; s=(s+ord[i])%P; if(seen>>s&1)ok=0; seen|=1ULL<<s;}
                for(int i=0;i<na;i++) if(cnt[A[i]]!=1) ok=0; }
        if(!ok){fails++; fprintf(stderr,"FAIL k=%d set",k); for(int i=0;i<k;i++)fprintf(stderr," %d",c[i]); fprintf(stderr,"\n");}
      }
    }
    /* next combination of c[1..k-1] from 2..60 */
    int i=k-1; while(i>=1 && c[i]==60-(k-1-i)) i--; if(i<1)break; c[i]++; for(int j=i+1;j<k;j++)c[j]=c[j-1]+1;
  }
  printf("k=%d part %d/%d: orbits %ld (all parts), orbit size sum %ld, failures %ld, max restarts %ld\n",k,part,np,orbits,sizesum,fails,maxatt);}
