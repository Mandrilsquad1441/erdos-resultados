// Exhaustive Gray-code scan of ALL subsets of a W x H integer grid (W*H <= 31).
// For every subset size n: max over D>=1 of #triples with |det| = D. Prints table and one witness per n.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
int main(int argc,char**argv){
  int W=atoi(argv[1]),H=atoi(argv[2]),N=W*H; if(N>31)return 1;
  static int det[31][31][31]; int X[31],Y[31];
  for(int i=0;i<N;i++){X[i]=i%W;Y[i]=i/W;}
  int maxd=0;
  for(int p=0;p<N;p++)for(int a=0;a<N;a++)for(int b=0;b<N;b++){int d=(X[a]-X[p])*(Y[b]-Y[p])-(Y[a]-Y[p])*(X[b]-X[p]);if(d<0)d=-d;det[p][a][b]=d;if(d>maxd)maxd=d;}
  long hist[256]; memset(hist,0,sizeof hist);
  int best[32]; int bestD[32]; uint32_t wit[32]; long nbest[32];
  for(int i=0;i<=N;i++){best[i]=-1;bestD[i]=0;wit[i]=0;nbest[i]=0;}
  uint32_t set=0; int mem[31],k=0; int pos[31];
  uint64_t total=1ULL<<N;
  for(uint64_t g=1;g<total;g++){
    int p=__builtin_ctzll(g);
    if(set>>p&1){ // remove
      int i=pos[p]; mem[i]=mem[k-1]; pos[mem[i]]=i; k--; set^=1u<<p;
      for(int a=0;a<k;a++){int *row=det[p][mem[a]];for(int b=a+1;b<k;b++)hist[row[mem[b]]]--;}
    } else {
      for(int a=0;a<k;a++){int *row=det[p][mem[a]];for(int b=a+1;b<k;b++)hist[row[mem[b]]]++;}
      mem[k]=p;pos[p]=k;k++;set^=1u<<p;
    }
    int m=0,mD=0; for(int d=1;d<=maxd;d++) if(hist[d]>m){m=hist[d];mD=d;}
    if(m>best[k]){best[k]=m;bestD[k]=mD;wit[k]=set;nbest[k]=1;} else if(m==best[k]) nbest[k]++;
  }
  for(int n=3;n<=N;n++){printf("box=%dx%d n=%d max=%d D=%d subsets_attaining=%ld pts:",W,H,n,best[n],bestD[n],nbest[n]);
    for(int i=0;i<N;i++)if(wit[n]>>i&1)printf(" %d,%d",X[i],Y[i]);printf("\n");}
  return 0;}
