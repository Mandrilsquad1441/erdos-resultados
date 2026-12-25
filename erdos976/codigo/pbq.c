/* pbq.c - Program B (quadratics): list all m in [1,M] with f(m)=m^2+b*m+c prime,
   by a complete sieve: every prime p <= sqrt(f(M)) is sieved out along the
   residue classes m = r (mod p), r a root of f mod p (found by Tonelli-Shanks).
   A value left unmarked has no prime factor <= sqrt(f(m)) other than itself,
   so it is prime.  No probabilistic test is used.  Requires f(M) < 2^64, M < 2^32. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static long long B,C;   /* f = x^2 + B x + C */
static u128 F(u64 m){ return (u128)m*m + (u128)B*m + (u128)C; }
static u64 pw(u64 a,u64 e,u64 p){ u64 r=1; a%=p; while(e){ if(e&1) r=r*a%p; a=a*a%p; e>>=1;} return r; }
/* sqrt of a mod odd prime p (a a nonzero QR), Tonelli-Shanks; p < 2^32 */
static u64 tsqrt(u64 a,u64 p){
  if(p%4==3) return pw(a,(p+1)/4,p);
  u64 q=p-1; int s=0; while(!(q&1)){q>>=1;s++;}
  u64 z=2; while(pw(z,(p-1)/2,p)!=p-1) z++;
  u64 c=pw(z,q,p), x=pw(a,(q+1)/2,p), t=pw(a,q,p); int m=s;
  while(t!=1){ int i=0; u64 tt=t; while(tt!=1){ tt=tt*tt%p; i++; }
    u64 b=c; for(int j=0;j<m-i-1;j++) b=b*b%p;
    x=x*b%p; c=b*b%p; t=t*c%p; m=i; }
  return x;
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: pbq b c M outfile\n");return 1;}
  B=atoll(argv[1]); C=atoll(argv[2]); u64 M=strtoull(argv[3],0,10);
  u128 fM=F(M); u64 L=(u64)sqrtl((long double)fM); while((u128)(L+1)*(L+1)<=fM) L++; while((u128)L*L>fM) L--;
  /* odd-only prime sieve up to L */
  u64 nb=L/2+1; uint8_t *ps=calloc(nb/8+1,1);   /* bit i <-> 2i+1 composite */
  for(u64 i=1; (2*i+1)*(2*i+1)<=L; i++) if(!(ps[i>>3]>>(i&7)&1)){ u64 p=2*i+1; for(u64 j=(p*p)/2;j<nb;j+=p) ps[j>>3]|=1<<(j&7); }
  uint8_t *cm=calloc(M/8+2,1);   /* bit m set <=> f(m) composite (found factor) */
  #define MARK(m) cm[(m)>>3]|=(uint8_t)(1u<<((m)&7))
  u64 nprimes=0, nsieved=0;
  for(u64 p=2;p<=L;p++){
    if(p>2 && (!(p&1) || (ps[p/2>>3]>>((p/2)&7)&1))) continue;
    nprimes++;
    u64 roots[2]; int nr=0;
    if(p==2){ for(u64 r=0;r<2;r++) if((r*r+B*r+C)%2==0) roots[nr++]=r; }
    else{
      long long Dl=B*B-4*C; u64 D=(u64)(((Dl%(long long)p)+(long long)p)%(long long)p);
      u64 inv2=(p+1)/2, bm=(u64)((((-B)%(long long)p)+(long long)p)%(long long)p);
      if(D==0){ roots[nr++]=bm*inv2%p; }
      else if(pw(D,(p-1)/2,p)==1){ u64 s=tsqrt(D,p); if(s*s%p!=D){fprintf(stderr,"TS fail p=%llu\n",p);return 3;}
        roots[nr++]=(bm+s)%p*inv2%p; roots[nr++]=(bm+p-s)%p*inv2%p; }
    }
    for(int j=0;j<nr;j++){ u64 r=roots[j];
      if((u64)((F(r)%p))!=0 && r!=0){fprintf(stderr,"root fail\n");return 4;}
      u64 m= r==0? p : r;
      if(m<=M && F(m)==(u128)p) m+=p;    /* f(m)=p itself is not a witness */
      for(; m<=M; m+=p){ MARK(m); nsieved++; } }
  }
  FILE*fo=fopen(argv[4],"wb"); u64 cnt=0;
  for(u64 m=1;m<=M;m++) if(!(cm[m>>3]>>(m&7)&1)){ uint32_t w=(uint32_t)m; fwrite(&w,4,1,fo); cnt++; }
  fclose(fo);
  printf("b=%lld c=%lld M=%llu L=%llu sieving_primes=%llu marks=%llu primes=%llu\n",B,C,M,L,nprimes,nsieved,cnt);
  return 0;
}
