/* brute.c -- literal check: enumerates all 2^(n-1) colourings of {1..n} with colour(1)=0 and counts the
   monochromatic k-APs of each one from the definition. Prints n and the minimum.  Usage: brute k n_from n_to */
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){ int k=atoi(argv[1]),a=atoi(argv[2]),b=atoi(argv[3]);
  for(int n=a;n<=b;n++){ int best=1<<30;
    for(unsigned long long m=0;m<(1ULL<<(n-1));m++){ unsigned long long w=m<<1; int cnt=0; /* bit i-1 = colour of i */
      for(int d=1;(k-1)*d<n&&cnt<best;d++) for(int s=0;s+(k-1)*d<n;s++){ int v=(w>>s)&1, j=1; while(j<k&&(int)((w>>(s+j*d))&1)==v) j++; if(j==k) cnt++; }
      if(cnt<best) best=cnt; }
    printf("%d %d\n",n,best); fflush(stdout); }
  return 0; }
