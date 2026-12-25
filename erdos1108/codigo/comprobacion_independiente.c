/* coordinator's own check for #1108 (ii), written without reading powA.c / powB.c.
   For all nonempty S in {1..N}, s = sum_{i in S} i!.  Sieve: for each prime p <= B walk all 2^N subsets in
   Gray-code order keeping s mod p^2; mark s dead when p | s but p^2 does not.  Survivors: divide out every
   p <= B exactly (128-bit), and accept iff the cofactor R is 1, a square or a cube (valid since all s < B^5).
   usage: c1108 N B      prints every powerful s with its set, then a summary line. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static void pr(u128 v){ char b[64]; int i=63; b[i]=0; if(!v){putchar('0');return;} while(v){b[--i]='0'+(int)(v%10); v/=10;} fputs(b+i,stdout); }
static u128 iroot(u128 x, int k){ /* floor(x^(1/k)) */
  long double g = powl((long double)x, 1.0L/k); u128 r = (u128)g; if (r>2) r-=2; else r=0;
  for(;;){ u128 t=r+1, q=1; int ov=0; for(int j=0;j<k;j++){ if (q > ((u128)-1)/t){ov=1;break;} q*=t; } if (ov||q>x) return r; r=t; } }
int main(int argc, char**argv){
  int N=atoi(argv[1]); u64 B=strtoull(argv[2],0,10);
  u128 fact[40]; fact[0]=1; for(int i=1;i<=N;i++) fact[i]=fact[i-1]*i;
  u128 mx=0; for(int i=1;i<=N;i++) mx+=fact[i];
  u128 B5=(u128)B*B*B*B*B; if (!(B5>mx)){ printf("B^5 <= max sum, abort\n"); return 1; }
  u64 M=1ULL<<N; uint8_t *dead=calloc(M/8+1,1);
  char *sv=calloc(B+1,1); u64 np=0;
  for(u64 p=2;p<=B;p++) if(!sv[p]){ np++; for(u64 q=p*p;q<=B;q+=p) sv[q]=1; }
  for(u64 p=2;p<=B;p++) if(!sv[p]){
    u64 m=p*p, r[40], cur=0; for(int i=1;i<=N;i++) r[i]=(u64)(fact[i]%m);
    /* Gray code: subset g(k)=k^(k>>1); bit j <-> index j+1 */
    for(u64 k=1;k<M;k++){ int j=__builtin_ctzll(k); u64 g=k^(k>>1);
      if (g>>j & 1) { cur+=r[j+1]; if(cur>=m) cur-=m; } else { cur+= m - r[j+1]; if(cur>=m) cur-=m; }
      if (cur%p==0 && cur!=0) dead[g>>3] |= 1<<(g&7);
    }
  }
  u64 surv=0, pw=0;
  for(u64 g=1; g<M; g++) if(!(dead[g>>3]>>(g&7)&1)){
    surv++; u128 s=0; for(int i=0;i<N;i++) if(g>>i&1) s+=fact[i+1];
    u128 R=s; int ok=1;
    for(u64 p=2;p<=B && ok;p++) if(!sv[p] && R%p==0){ int e=0; while(R%p==0){R/=p;e++;} if(e==1) ok=0; }
    if(!ok) continue; /* cannot happen after the sieve; kept as a guard */
    u128 a=iroot(R,2), b=iroot(R,3);
    if (R==1 || a*a==R || b*b*b==R){ pw++; printf("POWERFUL "); pr(s); printf(" set"); for(int i=0;i<N;i++) if(g>>i&1) printf(" %d",i+1); printf("\n"); }
  }
  printf("N=%d B=%llu primes=%llu survivors=%llu powerful=%llu\n",N,(unsigned long long)B,(unsigned long long)np,(unsigned long long)surv,(unsigned long long)pw);
  return 0; }
