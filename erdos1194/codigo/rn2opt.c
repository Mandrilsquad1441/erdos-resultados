/* rn2opt.c -- optimisation version of rn2.c (same search tree). Starting from the bound (mode le or lt)
   given on the command line, every set found lowers the bound to 'strictly below its score' and the search
   goes on; when the tree is exhausted the last set found is optimal: R_N = its score (if none was found,
   R_N exceeds the starting bound).  Usage: rn2opt N p q lt|le
   Text of rn2.c:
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
static int have=0, bestset[CAPM], bestcnt; static long long bp,bq;
static void setcaps(void){ for(int d=1;d<=N;d++){ long long m = strictmode ? (p*d-1)/q : (p*d)/q; m-=1; if(m>LIM){ fprintf(stderr,"LIM\n"); exit(3);} cap[d]=(int)m; } }
static int broken(void){ for(int d=1;d<=N;d++) if(top[d]>cap[d]) return 1; return 0; }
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
  if(d>N){ long long sp=0,sq=1; for(int e=1;e<=N;e++){ long long a=top[e]+1; if(a*sq>sp*e){ sp=a; sq=e; } }
    have=1; bestcnt=cnt; memcpy(bestset,elem,sizeof(int)*cnt); bp=sp; bq=sq; p=sp; q=sq; strictmode=1; setcaps(); return 0; }
  for(int y=d;y<=cap[d];y++){
    int x=y-d, a=inB[x], b=inB[y], ins=0;
    if(a&&b) continue;               /* would make d present already: impossible here */
    if(!a){ if(!insert(x)) continue; ins++; }
    if(!b){ if(!insert(y)){ if(ins) erase_last(); continue; } ins++; }
    search();
    while(ins--) erase_last();
    if(have && broken()) return 0;
  }
  return 0;
}
int main(int argc,char**argv){
  if(argc<5) return 2;
  N=atoi(argv[1]); p=atoll(argv[2]); q=atoll(argv[3]); strictmode=(argv[4][1]=='t');
  setcaps(); memset(top,-1,sizeof(top)); cnt=0; elem[cnt++]=0; inB[0]=1;
  clock_t t0=clock(); search();
  if(!have){ printf("N=%d : nothing within the starting bound; calls=%llu sec=%.1f\n",N,calls,(double)(clock()-t0)/CLOCKS_PER_SEC); return 0; }
  for(int i=0;i<bestcnt;i++) for(int j=i+1;j<bestcnt;j++) if(bestset[j]<bestset[i]){int t=bestset[i];bestset[i]=bestset[j];bestset[j]=t;}
  printf("N=%d R=%lld/%lld opt calls=%llu sec=%.1f ruler:",N,bp,bq,calls,(double)(clock()-t0)/CLOCKS_PER_SEC);
  for(int i=0;i<bestcnt;i++) printf(" %d",bestset[i]); printf("\n"); return 0;
}
