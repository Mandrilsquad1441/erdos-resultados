/* pi_lucy.c -- prime counting pi(x) by the Lucy_Hedgehog / Legendre-type recursion
 *   S(v,p) = S(v,p-1) - [S(v/p,p-1) - S(p-1,p-1)],  over v in {floor(x/k)}.
 * O(x^{3/4}) time, O(sqrt x) memory.  Independent of any sieve of [1,x].
 * usage: pi_lucy x1 x2 ...   prints pi(x) for each argument. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
static uint64_t isqrt(uint64_t x){ uint64_t r=(uint64_t)sqrtl((long double)x); while(r*r>x) r--; while((r+1)*(r+1)<=x) r++; return r; }
static uint64_t pi_of(uint64_t x){
  if(x<2) return 0;
  uint64_t r=isqrt(x);
  int64_t *lo=malloc(sizeof(int64_t)*(r+2)), *hi=malloc(sizeof(int64_t)*(r+2));
  /* lo[v] = S(v) for v<=r ; hi[k] = S(x/k) for k<=r */
  for(uint64_t v=1;v<=r;v++) lo[v]=(int64_t)v-1;
  for(uint64_t k=1;k<=r;k++) hi[k]=(int64_t)(x/k)-1;
  for(uint64_t p=2;p<=r;p++){
    if(lo[p]==lo[p-1]) continue;      /* p not prime */
    int64_t sp=lo[p-1]; uint64_t p2=p*p;
    /* update hi[k] for x/k >= p2 */
    uint64_t kmax = x/p2; if(kmax>r) kmax=r;
    for(uint64_t k=1;k<=kmax;k++){
      uint64_t kp=k*p;
      int64_t t = (kp<=r)? hi[kp] : lo[x/kp];
      hi[k] -= t - sp;
    }
    for(uint64_t v=r; v>=p2; v--) lo[v] -= lo[v/p]-sp;
  }
  uint64_t res=(uint64_t)hi[1]; free(lo); free(hi); return res;
}
int main(int c,char**v){ for(int i=1;i<c;i++){ uint64_t x=strtoull(v[i],0,10); printf("pi(%llu) = %llu\n",(unsigned long long)x,(unsigned long long)pi_of(x)); } return 0; }
