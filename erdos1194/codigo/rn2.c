/* rn2.c -- second, separately written program for R_N (Erdos #1194); decision version.
   Question decided: is there a set B of non-negative integers containing 0, with all differences distinct,
   in which every d = 1..N is a difference and, writing top(d) for the larger element of the pair with
   difference d, (top(d)+1)/d < p/q for all d<=N (mode "lt") or <= p/q (mode "le")?
   We may assume every element of B belongs to a pair with difference <= N (other elements can be removed;
   if 0 is removed the set is shifted down, which only lowers the tops).
   Search tree (different from rn.c): always take the SMALLEST difference d<=N not yet present and try every
   pair (y-d, y) with y <= cap(d), cap(d) = largest top allowed for d. Each of y-d, y is either already in B
   or is inserted; an insertion is legal if it repeats no difference and every difference <= N it creates
   respects its cap. The cases are disjoint (d occurs once) and exhaustive.
   Usage: rn2 N p q lt|le      prints YES with a set, or NO.                                              */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
enum { LIM = 5000, CAPM = 128 };
static int N; static long long p,q; static int strictmode;
static int elem[CAPM], cnt; static char inB[LIM+2]; static int top[LIM+2]; /* top[d] = larger element, or -1 */
static int cap[LIM+2]; static unsigned long long calls;
static int insert(int v){           /* returns 1 and inserts, or 0 and leaves everything unchanged */
  int i;
  for(i=0;i<cnt;i++){
    int e=elem[i], d = v>e ? v-e : e-v, hi = v>e ? v : e;
    if(top[d]>=0 || (d<=N && hi>cap[d])) break;
    top[d]=hi;
  }
  if(i<cnt){ while(i-->0){ int e=elem[i], d = v>e ? v-e : e-v; top[d]=-1; } return 0; }
  inB[v]=1; elem[cnt++]=v; return 1;
}
static void erase_last(void){ int v=elem[--cnt]; inB[v]=0; for(int i=0;i<cnt;i++){ int e=elem[i], d = v>e ? v-e : e-v; top[d]=-1; } }
static int search(void){
  calls++;
  int d=1; while(d<=N && top[d]>=0) d++;
  if(d>N) return 1;
  for(int y=d;y<=cap[d];y++){
    int x=y-d, a=inB[x], b=inB[y], ins=0;
    if(a&&b) continue;               /* would make d present already: impossible here */
    if(!a){ if(!insert(x)) continue; ins++; }
    if(!b){ if(!insert(y)){ if(ins) erase_last(); continue; } ins++; }
    if(search()) return 1;
    while(ins--) erase_last();
  }
  return 0;
}
int main(int argc,char**argv){
  if(argc<5) return 2;
  N=atoi(argv[1]); p=atoll(argv[2]); q=atoll(argv[3]); strictmode=(argv[4][1]=='t');
  for(int d=1;d<=N;d++){ long long m = strictmode ? (p*d-1)/q : (p*d)/q; m-=1; if(m>LIM) return 3; cap[d]=(int)m; }
  memset(top,-1,sizeof(top)); cnt=0; elem[cnt++]=0; inB[0]=1;
  clock_t t0=clock(); int r=search();
  printf("N=%d bound %s %lld/%lld : %s calls=%llu sec=%.1f",N,strictmode?"<":"<=",p,q,r?"YES":"NO",calls,(double)(clock()-t0)/CLOCKS_PER_SEC);
  if(r){ for(int i=0;i<cnt;i++) for(int j=i+1;j<cnt;j++) if(elem[j]<elem[i]){int t=elem[i];elem[i]=elem[j];elem[j]=t;} printf(" set:"); for(int i=0;i<cnt;i++) printf(" %d",elem[i]); }
  printf("\n"); return 0;
}
