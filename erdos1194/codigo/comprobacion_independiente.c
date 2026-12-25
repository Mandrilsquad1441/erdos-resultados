/* Coordinator's own decision program for #1194 (written without reading rn.c / rn2.c / rn2opt.c).
   Question: is there a Golomb ruler B with 0 in B, covering 1..N, with (h(d)+1)/d <= p/q for all d <= N ('le')
   or < p/q ('lt')?  h(d) = upper mark of the unique pair at distance d.
   Allowed upper mark for d: T(d) = floor(p d/q) - 1 ('le') or floor((p d - 1)/q) - 1 ('lt').
   Search (lemmas 1-2 of the write-up, which I re-derived): start from S = {0}; pick, among the K smallest
   uncovered differences, the one with the fewest feasible placements (y-d, y), d <= y <= T(d); branch on all of
   them. A placement is feasible if the added marks keep all differences distinct and every new difference d' <= N
   has its upper mark <= T(d'). A leaf with every d <= N covered is a ruler meeting the bound (printed, and
   re-checked from scratch). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MP 2048
static int N,K=3; static long T[200]; static int mk[64], nm; static unsigned char isM[MP], isD[MP];
static int dlog[4096], nd; static long long nodes;
static int addmark(int x){ /* returns 1 and logs diffs if ok, else 0 with no change */
  if(x<0||x>=MP||isM[x]) return 0; int start=nd;
  for(int i=0;i<nm;i++){ int b=mk[i], dd= x>b? x-b : b-x, top = x>b? x : b;
    if(isD[dd] || (dd<=N && top>T[dd])){ while(nd>start){ isD[dlog[--nd]]=0; } return 0; }
    isD[dd]=1; dlog[nd++]=dd; }
  mk[nm++]=x; isM[x]=1; return 1; }
static void undomark(int start){ int x=mk[--nm]; isM[x]=0; while(nd>start) isD[dlog[--nd]]=0; }
/* try placement (y-d,y); on success returns number of marks added (1 or 2) with state changed */
static int place(int d,int y){ int a=y-d; int s0=nd, added=0;
  if(!isM[a]){ if(!addmark(a)) return -1; added++; }
  if(!isM[y]){ int s1=nd; if(!addmark(y)){ if(added){ undomark(s0);} return -1; } (void)s1; added++; }
  return added; }
static void unplace(int added,int s0){ /* undo marks added since diff-log position s0 */
  for(int k=0;k<added;k++){ /* each mark's diffs are contiguous at the end */ int x=mk[nm-1]; int cnt=nm-1; /* diffs logged for x = cnt entries */
    int st=nd-cnt; isM[x]=0; nm--; while(nd>st) isD[dlog[--nd]]=0; }
  (void)s0; }
static int found;
static int countopts(int d){ int c=0; for(long y=d;y<=T[d];y++){ int s0=nd; int a=place(d,(int)y); if(a<0) continue; c++; unplace(a,s0); } return c; }
static int dfs(void){ nodes++;
  int cand[8],nc=0; for(int d=1;d<=N&&nc<K;d++) if(!isD[d]) cand[nc++]=d;
  if(nc==0){ found=1; return 1; }
  int best=-1,bc=1<<30; for(int i=0;i<nc;i++){ int c=countopts(cand[i]); if(c<bc){bc=c;best=cand[i];} if(c==0) return 0; }
  int d=best;
  for(long y=d;y<=T[d];y++){ int s0=nd; int a=place(d,(int)y); if(a<0) continue; if(dfs()) return 1; unplace(a,s0); }
  return 0; }
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: d1194 N p q le|lt [K]\n");return 1;}
  N=atoi(argv[1]); long p=atol(argv[2]), q=atol(argv[3]); int strict=!strcmp(argv[4],"lt"); if(argc>5) K=atoi(argv[5]);
  for(int d=1;d<=N;d++){ T[d]= strict? (p*d-1)/q - 1 : (p*d)/q - 1; if(T[d]>=MP){fprintf(stderr,"MP too small\n");return 1;} }
  addmark(0);
  int r=dfs();
  printf("N=%d bound %s %ld/%ld: %s  nodes=%lld",N,strict?"<":"<=",p,q,r?"YES":"NO",nodes);
  if(r){ /* independent re-check of the ruler from scratch */
    int ok=1; static int seen[MP]; memset(seen,0,sizeof seen); long hp=-1,hq=1; /* max (h+1)/d as fraction */
    int s[64]; for(int i=0;i<nm;i++) s[i]=mk[i];
    for(int i=0;i<nm;i++) for(int j=0;j<nm;j++) if(s[j]>s[i]){ int dd=s[j]-s[i]; if(seen[dd]) ok=0; seen[dd]=1;
        if(dd<=N){ long num=s[j]+1; if(hp<0 || num*hq>hp*dd){hp=num;hq=dd;} } }
    for(int dd=1;dd<=N;dd++) if(!seen[dd]) ok=0;
    int within = strict? (hp*q < p*hq) : (hp*q <= p*hq);
    int mn=1<<30; for(int i=0;i<nm;i++) if(s[i]<mn) mn=s[i];
    printf("  ruler:"); for(int a=0;a<MP;a++) if(isM[a]) printf(" %d",a);
    printf("  score=%ld/%ld recheck=%s", hp,hq, (ok&&within&&mn==0)?"ok":"FAIL"); }
  printf("\n"); return 0; }
