// structured search: p=origin with <=3 distance classes, q with <=4; other points in the <=24 cells (universe points only)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define MAXF 8
static int m,f,M; static int red[64][MAXF]; static int (*P)[MAXF]; static double *X,*Y; static uint32_t *T;
typedef struct {uint64_t h; uint32_t id;} HE; static HE *ht; static uint64_t hmask; static uint32_t nclass=0;
static uint32_t classof(long long *v){ uint64_t h=1469598103934665603ULL; for(int i=0;i<f;i++){h^=(uint64_t)v[i]+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2); h*=1099511628211ULL;} if(h==0)h=1; uint64_t k=h&hmask; while(ht[k].h){ if(ht[k].h==h) return ht[k].id; k=(k+1)&hmask;} ht[k].h=h; ht[k].id=nclass++; return ht[k].id; }
static int n,target,NA,KA,KB; static long long nstruct=0,nsub=0,nfound=0; static int bestD=0;
static int C[64],c; static int pidx,qidx;
static void evalsets(void){
  // points: C[0..c-1] plus p,q ; choose n-2 from C
  int tot=c+2; int pt[66]; pt[0]=pidx; pt[1]=qidx; for(int i=0;i<c;i++)pt[i+2]=C[i];
  static uint32_t ids[66*66]; int nid=0; static uint16_t L[66][66];
  for(int i=0;i<tot;i++)for(int j=0;j<tot;j++){ uint32_t t=T[(size_t)pt[i]*M+pt[j]]; int k; for(k=0;k<nid;k++) if(ids[k]==t)break; if(k==nid) ids[nid++]=t; L[i][j]=k; }
  int W=(nid+63)/64; int k=n-2; int comb[64]; for(int i=0;i<k;i++)comb[i]=i;
  while(1){
    nsub++;
    int sel[66]; sel[0]=0; sel[1]=1; for(int i=0;i<k;i++)sel[i+2]=comb[i]+2;
    uint64_t seen=0; int cnt[70]; memset(cnt,0,sizeof(int)*(n+1)); int d=0;
    for(int i=0;i<n;i++){ uint64_t bs[36]; for(int w=0;w<W;w++)bs[w]=0; int a=sel[i]; for(int j=0;j<n;j++){ if(j==i)continue; int id=L[a][sel[j]]; bs[id>>6]|=1ULL<<(id&63);} int r=0; for(int w=0;w<W;w++) r+=__builtin_popcountll(bs[w]); if(!cnt[r]){cnt[r]=1; d++;} }
    (void)seen;
    if(d>bestD){bestD=d; fprintf(stderr,"best D=%d\n",d);}
    if(d>=target){ nfound++; printf("D=%d n=%d m=%d :",d,n,m); for(int i=0;i<n;i++){ printf(" ["); for(int j=0;j<f;j++)printf("%d%s",P[pt[sel[i]]][j],j<f-1?",":""); printf("]"); } printf("\n"); fflush(stdout); }
    int i=k-1; while(i>=0 && comb[i]==c-k+i) i--; if(i<0)break; comb[i]++; for(int j=i+1;j<k;j++)comb[j]=comb[j-1]+1;
  }
}
int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"struct univ n target [KA KB maxfound]\n");return 1;}
  FILE*fp=fopen(argv[1],"r"); n=atoi(argv[2]); target=atoi(argv[3]); KA=argc>4?atoi(argv[4]):3; KB=argc>5?atoi(argv[5]):4; long long maxfound=argc>6?atoll(argv[6]):50;
  if(fscanf(fp,"%d %d %d",&m,&f,&M)!=3)return 1;
  for(int k=0;k<m;k++)for(int j=0;j<f;j++)fscanf(fp,"%d",&red[k][j]);
  P=malloc(sizeof(int[MAXF])*M); X=malloc(8*M);Y=malloc(8*M);
  for(int i=0;i<M;i++){for(int j=0;j<f;j++)fscanf(fp,"%d",&P[i][j]); fscanf(fp,"%lf %lf",&X[i],&Y[i]);} fclose(fp);
  uint64_t hs=1; while(hs<(uint64_t)M*M) hs<<=1; if(hs>(1ULL<<26)) hs=1ULL<<26; hmask=hs-1; ht=calloc(hs,sizeof(HE)); T=malloc((size_t)M*M*4);
  for(int a=0;a<M;a++)for(int b=a;b<M;b++){ int d[MAXF]; long long v[MAXF]; for(int i=0;i<f;i++){d[i]=P[a][i]-P[b][i]; v[i]=0;}
    for(int i=0;i<f;i++) if(d[i]) for(int j=0;j<f;j++) if(d[j]){ int k=((i-j)%m+m)%m; long long cc=(long long)d[i]*d[j]; for(int t=0;t<f;t++) v[t]+=cc*red[k][t]; }
    uint32_t id=classof(v); T[(size_t)a*M+b]=id; T[(size_t)b*M+a]=id; }
  pidx=-1; for(int i=0;i<M;i++){int z=1; for(int j=0;j<f;j++) if(P[i][j]) z=0; if(z) pidx=i;}
  // a-classes from p
  int *aidx=malloc(4*nclass); for(uint32_t i=0;i<nclass;i++)aidx[i]=-1; NA=0; int *acls=malloc(4*M);
  for(int x=0;x<M;x++){ if(x==pidx){acls[x]=-1;continue;} uint32_t t=T[(size_t)pidx*M+x]; if(aidx[t]<0)aidx[t]=NA++; acls[x]=aidx[t]; }
  int *acnt=calloc(NA,4); for(int x=0;x<M;x++) if(x!=pidx) acnt[acls[x]]++;
  int **alist=malloc(sizeof(int*)*NA); int *afill=calloc(NA,4); for(int a=0;a<NA;a++)alist[a]=malloc(4*acnt[a]); for(int x=0;x<M;x++) if(x!=pidx) alist[acls[x]][afill[acls[x]]++]=x;
  fprintf(stderr,"M=%d classes=%u NA=%d\n",M,nclass,NA);
  int *bstamp=calloc(nclass,4), *bcount=calloc(nclass,4); int stamp=0;
  double secang=M_PI/m+1e-9;
  for(qidx=0;qidx<M;qidx++){ if(qidx==pidx)continue; double ang=atan2(Y[qidx],X[qidx]); if(ang<-1e-9||ang>secang)continue;
    int tri[8];
    // enumerate KA-subsets of a-classes (KA<=3 hard-coded loops via recursion)
    int idx[8]; int depth=0; idx[0]=0;
    // iterative combination enumeration
    for(int i=0;i<KA;i++)idx[i]=i;
    while(1){
      // gather points
      stamp++; int blist[256]; int nb=0; int pts[256]; int np=0;
      for(int t=0;t<KA;t++){ int a=idx[t]; for(int u=0;u<acnt[a];u++){ int x=alist[a][u]; if(x==qidx)continue; if(np<256)pts[np++]=x; uint32_t b=T[(size_t)qidx*M+x]; if(bstamp[b]!=stamp){bstamp[b]=stamp;bcount[b]=0; if(nb<256)blist[nb++]=b;} bcount[b]++; } }
      if(np>=n-2){
        // sort blist by count desc
        for(int i=1;i<nb;i++){int v=blist[i]; int j=i; while(j>0 && bcount[blist[j-1]]<bcount[v]){blist[j]=blist[j-1];j--;} blist[j]=v;}
        int top=0; for(int i=0;i<KB&&i<nb;i++)top+=bcount[blist[i]];
        if(top>=n-2){
          // enumerate KB-subsets of b's with sum>=n-2 (indices increasing in sorted order)
          int bi[8]; for(int i=0;i<KB;i++)bi[i]=i;
          if(nb>=KB) while(1){
            int s=0; for(int i=0;i<KB;i++)s+=bcount[blist[bi[i]]];
            if(s>=n-2){ nstruct++; c=0; for(int i=0;i<np;i++){ uint32_t b=T[(size_t)qidx*M+pts[i]]; int ok=0; for(int k=0;k<KB;k++) if(blist[bi[k]]==(int)b) ok=1; if(ok) C[c++]=pts[i]; } evalsets(); if(nfound>=maxfound){fprintf(stderr,"maxfound\n");goto done;} }
            // next combination with pruning: since sorted desc, if s<n-2 with the lexicographically minimal tail, advancing last index only lowers s
            int i=KB-1;
            if(s<n-2){ // find position to bump: bumping the last index decreases; so bump earlier one
              // minimal: move to next prefix
              i=KB-2; 
              // check whether tail was at its minimum (consecutive): if not, the earlier attempt with same prefix had bigger sum; skip rest of this prefix level
              while(i>=0){ // set tail consecutive after bumping i
                if(bi[i]<nb-KB+i) break; i--; }
              if(i<0)break; bi[i]++; for(int j=i+1;j<KB;j++)bi[j]=bi[j-1]+1; 
              // if even consecutive tail fails and i==... loop continues naturally
              // termination guard: if first index's best sum fails, stop
              int s0=0; for(int k=0;k<KB;k++)s0+=bcount[blist[bi[0]+k<nb?bi[0]+k:nb-1]]; if(s0<n-2)break;
              continue; }
            while(i>=0 && bi[i]==nb-KB+i) i--; if(i<0)break; bi[i]++; for(int j=i+1;j<KB;j++)bi[j]=bi[j-1]+1;
          }
        }
      }
      int i=KA-1; while(i>=0 && idx[i]==NA-KA+i) i--; if(i<0)break; idx[i]++; for(int j=i+1;j<KA;j++)idx[j]=idx[j-1]+1;
    }
    (void)tri;(void)depth;
  }
done:
  fprintf(stderr,"structures=%lld subsets=%lld found=%lld bestD=%d\n",nstruct,nsub,nfound,bestD);
  return 0;
}
