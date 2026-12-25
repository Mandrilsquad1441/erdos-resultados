// Weighted local search for (a,b)-pairs of type (M,N) on q colours.
// Painting = red mask S. A-set X (|X|=a) covers S iff X&S==0 (X all blue). B-set Y (|Y|=b) covers S iff Y subset S (all red).
// usage: ls q a b M N seed maxsteps shrink(0 none,1 shrink N,2 shrink M) outprefix [initfile]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
static uint64_t rs[2]; static int CMAX=60; static double biasA=1.0;
static inline uint64_t rnd(void){uint64_t s1=rs[0],s0=rs[1];rs[0]=s0;s1^=s1<<23;rs[1]=s1^s0^(s1>>17)^(s0>>26);return rs[1]+s0;}
static int q,a,b,M,N; static uint32_t NP,FULL;
static uint16_t *cnt; static uint32_t *w; static uint32_t *ulist; static int32_t *upos; static uint32_t nu; 
#define MAXS 4096
static uint32_t A[MAXS],B[MAXS]; static long long tabA[MAXS],tabB[MAXS];
static inline void uadd(uint32_t S){upos[S]=nu;ulist[nu++]=S;}
static inline void udel(uint32_t S){int p=upos[S];uint32_t L=ulist[--nu];ulist[p]=L;upos[L]=p;upos[S]=-1;}
static uint32_t *xid; static uint64_t lossv[2*MAXS+2];
static inline void cov_add(uint32_t S,uint32_t id){uint16_t c=cnt[S]++; if(c==0){udel(S);lossv[id]+=w[S];} else if(c==1){lossv[xid[S]]-=w[S];} xid[S]^=id;}
static inline void cov_del(uint32_t S,uint32_t id){uint16_t c=--cnt[S]; xid[S]^=id; if(c==0){uadd(S);lossv[id]-=w[S];} else if(c==1){lossv[xid[S]]+=w[S];}}
static void addA(uint32_t X,uint32_t id){uint32_t c=FULL&~X;uint32_t s=c;for(;;){cov_add(s,id);if(!s)break;s=(s-1)&c;}}
static void delA(uint32_t X,uint32_t id){uint32_t c=FULL&~X;uint32_t s=c;for(;;){cov_del(s,id);if(!s)break;s=(s-1)&c;}}
static void addB(uint32_t Y,uint32_t id){uint32_t c=FULL&~Y;uint32_t s=c;for(;;){cov_add(s|Y,id);if(!s)break;s=(s-1)&c;}}
static void delB(uint32_t Y,uint32_t id){uint32_t c=FULL&~Y;uint32_t s=c;for(;;){cov_del(s|Y,id);if(!s)break;s=(s-1)&c;}}
static uint64_t gainA(uint32_t X){uint64_t g=0; if(nu<(1u<<(q-a))){for(uint32_t i=0;i<nu;i++)if(!(ulist[i]&X))g+=w[ulist[i]];return g;}
  uint32_t c=FULL&~X;uint32_t s=c;for(;;){if(cnt[s]==0)g+=w[s];if(!s)break;s=(s-1)&c;}return g;}
static uint64_t gainB(uint32_t Y){uint64_t g=0; if(nu<(1u<<(q-b))){for(uint32_t i=0;i<nu;i++)if((ulist[i]&Y)==Y)g+=w[ulist[i]];return g;}
  uint32_t c=FULL&~Y;uint32_t s=c;for(;;){uint32_t S=s|Y;if(cnt[S]==0)g+=w[S];if(!s)break;s=(s-1)&c;}return g;}
#define IDA(i) ((uint32_t)(i)+1)
#define IDB(i) ((uint32_t)(MAXS+(i)+1))
static uint32_t randsub(uint32_t mask,int k){ // random k-subset of mask
  int bits[32],n=0;for(int i=0;i<q;i++)if(mask>>i&1)bits[n++]=i;
  uint32_t r=0;for(int i=0;i<k;i++){int j=i+rnd()%(n-i);int t=bits[i];bits[i]=bits[j];bits[j]=t;r|=1u<<bits[i];}return r;}
static int inA(uint32_t X){for(int i=0;i<M;i++)if(A[i]==X)return 1;return 0;}
static int inB(uint32_t X){for(int i=0;i<N;i++)if(B[i]==X)return 1;return 0;}
static void dump(const char*pre){char fn[512];snprintf(fn,512,"%s_q%d_a%d_b%d_M%d_N%d.txt",pre,q,a,b,M,N);FILE*f=fopen(fn,"w");
  fprintf(f,"%d %d %d %d %d\n",q,a,b,M,N);
  for(int i=0;i<M;i++){for(int j=0;j<q;j++)if(A[i]>>j&1)fprintf(f,"%d ",j);fprintf(f,"\n");}
  for(int i=0;i<N;i++){for(int j=0;j<q;j++)if(B[i]>>j&1)fprintf(f,"%d ",j);fprintf(f,"\n");}fclose(f);
  printf("FOUND q=%d (%d,%d) type (%d,%d) sum %d -> %s\n",q,a,b,M,N,M+N,fn);fflush(stdout);}
int main(int argc,char**argv){
  if(argc<10){fprintf(stderr,"usage\n");return 1;}
  q=atoi(argv[1]);a=atoi(argv[2]);b=atoi(argv[3]);M=atoi(argv[4]);N=atoi(argv[5]);uint64_t seed=atoll(argv[6]);long long maxsteps=atoll(argv[7]);int shrink=atoi(argv[8]);const char*pre=argv[9]; if(getenv("CMAX"))CMAX=atoi(getenv("CMAX")); if(getenv("BIASA"))biasA=atof(getenv("BIASA"));
  rs[0]=seed*0x9E3779B97F4A7C15ULL+1;rs[1]=seed^0xD1B54A32D192ED03ULL;for(int i=0;i<20;i++)rnd();
  NP=1u<<q;FULL=NP-1;cnt=calloc(NP,2);w=malloc(NP*4);ulist=malloc(NP*4);upos=malloc(NP*4);xid=calloc(NP,4);
  for(uint32_t s=0;s<NP;s++){w[s]=1;upos[s]=nu;ulist[nu++]=s;}
  if(argc>10){FILE*f=fopen(argv[10],"r");int q0,a0,b0,M0,N0;fscanf(f,"%d %d %d %d %d",&q0,&a0,&b0,&M0,&N0);
    for(int i=0;i<M0;i++){uint32_t X=0;for(int j=0;j<a0;j++){int c;fscanf(f,"%d",&c);X|=1u<<c;} if(i<M)A[i]=X;}
    for(int i=0;i<N0;i++){uint32_t X=0;for(int j=0;j<b0;j++){int c;fscanf(f,"%d",&c);X|=1u<<c;} if(i<N)B[i]=X;}
    for(int i=M0;i<M;i++)A[i]=randsub(FULL,a);for(int i=N0;i<N;i++)B[i]=randsub(FULL,b);fclose(f);
  } else {for(int i=0;i<M;i++)A[i]=randsub(FULL,a);for(int i=0;i<N;i++)B[i]=randsub(FULL,b);}
  for(int i=0;i<M;i++)addA(A[i],IDA(i));for(int i=0;i<N;i++)addB(B[i],IDB(i));
  uint32_t best=nu;long long laststep=0;int T=12;
  for(long long step=1;step<=maxsteps;step++){
    if(nu==0){dump(pre);
      if(shrink==0)return 0;
      if(shrink==1){if(N<=1)return 0;int bi=0;uint64_t bl=~0ULL;for(int i=0;i<N;i++){uint64_t l=lossv[IDB(i)];if(l<bl){bl=l;bi=i;}}
        delB(B[bi],IDB(bi)); if(bi!=N-1){uint32_t Y=B[N-1];delB(Y,IDB(N-1));B[bi]=Y;addB(Y,IDB(bi));} N--;}
      else {if(M<=1)return 0;int bi=0;uint64_t bl=~0ULL;for(int i=0;i<M;i++){uint64_t l=lossv[IDA(i)];if(l<bl){bl=l;bi=i;}}
        delA(A[bi],IDA(bi)); if(bi!=M-1){uint32_t Y=A[M-1];delA(Y,IDA(M-1));A[bi]=Y;addA(Y,IDA(bi));} M--;}
      for(uint32_t s=0;s<NP;s++)if(cnt[s]==0)w[s]=1; best=nu;laststep=step;continue;}

    uint32_t S=ulist[rnd()%nu];int pr=__builtin_popcount(S),pb=q-pr;
    int canA=(pb>=a)&&M>0,canB=(pr>=b)&&N>0;if(!canA&&!canB){fprintf(stderr,"uncoverable painting\n");return 2;}
    uint32_t bc=0;uint64_t bg=0;int bside=-1;double bscore=-1;
    { // enumerate candidates: all a-subsets of ~S and b-subsets of S if few, else sample
      for(int side=0;side<2;side++){ if(side==0&&!canA)continue; if(side==1&&!canB)continue;
        uint32_t mask=side==0?(FULL&~S):S; int k=side==0?a:b; int n=__builtin_popcount(mask);
        double comb=1;for(int i=0;i<k;i++)comb=comb*(n-i)/(i+1);
        if(comb<=CMAX){ int bits[32],m=0;for(int i=0;i<q;i++)if(mask>>i&1)bits[m++]=i;
          int idx[32];for(int i=0;i<k;i++)idx[i]=i;
          for(;;){uint32_t X=0;for(int i=0;i<k;i++)X|=1u<<bits[idx[i]];
            if(!(side==0?inA(X):inB(X))){uint64_t g=side==0?gainA(X):gainB(X);double sc=(double)g*(side==0?biasA:1.0);
              if(sc>bscore||(sc==bscore&&(rnd()%3==0))){bscore=sc;bc=X;bg=g;bside=side;}}
            int i=k-1;while(i>=0&&idx[i]==m-k+i)i--; if(i<0)break; idx[i]++;for(int j=i+1;j<k;j++)idx[j]=idx[j-1]+1;}
        } else for(int t=0;t<CMAX;t++){uint32_t X=randsub(mask,k);if(side==0?inA(X):inB(X))continue;uint64_t g=side==0?gainA(X):gainB(X);double sc=(double)g*(side==0?biasA:1.0);
              if(sc>bscore||(sc==bscore&&(rnd()%3==0))){bscore=sc;bc=X;bg=g;bside=side;}}
      }}
    if(bside<0)continue;
    uint64_t bl=~0ULL;int bi=-1;
    if(bside==0){for(int i=0;i<M;i++){if(tabA[i]>step)continue;uint64_t l=lossv[IDA(i)];if(l<bl||(l==bl&&(rnd()&1))){bl=l;bi=i;}}
      if(bi<0)continue; delA(A[bi],IDA(bi));A[bi]=bc;addA(bc,IDA(bi));tabA[bi]=step+3+rnd()%5;}
    else{for(int i=0;i<N;i++){if(tabB[i]>step)continue;uint64_t l=lossv[IDB(i)];if(l<bl||(l==bl&&(rnd()&1))){bl=l;bi=i;}}
      if(bi<0)continue; delB(B[bi],IDB(bi));B[bi]=bc;addB(bc,IDB(bi));tabB[bi]=step+3+rnd()%5;}
    if(bl>=bg){for(uint32_t i=0;i<nu;i++)w[ulist[i]]++;}
    if(nu<best){best=nu;laststep=step;}
    if((step&0xFFFF)==0){printf("step %lld type (%d,%d) nu=%u best=%u\n",step,M,N,nu,best);fflush(stdout);}
    if(step-laststep>3000000){ // restart weights
      best=nu;laststep=step;}
  }
  printf("END type (%d,%d) nu=%u best=%u\n",M,N,nu,best);
  return 0;}
