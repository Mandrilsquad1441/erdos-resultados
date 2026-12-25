// r=3: exhaustive search of three disjoint intervals in [1,N], each of length >= d, product a square.
// Intervals are (a,b] = {a+1..b}. Hash = XOR of 64-bit keys of primes with odd exponent. Hits are re-checked exactly elsewhere.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static uint64_t sm(uint64_t *s){uint64_t z=(*s+=0x9E3779B97F4A7C15ULL);z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL;z=(z^(z>>27))*0x94D049BB133111EBULL;return z^(z>>31);}
int main(int argc,char**argv){
  int N=atoi(argv[1]), d=atoi(argv[2]);
  int *spf=calloc(N+1,sizeof(int)); uint64_t *key=calloc(N+1,8), *h=calloc(N+1,8); int *np=calloc(N+2,sizeof(int));
  uint64_t seed=20261225;
  for(int i=2;i<=N;i++) if(!spf[i]){ key[i]=sm(&seed); for(int j=i;j<=N;j+=i) if(!spf[j]) spf[j]=i; }
  for(int n=1;n<=N;n++){ uint64_t s=0; int m=n; while(m>1){int p=spf[m],e=0; while(m%p==0){m/=p;e++;} if(e&1) s^=key[p];} h[n]=h[n-1]^s; }
  // np[x] = smallest prime > x (or N+1)
  { int nx=N+1; for(int x=N;x>=0;x--){ np[x]=nx; if(x>=2&&spf[x]==x) nx=x; } }
  // table of intervals (a,b], b-a>=d
  uint64_t cnt=0; for(int a=0;a+d<=N;a++) cnt+=N-(a+d)+1;
  uint64_t T=1; while(T<2*cnt) T<<=1; 
  uint64_t *tk=malloc(T*8); uint32_t *tv=malloc(T*4); memset(tv,0xff,T*4);
  for(int a=0;a+d<=N;a++) for(int b=a+d;b<=N;b++){ uint64_t k=h[a]^h[b]; uint64_t i=(k*0x9E3779B97F4A7C15ULL)>>40; i&=T-1; while(tv[i]!=0xffffffffu) i=(i+1)&(T-1); tk[i]=k; tv[i]=(uint32_t)a*65536u+b; }
  fprintf(stderr,"N=%d d=%d intervals=%llu table=%llu\n",N,d,(unsigned long long)cnt,(unsigned long long)T);
  uint64_t tops=0,look=0,sol=0;
  for(int n6=2*d;n6<=N;n6++) for(int n5=n6-d;n5>=0;n5--){
    if(np[n5]<=n6) break;            // a prime in (n5,n6]: impossible (occurs once). Going lower only adds more.
    if(2*(n5+1)<=n6) break;
    tops++; uint64_t h3=h[n5]^h[n6];
    for(int n3=d;n3+d<=n5;n3++){
      int lim=n5; if(2*np[n3]>n6 && np[n3]-1<lim) lim=np[n3]-1; // I2 cannot contain a prime > n6/2
      for(int n4=n3+d;n4<=lim;n4++){
        uint64_t k=h3^h[n3]^h[n4]; look++;
        uint64_t i=(k*0x9E3779B97F4A7C15ULL)>>40; i&=T-1;
        while(tv[i]!=0xffffffffu){ if(tk[i]==k){ int a=tv[i]>>16,b=tv[i]&65535; if(b<=n3){ sol++; int l1=b-a,l2=n4-n3,l3=n6-n5; int mn=l1<l2?l1:l2; if(l3<mn)mn=l3; printf("%d  [%d,%d] [%d,%d] [%d,%d]\n",mn,a+1,b,n3+1,n4,n5+1,n6);} } i=(i+1)&(T-1);} 
      }
    }
  }
  fprintf(stderr,"tops=%llu lookups=%llu solutions=%llu\n",(unsigned long long)tops,(unsigned long long)look,(unsigned long long)sol);
  return 0;
}
