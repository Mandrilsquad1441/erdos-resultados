// Checker 2 (independent of check1.py): up-closure (zeta) transform.
// upA[T]=1 iff some A-set is contained in T; upB[T] likewise. The pair is valid iff for every red set S:
// upA[complement of S] (an all-blue A-set) or upB[S] (an all-red B-set).
// Also does negative controls with --neg: delete each set in turn and count how many deletions break the pair.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int q,a,b,M,N; static unsigned A[5000],B[5000];
static unsigned char *ua,*ub;
static long bad(int skipA,int skipB){unsigned NP=1u<<q;memset(ua,0,NP);memset(ub,0,NP);
  for(int i=0;i<M;i++)if(i!=skipA)ua[A[i]]=1;for(int i=0;i<N;i++)if(i!=skipB)ub[B[i]]=1;
  for(int i=0;i<q;i++)for(unsigned T=0;T<NP;T++)if(T>>i&1){ua[T]|=ua[T^(1u<<i)];ub[T]|=ub[T^(1u<<i)];}
  long c=0;for(unsigned S=0;S<NP;S++)if(!ua[(NP-1)^S]&&!ub[S])c++;return c;}
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");if(!f||fscanf(f,"%d %d %d %d %d",&q,&a,&b,&M,&N)!=5)return 2;
  for(int i=0;i<M;i++){unsigned X=0;for(int j=0;j<a;j++){int c;if(fscanf(f,"%d",&c)!=1||c<0||c>=q||(X>>c&1))return 3;X|=1u<<c;}A[i]=X;}
  for(int i=0;i<N;i++){unsigned X=0;for(int j=0;j<b;j++){int c;if(fscanf(f,"%d",&c)!=1||c<0||c>=q||(X>>c&1))return 3;X|=1u<<c;}B[i]=X;}
  int extra;if(fscanf(f,"%d",&extra)==1)return 4;
  for(int i=0;i<M;i++)for(int j=0;j<i;j++)if(A[i]==A[j])return 5;for(int i=0;i<N;i++)for(int j=0;j<i;j++)if(B[i]==B[j])return 5;
  ua=malloc(1u<<q);ub=malloc(1u<<q);long c=bad(-1,-1);
  printf("%s: q=%d (%d,%d)-pair type (%d,%d): uncovered paintings = %ld -> %s\n",argv[1],q,a,b,M,N,c,c?"INVALID":"VALID");
  if(!c&&argc>2){int br=0;for(int i=0;i<M;i++)if(bad(i,-1))br++;for(int i=0;i<N;i++)if(bad(-1,i))br++;printf("  negative controls: %d of %d single deletions break the pair\n",br,M+N);}
  return c?1:0;}
