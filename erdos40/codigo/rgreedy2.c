/* randomized greedy for ordered r<=4 with a_k<=k^2: greedy up to k0, then at each step
   skip the smallest admissible candidate with probability p (at most s skips per step). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KMAX 700
#define NMAX (2*KMAX*KMAX+10)
static unsigned char r[NMAX], r0[NMAX];
static long A[KMAX+2], A0[KMAX+2];
static unsigned long long s_=88172645463325252ULL;
static double rnd(){ s_^=s_<<13; s_^=s_>>7; s_^=s_<<17; return (s_>>11)*(1.0/9007199254740992.0);}
static int ok(long x,int n){ if(r[2*x]>3) return 0; for(int i=0;i<n;i++) if(r[A[i]+x]>2) return 0; return 1;}
static void add(long x,int n){ for(int i=0;i<n;i++) r[A[i]+x]+=2; r[2*x]+=1; A[n]=x;}
int main(int c,char**v){ int k0=atoi(v[1]); double p=atof(v[2]); int T=atoi(v[3]); s_+=atoi(v[4]);
  int n=0; FILE*pf=fopen(v[5],"r"); long x;
  while(n<k0 && fscanf(pf,"%ld",&x)==1){ if(!ok(x,n)||x>(long)(n+1)*(n+1)){printf("bad prefix at %d\n",n+1);return 1;} add(x,n); n++; } fclose(pf); k0=n;
  memcpy(r0,r,NMAX); memcpy(A0,A,sizeof A);
  int best=0; long bestA[KMAX+2];
  for(int t=0;t<T;t++){ memcpy(r,r0,NMAX); memcpy(A,A0,sizeof A); int m=k0; long y=A[m-1]+1;
    for(;m<KMAX;m++){ long lim=(long)(m+1)*(m+1); long z=y; int found=0;
      while(z<=lim){ if(ok(z,m)){ if(rnd()<p){ z++; continue;} found=1; break;} z++; }
      if(!found) break; add(z,m); y=z+1; }
    if(m>best){best=m; memcpy(bestA,A,sizeof(long)*m); fprintf(stderr,"trial %d len %d\n",t,m);} }
  printf("k0=%d p=%g T=%d best=%d\n",k0,p,T,best);
  char fn[64]; sprintf(fn,"ils_%d_%g_%s.txt",k0,p,v[4]); FILE*f=fopen(fn,"w"); for(int i=0;i<best;i++) fprintf(f,"%ld\n",bestA[i]); fclose(f);
  return 0; }
