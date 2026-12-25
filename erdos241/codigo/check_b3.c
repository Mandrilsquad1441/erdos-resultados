// Independent checker (C): for each line "k span : a1..ak", verify B_3 by sorting all multiset 3-sums
// and checking adjacent entries differ (different method from the Python set-based checker).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int cmpl(const void*a,const void*b){long x=*(const long*)a,y=*(const long*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); char line[1<<16]; int n=0,bad=0;
  while(fgets(line,sizeof line,f)){
    if(line[0]=='#'||line[0]=='\n') continue;
    int k; long span; char *c=strchr(line,':'); if(!c) continue; if(sscanf(line,"%d %ld",&k,&span)!=2) continue;
    long A[256]; int m=0; char*p=c+1; char*e; while(1){ long v=strtol(p,&e,10); if(e==p) break; A[m++]=v; p=e; }
    n++; int ok=(m==k);
    qsort(A,m,sizeof(long),cmpl); if(A[0]!=0||A[m-1]!=span) ok=0; for(int i=1;i<m;i++) if(A[i]==A[i-1]) ok=0;
    long cnt=(long)m*(m+1)*(m+2)/6; long *S=malloc(sizeof(long)*cnt); long t=0;
    for(int i=0;i<m;i++)for(int j=i;j<m;j++)for(int l=j;l<m;l++) S[t++]=A[i]+A[j]+A[l];
    qsort(S,t,sizeof(long),cmpl); for(long i=1;i<t;i++) if(S[i]==S[i-1]){ok=0;break;}
    free(S); if(!ok){bad++; printf("FAIL k=%d span=%ld\n",k,span);} }
  printf("checked %d sets, failures %d\n",n,bad); return bad!=0;
}
