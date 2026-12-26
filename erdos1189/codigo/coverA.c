/* coverA.c -- decide whether a finite set S of distinct moduli admits a covering
   of the integers (one residue class per modulus).  Program A (lane W12-03).
   Facts used (proofs in the write-up):
   (R) top-power reduction: if fewer than p moduli are divisible by the top power
       p^e of p in lcm(S), dropping them does not change coverability;
   (F) if S covers, some irredundant subcover S' exists; with t = lcm(S') every
       modulus of S dividing t can be given a class without opening new nodes, and
       in the p-adic digit tree of every prime p each node through which some class
       passes deeper has all p digits used by such classes ("full nodes");
   (Y) digit relabelling at every node of every p-adic tree is a symmetry, so new
       digits may be opened in the order 0,1,2,... along the fixed modulus order.
   So: S covers iff for some t | lcm(S) the moduli of S dividing t (lcm exactly t)
   cover Z/t with all of them assigned, under (Y) and the full-node count bound.
   Search: moduli in increasing order, uncovered set as bitset, capacity bound
   sum of best possible coverage of the remaining moduli.
   Input: one set per line.  Output: "1 m:a ..." witness (classes of the period-t
   search; other moduli may take any class) or "0", then " | nodes". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXK 80
typedef uint64_t u64;
static long gcdl(long a,long b){while(b){long t=a%b;a=b;b=t;}return a;}
static long lpf(long n){long r=1;for(long p=2;p*p<=n;p++)while(n%p==0){n/=p;r=p;}if(n>1)r=n;return r;}
static int ORDER=0;
static int cmpl(const void*a,const void*b){long x=*(const long*)a,y=*(const long*)b;
  if(ORDER==1){long px=lpf(x),py=lpf(y); if(px!=py) return px<py?-1:1;}
  return x<y?-1:x>y;}

static int K; static long mods[MAXK]; static long T; static int nw;
static u64 *mask[MAXK]; static u64 *stk;
static int np; static long pr[16]; static int pe[16]; static long ppow[16][32];
static int nodeoff[16][32]; static unsigned char *used;
static int vp[MAXK][16];
static int missing[16][32];       /* digits still needed at level l of prime q */
static int capable[MAXK+1][16][32]; /* # moduli j>=i with v_q(n_j) > l */
static int res[MAXK];
static unsigned long long nodes;
static int *hist;

static int dfs(int i,int cnt){
  nodes++;
  if(cnt==0) return 1;
  if(i==K) return 0;
  u64 *U=stk+(long)i*nw, *V=U+nw;
  /* full-node feasibility */
  for(int q=0;q<np;q++) for(int l=0;l<pe[q];l++) if(missing[q][l]>capable[i][q][l]) return 0;
  /* capacity: best coverage of each remaining modulus j>i */
  int need=cnt;
  for(int j=K-1;j>i && need>0;j--){
    long n=mods[j]; int best=0;
    memset(hist,0,sizeof(int)*n);
    for(int w=0;w<nw;w++){ u64 b=U[w]; while(b){ int z=__builtin_ctzll(b); b&=b-1; long x=((long)w<<6)+z; int h=++hist[x%n]; if(h>best)best=h; } }
    need-=best;
  }
  long n=mods[i];
  if(need>T/n) return 0;
  memset(hist,0,sizeof(int)*n);
  for(int w=0;w<nw;w++){ u64 b=U[w]; while(b){ int z=__builtin_ctzll(b); b&=b-1; long x=((long)w<<6)+z; hist[x%n]++; } }
  int *ca=malloc(sizeof(int)*n), nc=0;
  for(long a=0;a<n;a++) if(hist[a]>=need && hist[a]>=0) ca[nc++]=(int)a;
  /* sort by coverage desc */
  for(int x=1;x<nc;x++){int ta=ca[x],y=x-1;while(y>=0&&hist[ca[y]]<hist[ta]){ca[y+1]=ca[y];y--;}ca[y+1]=ta;}
  int cov[4096]; for(int x=0;x<nc;x++) cov[x]=hist[ca[x]];
  for(int x=0;x<nc;x++){
    long a=ca[x];
    /* symmetry + full-node bookkeeping */
    int opened[64],nop=0,ok=1; int chg[64][3]; int nch=0;
    for(int q=0;q<np && ok;q++){
      long p=pr[q];
      for(int l=0;l<vp[i][q];l++){
        int node=nodeoff[q][l]+(int)(a%ppow[q][l]); int d=(int)((a/ppow[q][l])%p);
        int u=used[node];
        if(d>u){ok=0;break;}
        if(d==u){ used[node]++; opened[nop++]=node;
          int delta=(u==0)?(int)(p-1):-1; missing[q][l]+=delta; chg[nch][0]=q;chg[nch][1]=l;chg[nch][2]=delta;nch++; }
      }
    }
    if(ok){
      const u64*M=mask[i]+a*nw;
      for(int w=0;w<nw;w++) V[w]=U[w]&~M[w];
      res[i]=(int)a;
      if(dfs(i+1,cnt-cov[x])){free(ca);return 1;}
    }
    for(int s=0;s<nop;s++) used[opened[s]]--;
    for(int s=0;s<nch;s++) missing[chg[s][0]][chg[s][1]]-=chg[s][2];
  }
  free(ca);
  return 0;
}

static long lcmset(long*S,int s){long L=1;for(int i=0;i<s;i++)L=L/gcdl(L,S[i])*S[i];return L;}

static int search_t(long *S,int s,long t){
  long A[MAXK]; int k=0;
  for(int i=0;i<s;i++) if(t%S[i]==0) A[k++]=S[i];
  if(k==0||lcmset(A,k)!=t) return 0;
  long tot=0; for(int i=0;i<k;i++) tot+=t/A[i];
  if(tot<t) return 0;
  K=k; T=t; nw=(int)((T+63)/64);
  for(int i=0;i<K;i++) mods[i]=A[i];
  np=0; { long r=T; for(long p=2;r>1;p++){ if(r%p)continue; pr[np]=p; pe[np]=0; while(r%p==0){r/=p;pe[np]++;} np++; } }
  int off=0; int zn=0;
  for(int q=0;q<np;q++){ ppow[q][0]=1; for(int l=1;l<=pe[q];l++) ppow[q][l]=ppow[q][l-1]*pr[q];
    for(int l=0;l<pe[q];l++){ nodeoff[q][l]=off; off+=(int)ppow[q][l]; } zn+=pe[q]*(int)(pr[q]-1); }
  if(K<=zn) return 0;   /* Znam-Simpson: an irredundant cover with lcm t needs > sum alpha(p-1) classes */
  for(int i=0;i<K;i++) for(int q=0;q<np;q++){ int b=0; long m=mods[i]; while(m%pr[q]==0){m/=pr[q];b++;} vp[i][q]=b; }
  for(int q=0;q<np;q++) for(int l=0;l<pe[q];l++){ capable[K][q][l]=0; missing[q][l]=0; }
  for(int i=K-1;i>=0;i--) for(int q=0;q<np;q++) for(int l=0;l<pe[q];l++) capable[i][q][l]=capable[i+1][q][l]+(vp[i][q]>l);
  for(int q=0;q<np;q++) for(int l=0;l<pe[q];l++) if(capable[0][q][l]<pr[q]) return 0;
  used=calloc(off+1,1);
  for(int i=0;i<K;i++){
    mask[i]=calloc((size_t)mods[i]*nw,sizeof(u64));
    for(long a=0;a<mods[i];a++){ u64*M=mask[i]+a*nw; for(long x=a;x<T;x+=mods[i]) M[x>>6]|=1ULL<<(x&63); }
  }
  stk=calloc((size_t)(K+2)*nw,sizeof(u64));
  for(long x=0;x<T;x++) stk[x>>6]|=1ULL<<(x&63);
  hist=malloc(sizeof(int)*4096);
  int r=dfs(0,(int)T);
  for(int i=0;i<K;i++) free(mask[i]);
  free(stk); free(used); free(hist);
  return r;
}

static int covers(long *in,int k){
  long S[MAXK]; int s=k; memcpy(S,in,sizeof(long)*k);
  for(;;){
    long L=lcmset(S,s), r=L; int changed=0;
    for(long p=2;r>1 && !changed;p++){
      if(r%p) continue;
      long q=1; while(r%p==0){r/=p;q*=p;}
      int c=0; for(int i=0;i<s;i++) if(S[i]%q==0) c++;
      if(c<p){ int j=0; for(int i=0;i<s;i++) if(S[i]%q) S[j++]=S[i]; s=j; changed=1; }
    }
    if(!changed) break;
  }
  if(s==0) return 0;
  qsort(S,s,sizeof(long),cmpl);
  long L=lcmset(S,s);
  for(long t=2;t<=L;t++) if(L%t==0){ unsigned long long n0=nodes; int rr=search_t(S,s,t); if(getenv("VERB")&&nodes>n0+1000) fprintf(stderr,"  t=%ld nodes=%llu r=%d\n",t,nodes-n0,rr); if(rr) return 1;}
  return 0;
}

int main(void){
  char line[8192]; if(getenv("ORDER")) ORDER=atoi(getenv("ORDER"));
  while(fgets(line,sizeof line,stdin)){
    long in[MAXK]; int k=0; char*p=line; char*e;
    for(;;){ long v=strtol(p,&e,10); if(e==p) break; in[k++]=v; p=e; }
    if(k==0) continue;
    nodes=0;
    int r=covers(in,k);
    if(r){ printf("1"); for(int i=0;i<K;i++) printf(" %ld:%d",mods[i],res[i]); }
    else printf("0");
    printf(" | %llu\n",nodes); fflush(stdout);
  }
  return 0;
}
