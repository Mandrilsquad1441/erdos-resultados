// Erdos 124 (BEGL form): largest integer not a sum of distinct powers d^e, d in D, e>=k
// (multiset convention: equal values coming from different bases are different elements).
// usage: solve k Lbits d1 d2 ... dr
// Takes the m smallest elements with ceil(S_m/2) <= L, computes all subset sums <= L by shift-OR,
// prints T' = largest non-representable n <= floor(S_m/2), and the data needed for the induction.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
static int cmp(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  int k=atoi(argv[1]); u64 L=strtoull(argv[2],0,10); int r=argc-3; u64 el[4096]; int ne=0;
  for(int i=0;i<r;i++){u64 d=strtoull(argv[3+i],0,10); u64 p=1; for(int e=0;e<k;e++)p*=d;
    while(p<= (u64)4e18/d && p<=8*L+100000){el[ne++]=p;p*=d;} el[ne++]=p; }
  qsort(el,ne,sizeof(u64),cmp);
  // choose m
  u64 S=0; int m=0; while(m<ne && (S+el[m]+1)/2<=L){S+=el[m];m++;}
  if(m>=ne-r){fprintf(stderr,"element list too short\n");return 2;}
  u64 W=L/64+2; u64*b=calloc(W,8); b[0]=1;
  for(int i=0;i<m;i++){u64 a=el[i]; if(a>L) continue; u64 ws=a/64; int bs=a%64;
    for(u64 w=W-1;;w--){ if(w>=ws){u64 v=b[w-ws]<<bs; if(bs&&w>ws) v|=b[w-ws-1]>>(64-bs); b[w]|=v;} if(w==0)break; }
  }
  u64 half=S/2; u64 T=0; int found=0; u64 cnt=0;
  for(u64 n=half;;n--){ if(!((b[n/64]>>(n%64))&1)){ if(!found){T=n;found=1;} cnt++; } if(n==0)break; }
  // cnt = number of non-representable n in [0, S/2] (using the first m elements only)
  printf("D=");for(int i=0;i<r;i++)printf("%s%s",argv[3+i],i<r-1?",":"");
  printf(" k=%d m=%d a_m=%llu S_m=%llu T=%llu next=%llu nonrep_le_half=%llu ok_next_gt_T=%d ok_step=%d\n",k,m,el[m-1],S,T,el[m],cnt,el[m]>T,(el[m]+2*(T+1)<=S+1));
  return 0;}
