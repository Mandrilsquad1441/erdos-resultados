/* coverP.c -- point-driven search, used here only to FIND coverings quickly (witnesses are re-verified); with NODELIM it may answer "?" of coverability (lane W12-03).
   Method (different from coverA): only the top-power reduction lemma is shared.
   Then a point-driven exhaustive search on Z/N, N = lcm of the reduced set: pick an
   uncovered point with fewest admissible options; some still-unused modulus must
   cover it, which fixes that modulus's class; branch over those moduli.  After a
   branch (modulus j, class c) fails, (j,c) is forbidden in the later sibling
   branches (any cover using it was already explored).  Pruning: the remaining
   moduli must be able to cover all uncovered points (sum of best class sizes).
   No symmetry assumption and no period iteration.
   Input: one set per line.  Output "1 m:a ..." or "0", then " | nodes". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MK 80
static long g(long a,long b){while(b){long t=a%b;a=b;b=t;}return a;}
static int k; static long n[MK]; static long N;
static unsigned char *cov;      /* coverage count per point */
static unsigned char *forb[MK]; /* forbidden classes per modulus (counts) */
static int usedm[MK]; static long cls[MK];
static long nunc;               /* number of uncovered points */
static unsigned long long nodes;
static int *hist;

static void apply(int j,long c,int s){ /* s=+1 add class, -1 remove */
  for(long x=c;x<N;x+=n[j]){
    if(s>0){ if(cov[x]==0) nunc--; cov[x]++; }
    else { cov[x]--; if(cov[x]==0) nunc++; }
  }
}
static int bound_ok(void){
  long cap=0;
  for(int j=0;j<k;j++) if(!usedm[j]) cap+=N/n[j];
  if(cap<nunc) return 0;
  cap=0;
  for(int j=0;j<k;j++) if(!usedm[j]){
    memset(hist,0,sizeof(int)*n[j]); int best=0;
    for(long x=0;x<N;x++) if(!cov[x]){ long c=x%n[j]; if(!forb[j][c]){ int h=++hist[c]; if(h>best)best=h; } }
    cap+=best;
    if(cap>=nunc) return 1;
  }
  return cap>=nunc;
}
static unsigned long long LIM=0; static int aborted=0;
static int search(void){
  nodes++;
  if(LIM && nodes>LIM){ aborted=1; return 0; }
  if(nunc==0) return 1;
  if(!bound_ok()) return 0;
  /* choose uncovered point with fewest options */
  long bx=-1; int bo=1<<30;
  for(long x=0;x<N;x++) if(!cov[x]){
    int o=0; for(int j=0;j<k;j++) if(!usedm[j] && !forb[j][x%n[j]]) o++;
    if(o<bo){bo=o;bx=x; if(o==0) return 0; if(o==1) break;}
  }
  /* options ordered by class size (fewer points first? use larger coverage first) */
  int opt[MK]; long gain[MK]; int no=0;
  for(int j=0;j<k;j++) if(!usedm[j] && !forb[j][bx%n[j]]){
    long c=bx%n[j], gsum=0; for(long x=c;x<N;x+=n[j]) if(!cov[x]) gsum++;
    opt[no]=j; gain[no]=gsum; no++;
  }
  for(int a=1;a<no;a++){int oj=opt[a];long og=gain[a];int b=a-1;while(b>=0&&gain[b]<og){opt[b+1]=opt[b];gain[b+1]=gain[b];b--;}opt[b+1]=oj;gain[b+1]=og;}
  int tried[MK]; int nt=0;
  for(int a=0;a<no;a++){
    int j=opt[a]; long c=bx%n[j];
    usedm[j]=1; cls[j]=c; apply(j,c,+1);
    int r=search();
    apply(j,c,-1); usedm[j]=0;
    if(r) { usedm[j]=1; cls[j]=c; apply(j,c,+1); return 1; }
    forb[j][c]++; tried[nt++]=j;
  }
  for(int a=0;a<nt;a++) forb[tried[a]][bx%n[tried[a]]]--;
  return 0;
}
int main(void){
  char line[8192]; if(getenv("NODELIM")) LIM=strtoull(getenv("NODELIM"),0,10);
  while(fgets(line,sizeof line,stdin)){
    long s[MK]; int m=0; char*p=line,*e;
    for(;;){long v=strtol(p,&e,10); if(e==p)break; s[m++]=v; p=e;}
    if(!m) continue;
    /* top-power reduction, iterated */
    int changed=1;
    while(changed && m>0){
      changed=0; long L=1; for(int i=0;i<m;i++) L=L/g(L,s[i])*s[i];
      long r=L;
      for(long q=2;q<=r;q++){ if(r%q) continue; long pw=1; while(r%q==0){r/=q;pw*=q;}
        int c=0; for(int i=0;i<m;i++) if(s[i]%pw==0) c++;
        if(c<q){ int w=0; for(int i=0;i<m;i++) if(s[i]%pw) s[w++]=s[i]; m=w; changed=1; break; } }
    }
    nodes=0; aborted=0; int ans=0;
    if(m>0){
      k=m; N=1; for(int i=0;i<k;i++){ n[i]=s[i]; N=N/g(N,s[i])*s[i]; }
      cov=calloc(N,1); nunc=N; hist=malloc(sizeof(int)*(N+1));
      for(int i=0;i<k;i++){ forb[i]=calloc(n[i],1); usedm[i]=0; }
      ans=search();
      if(ans){ printf("1"); for(int i=0;i<k;i++) if(usedm[i]) printf(" %ld:%ld",n[i],cls[i]); }
      for(int i=0;i<k;i++) free(forb[i]);
      free(cov); free(hist);
    }
    if(!ans) printf(aborted?"?":"0");
    printf(" | %llu\n",nodes); fflush(stdout);
  }
  return 0;
}
