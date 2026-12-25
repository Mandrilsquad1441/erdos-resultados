// bt3b.c : second, separately written exhaustive search (plain arrays, no bitmasks, checks from scratch).
// Counts connection sets S in Z_N with: S ∩ -S = ∅, no a,b,c in S with a+b=c (mod N) [a=b allowed],
// and independence number of Cay(Z_N, S ∪ -S) at most A-1.
// usage: bt3b N A wlog   (wlog=1: only S whose least value of gcd(x,N), x in S, is g, with g itself in S;
//                         wlog=0: all S)
#include <stdio.h>
#include <stdlib.h>
static int N,A,wlog,half; static int inS[200], edge[200]; static int el[200], ne; static long sols; static int g0;
static int gcd(int a,int b){ return b?gcd(b,a%b):a; }
static int sumfree(void){ for(int i=0;i<ne;i++) for(int j=i;j<ne;j++) if(inS[(el[i]+el[j])%N]) return 0; return 1; }
// independent set of size >= need among integers lo..hi (no wrap), all pairwise differences d must have edge[d]==0
static int chosen[200];
static int ext(int last,int hi,int cnt,int need){ if(cnt>=need) return 1;
  for(int v=last+1; v<=hi; v++){ if(cnt+(hi-v+1)<need) return 0; int ok=1;
    for(int i=0;i<cnt;i++) if(edge[v-chosen[i]]){ok=0;break;}
    if(ok){ chosen[cnt]=v; if(ext(v,hi,cnt+1,need)) return 1; } } return 0; }
static int extc(int last,int cnt,int need){ if(cnt>=need) return 1;   // on the circle, vertex 0 chosen first
  for(int v=last+1; v<N; v++){ if(cnt+(N-v)<need) return 0; int ok=1;
    for(int i=0;i<cnt;i++){ int d=v-chosen[i]; if(edge[d]||edge[N-d]){ok=0;break;} }
    if(ok){ chosen[cnt]=v; if(extc(v,cnt+1,need)) return 1; } } return 0; }
static void go(int j){
  if(j>half){ chosen[0]=0; if(extc(0,1,A)) return; sols++; return; }
  for(int o=0;o<3;o++){           // 0: no edge, 1: j in S, 2: N-j in S
    if(wlog){ int g=gcd(j,N); if(o && g<g0) continue; if(j==g0 && o!=1) continue; }
    if(o){ if(ne>=A-1) continue; int c=(o==1)?j:N-j; inS[c]=1; el[ne++]=c; edge[j]=1;
      if(sumfree()) go(j+1);
      inS[c]=0; ne--; edge[j]=0; }
    else { chosen[0]=0; if(!ext(0,j,1,A)) go(j+1); }
  } }
int main(int argc,char**argv){ N=atoi(argv[1]); A=atoi(argv[2]); wlog=atoi(argv[3]); half=(N-1)/2;
  if(wlog){ for(g0=1;g0<=half;g0++) if(N%g0==0) go(1); } else go(1);
  printf("RESULT2 N=%d A=%d wlog=%d solutions=%ld\n",N,A,wlog,sols); return 0; }
