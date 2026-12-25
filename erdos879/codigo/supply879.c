// Supply inequalities of Ovul's Lean theorem struct_of_supply (Erdos 879), checked through one-parameter conditions.
//   Supply(u,v,K,n):  for all d>=1 with K d^2 <= n:  pi(floor(v d/u)) + 1 + pi(floor(u n/(v d))) <= pi(floor(n/d)).
// Sufficient condition used (see write-up, Lemma 4), with t = floor(n/d) >= floor(sqrt(K n)):
//   C(u,v,K; t):  pi(floor(u (t+1)/v)) + 1 + pi(floor(v (t+1)/(u K))) <= pi(t).
// Usage: supply879 T          -> prints the largest t <= T failing C(5,9,6;t) and C(12,13,48;t)
//        supply879 T n1 n2    -> also checks Supply(5,9,6,n) and Supply(12,13,48,n) LITERALLY for n1<=n<=n2 (needs n2 <= T)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef long long i64;
static u64 *bits; static unsigned *pre; static i64 T;   // bit i <-> odd number 2i+1
static inline i64 pi_(i64 x){ if(x<2) return 0; if(x>T){fprintf(stderr,"pi out of range\n");exit(2);} i64 i=(x-1)/2; /* odd numbers 1,3,..,2i+1 <= x */
  i64 w=i>>6; int b=(int)(i&63); u64 mask=(b==63)?~0ULL:((1ULL<<(b+1))-1); return 1 + pre[w] + __builtin_popcountll(bits[w]&mask); }
int main(int argc,char**argv){ T=atoll(argv[1]); i64 nb=(T+1)/2+1; i64 nw=(nb+63)/64+1; bits=malloc(nw*8); memset(bits,0xff,nw*8); pre=malloc((nw+1)*sizeof(unsigned));
  bits[0]&=~1ULL; // 1 is not prime
  for(i64 i=1;(2*i+1)*(2*i+1)<=T+2;i++) if(bits[i>>6]>>(i&63)&1){ i64 p=2*i+1; for(i64 j=(p*p-1)/2;j<nb;j+=p) bits[j>>6]&=~(1ULL<<(j&63)); }
  { unsigned c=0; for(i64 w=0;w<nw;w++){ pre[w]=c; c+=__builtin_popcountll(bits[w]); } }
  // self-test of pi
  { i64 tv[]={1,2,3,10,100,1000,1000000}; i64 ex[]={0,1,2,4,25,168,78498}; for(int k=0;k<7;k++) if(tv[k]<=T&&pi_(tv[k])!=ex[k]){printf("pi self-test FAILED at %lld\n",tv[k]);return 1;} }
  i64 last1=0,last2=0,min1=-1,min2=-1; // largest failing t ; 
  for(i64 t=2;t<T;t++){ i64 pt=pi_(t);
    if(pi_(5*(t+1)/9)+1+pi_(3*(t+1)/10)>pt) last1=t;
    if(pi_(12*(t+1)/13)+1+pi_(13*(t+1)/576)>pt) last2=t; }
  printf("T=%lld pi(T)=%lld\nC(5,9,6;t) holds for all %lld < t < T ; last failure t=%lld\nC(12,13,48;t) holds for all %lld < t < T ; last failure t=%lld\n",T,pi_(T),last1,last1,last2,last2);
  (void)min1;(void)min2;
  if(argc>=4){ i64 n1=atoll(argv[2]),n2=atoll(argv[3]); i64 bad1=0,bad2=0,lastbad1=0,lastbad2=0,cnt=0;
    for(i64 n=n1;n<=n2;n++){ cnt++; int f1=0,f2=0;
      for(i64 d=1;6*d*d<=n;d++) if(pi_(9*d/5)+1+pi_(5*n/(9*d))>pi_(n/d)){f1=1;break;}
      for(i64 d=1;48*d*d<=n;d++) if(pi_(13*d/12)+1+pi_(12*n/(13*d))>pi_(n/d)){f2=1;break;}
      if(f1){bad1++;lastbad1=n;} if(f2){bad2++;lastbad2=n;} }
    printf("literal Supply check for %lld <= n <= %lld (%lld values): Supply(5,9,6) fails for %lld n (last %lld); Supply(12,13,48) fails for %lld n (last %lld)\n",n1,n2,cnt,bad1,lastbad1,bad2,lastbad2); }
  return 0; }
