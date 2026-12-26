/* Independent check for Erdos #963 (Claude Opus 5.5, my own code; not derived from dimA2.c/dimB2.c).
   For a set P of positive integers and a forced element e in P, count the dissociated subsets of P that
   contain e, by size j = 1..9.  B is dissociated iff all 2^|B| subset sums differ; a dissociated B extends
   by y iff y is not in D(B) = { sum c_b b : c in {-1,0,1}^B }.  D is kept as a signed bitset
   (offset OFF); D(B+y) = D | (D+y) | (D-y).  Elements other than e are added in increasing order.
   Usage: d963 e < set.txt  (set.txt: the elements of P, whitespace separated). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
#define NW 48
#define OFF 1536
static int maxv; static u64 cand[4];   /* candidate values (P minus e), bits 0..255 */
static long long cnt[12];
static void shl(const u64*a,int s,u64*o){int w=s>>6,b=s&63; for(int i=NW-1;i>=0;i--){u64 v=0; int j=i-w; if(j>=0){v=a[j]<<b; if(b&&j-1>=0) v|=a[j-1]>>(64-b);} o[i]=v;}}
static void shr(const u64*a,int s,u64*o){int w=s>>6,b=s&63; for(int i=0;i<NW;i++){u64 v=0; int j=i+w; if(j<NW){v=a[j]>>b; if(b&&j+1<NW) v|=a[j+1]<<(64-b);} o[i]=v;}}
static int getbit(const u64*a,int v){int k=v+OFF; return (a[k>>6]>>(k&63))&1;}
static void rec(const u64*D,int size,int last){
  /* children: y in cand, y > last, y not in D */
  if(size==9) return;
  u64 a,b[NW],c[NW],ND[NW];
  for(int w=0;w<4;w++){
    a=cand[w];
    /* keep y > last */
    int lo=w*64; if(last>=lo+63) a=0; else if(last>=lo) a&= ~((2ULL<<(last-lo))-1) ;
    while(a){ int t=__builtin_ctzll(a); a&=a-1; int y=lo+t;
      if(getbit(D,y)) continue;
      cnt[size+1]++;
      if(size+1<9){ shl(D,y,b); shr(D,y,c); for(int i=0;i<NW;i++) ND[i]=D[i]|b[i]|c[i]; rec(ND,size+1,y); }
    }
  }
}
int main(int argc,char**argv){
  int e=atoi(argv[1]); int v,n=0,hase=0; memset(cand,0,sizeof cand);
  while(scanf("%d",&v)==1){ if(v<=0||v>255){fprintf(stderr,"bad value %d\n",v);return 1;} n++; if(v==e) hase=1; else cand[v>>6]|=1ULL<<(v&63); if(v>maxv)maxv=v; }
  if(!hase){fprintf(stderr,"e not in set\n");return 1;}
  if(9*maxv>=OFF){fprintf(stderr,"range\n");return 1;}
  u64 D[NW]; memset(D,0,sizeof D);
  int k; k=OFF; D[k>>6]|=1ULL<<(k&63); k=OFF+e; D[k>>6]|=1ULL<<(k&63); k=OFF-e; D[k>>6]|=1ULL<<(k&63);
  cnt[1]=1; rec(D,1,0);
  printf("n=%d max=%d e=%d counts j=1..9:",n,maxv,e); for(int j=1;j<=9;j++) printf(" %lld",cnt[j]); printf("\n");
  return 0;
}
