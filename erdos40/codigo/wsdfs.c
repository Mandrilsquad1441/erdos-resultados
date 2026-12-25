// Exhaustive DFS: weak Sidon sets 0<=a_1<...<a_L with a_k <= f(k)=floor(k^2*num/den).
// Weak Sidon: all sums a_i+a_j (i<j) distinct. Reports, for each length, the number of such sets
// (all a_1>=0, no normalisation) and the maximum length reached.
// Brute force: adding x is allowed iff for every i, x+a_i is not already an off-diagonal sum.
#include <stdio.h>
#include <stdlib.h>
#define MAXS 20000
static int sumcnt[2*MAXS];  // number of off-diagonal pairs with that sum
static int a[200]; static long cnt[200]; static int L, num, den, maxlen=0;
static long f(int k){ return (long)k*k*num/den; }
static void rec(int k){ // k elements placed
  cnt[k]++; if(k>maxlen) maxlen=k; if(k==L) return;
  long lo = k? a[k-1]+1 : 0; long hi=f(k+1);
  for(long x=lo; x<=hi; x++){
    int ok=1;
    for(int i=0;i<k;i++) if(sumcnt[x+a[i]]){ok=0;break;}
    if(!ok) continue;
    for(int i=0;i<k;i++) sumcnt[x+a[i]]++;
    a[k]=x; rec(k+1);
    for(int i=0;i<k;i++) sumcnt[x+a[i]]--;
  }
}
int main(int argc,char**argv){ L=atoi(argv[1]); num=atoi(argv[2]); den=atoi(argv[3]);
  rec(0); printf("f=floor(k^2*%d/%d) maxlen=%d\n",num,den,maxlen);
  for(int k=1;k<=maxlen;k++) printf(" len %d: %ld sets\n",k,cnt[k]); return 0; }
