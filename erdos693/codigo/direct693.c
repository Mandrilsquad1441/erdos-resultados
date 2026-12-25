// direct693.c -- independent check: for ONE n, mark every multiple of every d in (n,2n) inside [n, n^k]
// (segmented byte sieve) and scan for the largest difference of consecutive marked integers.
// usage: direct693 K n [n ...]      output: n a s   (s = smaller element of the first pair attaining a; -1 if none)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SEG (1u<<21)
static unsigned char seg[SEG];
int main(int argc,char**argv){ int K=atoi(argv[1]);
  for(int ai=2; ai<argc; ai++){ unsigned long long n=strtoull(argv[ai],0,10), top=1; for(int i=0;i<K;i++) top*=n;
    unsigned long long *nx=malloc(sizeof(unsigned long long)*(n+1)); // next multiple of d=n+1+j
    for(unsigned long long j=0;j+n+1<=2*n-1;j++) nx[j]=n+1+j;
    long long prev=-1, besta=0, bests=-1;
    for(unsigned long long lo=0; lo<=top; lo+=SEG){ unsigned long long hi=lo+SEG-1; if(hi>top) hi=top; memset(seg,0,SEG);
      for(unsigned long long j=0;j+n+1<=2*n-1;j++){ unsigned long long d=n+1+j, m=nx[j]; while(m<=hi){ seg[m-lo]=1; m+=d; } nx[j]=m; }
      for(unsigned long long m=lo; m<=hi; m++) if(seg[m-lo]){ if(prev>=0 && (long long)m-prev>besta){ besta=m-prev; bests=prev; } prev=m; } }
    printf("%llu %lld %lld\n",n,besta,bests); fflush(stdout); free(nx); }
  return 0; }
