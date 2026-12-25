#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){ uint64_t lim=strtoull(argv[2],0,10); FILE*f=fopen(argv[1],"r"); unsigned long long n; uint64_t h=14695981039346656037ULL; size_t c=0;
 while(fscanf(f,"%llu",&n)==1){ if(n>lim) break; for(int b=0;b<8;b++){ h^=((uint64_t)n>>(8*b))&0xff; h*=1099511628211ULL;} c++; }
 printf("n<=%llu count=%zu fnv1a64=%016llx\n",(unsigned long long)lim,c,(unsigned long long)h); return 0; }
