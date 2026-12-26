/* coverB.c -- second, independently written coverability test (lane W12-03).
   Differences from coverA: no iteration over periods; instead each modulus is
   either given a class or left out ("skip"), and the search looks for an
   irredundant subcover S' directly on Z/N, N = lcm(S) after reduction.
   Lemmas used (proved in the write-up):
   (R) top-power reduction (iterated);
   (F) in an irredundant cover, every node of a p-adic digit tree through which
       some class passes deeper has all p digits used by such classes;
   (Y) digits at each node can be relabelled, so in the fixed processing order a
       class may only use digit <= number of digits already opened at that node.
   Coverage is kept as per-point counters (not bitsets).  Moduli are processed in
   increasing order.  Pruning: remaining capacity sum N/n >= uncovered, refined
   by best-class sizes; full-node counts.
   (E) extension: if an irredundant subcover S' exists, the moduli of S dividing
       lcm(S') can be added without opening new digit-tree nodes, so WLOG no
       skipped modulus divides the lcm of the chosen ones.
   Output "1 m:a ..." (classes of S') or "0", then " | nodes". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MK 80
static long gg(long a,long b){while(b){long t=a%b;a=b;b=t;}return a;}
static int k; static long n[MK]; static long N; static unsigned short *cnt; static long unc;
static int P; static long pp[12]; static int ex[12]; static long pw[12][24];
static int base[12][24]; static unsigned char *op; static int need[12][24];
static int dep[MK][12]; static int avail[MK+1][12][24];
static long capsum[MK+1]; static int pick[MK]; static long cl[MK];
static unsigned long long nodes; static int *hb;
static long Lp; static int skipped[MK];

static void add(long m,long c,int s){ for(long x=c;x<N;x+=m){ if(s>0){ if(cnt[x]++==0) unc--; } else { if(--cnt[x]==0) unc++; } } }
static long gain(long m,long c){ long g=0; for(long x=c;x<N;x+=m) if(!cnt[x]) g++; return g; }

static int rec(int i){
  nodes++;
  if(unc==0) return 1;
  if(i==k) return 0;
  if(capsum[i]<unc) return 0;
  for(int q=0;q<P;q++) for(int l=0;l<ex[q];l++) if(need[q][l]>avail[i][q][l]) return 0;
  if((nodes&7)==0 || unc*4<N){ /* refined capacity */
    long cap=0;
    for(int j=i;j<k && cap<unc;j++){ long m=n[j]; memset(hb,0,sizeof(int)*m); int b=0;
      for(long x=0;x<N;x++) if(!cnt[x]){ int h=++hb[x%m]; if(h>b)b=h; } cap+=b; }
    if(cap<unc) return 0;
  }
  long m=n[i];
  /* extension lemma: WLOG the chosen set contains every modulus of S dividing its lcm.
     So a skipped modulus may never divide the lcm of the chosen moduli. */
  long newL=Lp/gg(Lp,m)*m; int pickable=1;
  for(int j=0;j<i;j++) if(skipped[j] && newL%n[j]==0){ pickable=0; break; }
  int skippable = (Lp%m!=0);
  /* order classes by gain */
  long *gl=malloc(sizeof(long)*m*2); int ng=0;
  for(long c=0;c<m;c++){ long g=gain(m,c); if(g>0){ gl[2*ng]=g; gl[2*ng+1]=c; ng++; } }
  for(int a=1;a<ng;a++){ long g0=gl[2*a],c0=gl[2*a+1]; int b=a-1; while(b>=0&&gl[2*b]<g0){gl[2*b+2]=gl[2*b];gl[2*b+3]=gl[2*b+1];b--;} gl[2*b+2]=g0; gl[2*b+3]=c0; }
  for(int a=0;a<ng;a++){
    long c=gl[2*a+1];
    int okk=1; int ch[64][3]; int nch=0;
    for(int q=0;q<P&&okk;q++) for(int l=0;l<dep[i][q];l++){
      int node=base[q][l]+(int)(c%pw[q][l]); int d=(int)((c/pw[q][l])%pp[q]);
      if(d>op[node]){okk=0;break;}
      if(d==op[node]){ op[node]++; int del=(d==0)?(int)(pp[q]-1):-1; need[q][l]+=del; ch[nch][0]=node; ch[nch][1]=q*24+l; ch[nch][2]=del; nch++; }
    }
    if(okk && pickable){
      long oldL=Lp; Lp=newL;
      add(m,c,+1); pick[i]=1; cl[i]=c;
      if(rec(i+1)){ free(gl); return 1; }
      add(m,c,-1); pick[i]=0; Lp=oldL;
    }
    for(int s=0;s<nch;s++){ op[ch[s][0]]--; need[ch[s][1]/24][ch[s][1]%24]-=ch[s][2]; }
  }
  free(gl);
  if(!skippable) return 0;
  /* skip modulus i */
  pick[i]=0; skipped[i]=1;
  int r=rec(i+1);
  skipped[i]=0;
  return r;
}
static int cmp(const void*a,const void*b){long x=*(const long*)a,y=*(const long*)b;return (x>y)-(x<y);}
int main(void){
  char line[8192];
  while(fgets(line,sizeof line,stdin)){
    long s[MK]; int m=0; char*p=line,*e;
    for(;;){long v=strtol(p,&e,10); if(e==p)break; s[m++]=v; p=e;}
    if(!m) continue;
    int changed=1;
    while(changed && m>0){
      changed=0; long L=1; for(int i=0;i<m;i++) L=L/gg(L,s[i])*s[i];
      long r=L;
      for(long q=2;q<=r && !changed;q++){ if(r%q) continue; long w=1; while(r%q==0){r/=q;w*=q;}
        int c=0; for(int i=0;i<m;i++) if(s[i]%w==0) c++;
        if(c<q){ int t=0; for(int i=0;i<m;i++) if(s[i]%w) s[t++]=s[i]; m=t; changed=1; } }
    }
    nodes=0; int ans=0;
    if(m>0){
      qsort(s,m,sizeof(long),cmp);
      k=m; N=1; for(int i=0;i<k;i++){ n[i]=s[i]; N=N/gg(N,s[i])*s[i]; }
      long dens=0; for(int i=0;i<k;i++) dens+=N/n[i];
      if(dens>=N){
        P=0; { long r=N; for(long q=2;r>1;q++){ if(r%q) continue; pp[P]=q; ex[P]=0; while(r%q==0){r/=q;ex[P]++;} P++; } }
        int off=0; for(int q=0;q<P;q++){ pw[q][0]=1; for(int l=1;l<=ex[q];l++) pw[q][l]=pw[q][l-1]*pp[q]; for(int l=0;l<ex[q];l++){ base[q][l]=off; off+=(int)pw[q][l]; need[q][l]=0; } }
        op=calloc(off+1,1);
        for(int i=0;i<k;i++) for(int q=0;q<P;q++){ int b=0; long t=n[i]; while(t%pp[q]==0){t/=pp[q];b++;} dep[i][q]=b; }
        for(int q=0;q<P;q++) for(int l=0;l<ex[q];l++) avail[k][q][l]=0;
        for(int i=k-1;i>=0;i--) for(int q=0;q<P;q++) for(int l=0;l<ex[q];l++) avail[i][q][l]=avail[i+1][q][l]+(dep[i][q]>l);
        capsum[k]=0; for(int i=k-1;i>=0;i--) capsum[i]=capsum[i+1]+N/n[i];
        cnt=calloc(N,sizeof(unsigned short)); unc=N; hb=malloc(sizeof(int)*(N+1));
        Lp=1; for(int i=0;i<k;i++) skipped[i]=0;
        ans=rec(0);
        if(ans){ printf("1"); for(int i=0;i<k;i++) if(pick[i]) printf(" %ld:%ld",n[i],cl[i]); }
        free(cnt); free(hb); free(op);
      }
    }
    if(!ans) printf("0");
    printf(" | %llu\n",nodes); fflush(stdout);
  }
  return 0;
}
