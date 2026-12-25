/* rn.c -- exact R_N for Erdos #1194.
   A Golomb ruler B (finite set of integers, min B = 0, all differences distinct) covers N if each d=1..N is a
   difference of B; h(d) is the larger mark of the pair with difference d; score(B,N)=max_{d<=N} (h(d)+1)/d.
   R_N = least score over the Golomb rulers that cover N.  R_N is non-decreasing in N.
   Search: marks are only added as members of a pair (x,x+d) realising a still missing d<=N (a mark in no such
   pair can be deleted without raising the score, and the ruler can be translated back to minimum 0), so we
   start from {0}. At each node we take the missing d<=N with the fewest places and branch over its places;
   the branches are exhaustive and disjoint because d is a difference exactly once.
   A bound P/Q is enforced on every difference d<=N that appears: (h+1)/d < P/Q (strict) or <= (non-strict).
   For N: first a decision run with the non-strict bound R_{N-1}; if a ruler exists, R_N=R_{N-1}. Otherwise a
   branch-and-bound run with strict bound (starting at R_{N-1}+SLACK) that lowers the bound to the score of
   every ruler found, until the tree is exhausted; the last ruler found is optimal.
   Usage: rn Nmax [Nstart P Q [SP SQ]]  (with Nstart: assumes R_{Nstart-1}=P/Q; with SP SQ: for N=Nstart the
   decision run is skipped and the branch-and-bound run starts from the non-strict bound SP/SQ; if it finds
   nothing, R_N > SP/SQ and the program says so and stops)                                                    */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MP 4096
#define MAXM 96
static int N; static long long P,Q; static int strict;
static int marks[MAXM], nm; static unsigned char mark[MP+1], used[MP+1]; static int hh[MP+1];
static int T[MP+1], Tmax; static long long nodes;
static int optimize; static int bestr[MAXM], bestn; static long long bP,bQ; static int found;
static int stamp[MP+1], stc;
static void setT(void){ Tmax=0; for(int d=1;d<=N;d++){ long long v= strict ? (P*d-1)/Q : (P*d)/Q; v-=1; if(v>MP) v=MP; T[d]=(int)v; if(T[d]>Tmax) Tmax=T[d]; } }
static int admissible(int p){
  if(mark[p]) return 0; stc++;
  for(int i=0;i<nm;i++){ int s=marks[i]; int d=p>s?p-s:s-p; if(used[d]||stamp[d]==stc) return 0; stamp[d]=stc;
    if(d<=N){ int h=p>s?p:s; if(h>T[d]) return 0; } }
  return 1;
}
static void add(int p){ for(int i=0;i<nm;i++){ int s=marks[i]; int d=p>s?p-s:s-p; used[d]=1; hh[d]=p>s?p:s; } mark[p]=1; marks[nm++]=p; }
static void rem(void){ int p=marks[--nm]; mark[p]=0; for(int i=0;i<nm;i++){ int s=marks[i]; int d=p>s?p-s:s-p; used[d]=0; } }
static int violates(void){ for(int d=1;d<=N;d++) if(used[d]&&hh[d]>T[d]) return 1; return 0; }
static unsigned char admst[MAXM][MP+1];
static int solve(void){
  nodes++;
  int miss=0; for(int d=1;d<=N;d++) if(!used[d]){ miss=1; break; }
  if(!miss){
    /* score */
    long long sp=0,sq=1; for(int d=1;d<=N;d++){ long long a=hh[d]+1; if(a*sq>sp*d){ sp=a; sq=d; } }
    found=1; bestn=nm; memcpy(bestr,marks,sizeof(int)*nm); bP=sp; bQ=sq;
    if(!optimize) return 1;
    P=sp; Q=sq; strict=1; setT(); return 0;
  }
  if(nm>=MAXM-2) { fprintf(stderr,"too many marks\n"); exit(1); }
  unsigned char*adm=admst[nm];
  for(int p=0;p<=Tmax;p++) adm[p]= mark[p]?2:(admissible(p)?1:0);
  int bd=-1,bc=1<<30;
  for(int d=1;d<=N;d++) if(!used[d]){ int c=0, lim=T[d]-d;
    for(int x=0;x<=lim;x++){ int a=adm[x],b=adm[x+d]; if(a&&b&&!(a==2&&b==2)) c++; }
    if(c<bc){ bc=c; bd=d; if(!c) return 0; } }
  int d=bd;
  for(int x=0;x<=T[d]-d;x++){ int a=adm[x],b=adm[x+d]; if(!(a&&b)||(a==2&&b==2)) continue;
    /* bound may have been lowered since adm was computed: re-check */
    int added=0, ok=1;
    if(a==1){ if(admissible(x)){ add(x); added++; } else ok=0; }
    if(ok&&b==1){ if(admissible(x+d)){ add(x+d); added++; } else ok=0; }
    if(ok&&a==2&&mark[x]&&b==1){} 
    if(ok){ if(solve()) return 1; }
    while(added--) rem();
    if(optimize && violates()) return 0;   /* bound was lowered below the current partial ruler */
  }
  return 0;
}
static int cmpi(const void*a,const void*b){ return *(const int*)a-*(const int*)b; }
int main(int argc,char**argv){
  int Nmax=atoi(argv[1]); int N0=1; long long rp=1,rq=1; /* R_0 := 1 (any ruler has score >= 2 for N>=1) */
  long long sp0=0,sq0=0;
  if(argc>4){ N0=atoi(argv[2]); rp=atoll(argv[3]); rq=atoll(argv[4]); }
  if(argc>6){ sp0=atoll(argv[5]); sq0=atoll(argv[6]); }
  for(N=N0;N<=Nmax;N++){
    clock_t t0=clock(); long long tot=0; const char*how;
    memset(mark,0,sizeof(mark)); memset(used,0,sizeof(used)); nm=0; add(0);
    P=rp; Q=rq; strict=0; setT(); optimize=0; found=0; nodes=0;
    if(N==N0&&sq0){
      P=sp0; Q=sq0; strict=0; setT(); optimize=1; found=0; nodes=0; solve(); tot+=nodes;
      if(!found){ printf("N=%d: no ruler with score <= %lld/%lld; nodes=%lld sec=%.1f\n",N,sp0,sq0,tot,(double)(clock()-t0)/CLOCKS_PER_SEC); return 0; }
      how="start-bound";
      goto report;
    }
    solve(); tot+=nodes;
    if(found){ how="same"; }
    else {
      for(int slack=1;;slack*=2){
        memset(mark,0,sizeof(mark)); memset(used,0,sizeof(used)); nm=0; add(0);
        P=rp+slack*rq; Q=rq; strict=0; setT(); optimize=1; found=0; nodes=0;
        solve(); tot+=nodes; if(found) break;
      }
      how="new";
    }
    report:
    rp=bP; rq=bQ; qsort(bestr,bestn,sizeof(int),cmpi);
    printf("N=%d R=%lld/%lld %s nodes=%lld sec=%.1f ruler:",N,rp,rq,how,tot,(double)(clock()-t0)/CLOCKS_PER_SEC);
    for(int i=0;i<bestn;i++) printf(" %d",bestr[i]); printf("\n"); fflush(stdout);
  }
  return 0;
}
