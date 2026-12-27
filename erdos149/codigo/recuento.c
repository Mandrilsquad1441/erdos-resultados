/* recuento.c — counts, for one n, the classes of connection sets S (up to multiplication by units)
   of circulants Circ(n,S) with more than B(D) edges ("non-trivial"), by degree D, and how many of
   them are connected (gcd(S,n)=1). No colouring: a third, independent count of the classes.
   Usage: recuento n   → one line: n total_nontrivial connected_nontrivial then D:classes:connected ... */
#include <stdio.h>
#include <stdlib.h>
static int g(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(int c,char**v){int n=atoi(v[1]),h=n/2,d,u;unsigned long long S,N=1ULL<<h;
  static long cls[70],con[70];long tc=0,tk=0;
  for(S=1;S<N;S++){int D=0,gg=n;for(d=1;d<=h;d++)if(S>>(d-1)&1){D+=(2*d==n)?1:2;gg=g(gg,d);}
    int B=(D&1)?(5*D*D-2*D+1)/4:5*D*D/4; if(n*D/2<=B)continue;
    int canon=1;
    for(u=2;u<n&&canon;u++){ if(g(u,n)!=1)continue; unsigned long long R=0;
      for(d=1;d<=h;d++)if(S>>(d-1)&1){int y=(int)((long)u*d%n);if(y>n-y)y=n-y;R|=1ULL<<(y-1);}
      if(R<S)canon=0;}
    if(!canon)continue; cls[D]++;tc++; if(gg==1){con[D]++;tk++;}
  }
  printf("%d %ld %ld",n,tc,tk);for(d=1;d<70;d++)if(cls[d])printf(" %d:%ld:%ld",d,cls[d],con[d]);printf("\n");return 0;}
