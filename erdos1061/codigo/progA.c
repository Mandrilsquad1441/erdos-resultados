// Program A for Erdos #1061: per-n counts c(n) = #{1<=a<n/2 : sigma(a)+sigma(n-a)=sigma(n)}
// (unordered pairs; ordered count is 2*c(n), a=n/2 never works).
// Loop order: a-block outer, n inner, a innermost with NEON on a reversed sigma array.
// Also p(n) = number of those a with gcd(a,n)=1 (primitive pairs): blocks with a hit are rescanned in scalar code.
// usage: progA X alo ahi out.bin outprim.bin -> handles a in [alo, ahi), writes uint32 c_part[0..X], p_part[0..X]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <arm_neon.h>
#define AB 8192
static long gcdl(long a,long b){while(b){long t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){
  long X=atol(argv[1]); long alo=atol(argv[2]), ahi=atol(argv[3]);
  uint32_t *s=aligned_alloc(64,((X+1+AB+64)*4+63)/64*64);
  uint32_t *R=aligned_alloc(64,((X+1+AB+64)*4+63)/64*64);
  uint32_t *c=calloc(X+1,4); uint32_t *pc=calloc(X+1,4);
  memset(s,0,(X+1+AB+64)*4);
  // divisor-sum sieve
  for(long d=1;d<=X;d++) for(long m=d;m<=X;m+=d) s[m]+=(uint32_t)d;
  // R[j]=s[X-j], j=0..X ; padding beyond with 0xFFFFFFF0 pattern never used
  for(long j=0;j<=X;j++) R[j]=s[X-j];
  if(alo<1) alo=1;
  for(long a0=alo;a0<ahi;a0+=AB){
    long a1=a0+AB; if(a1>ahi) a1=ahi;
    // n must satisfy a < n/2, i.e. n >= 2a+1 ; for n >= 2*a1-1 whole block is valid
    for(long n=2*a0+1;n<=X;n++){
      long ae=(n-1)/2+1; if(ae>a1) ae=a1;   // a in [a0, ae)
      long len=ae-a0;
      const uint32_t *p=s+a0; const uint32_t *q=R+(X-n+a0); // q[i]=s[n-a0-i]
      uint32_t t=s[n];
      uint32x4_t tv=vdupq_n_u32(t);
      uint32x4_t c0=vdupq_n_u32(0),c1=c0,c2=c0,c3=c0;
      long i=0;
      for(;i+16<=len;i+=16){
        c0=vsubq_u32(c0,vceqq_u32(vaddq_u32(vld1q_u32(p+i),vld1q_u32(q+i)),tv));
        c1=vsubq_u32(c1,vceqq_u32(vaddq_u32(vld1q_u32(p+i+4),vld1q_u32(q+i+4)),tv));
        c2=vsubq_u32(c2,vceqq_u32(vaddq_u32(vld1q_u32(p+i+8),vld1q_u32(q+i+8)),tv));
        c3=vsubq_u32(c3,vceqq_u32(vaddq_u32(vld1q_u32(p+i+12),vld1q_u32(q+i+12)),tv));
      }
      uint32_t k=vaddvq_u32(vaddq_u32(vaddq_u32(c0,c1),vaddq_u32(c2,c3)));
      for(;i<len;i++) k+=(p[i]+q[i]==t);
      c[n]+=k;
      if(k){ uint32_t k2=0; for(long j=0;j<len;j++) if(p[j]+q[j]==t){ k2++; if(gcdl(a0+j,n)==1) pc[n]++; }
        if(k2!=k){fprintf(stderr,"rescan mismatch n=%ld\n",n); return 2;} }
    }
  }
  FILE*f=fopen(argv[4],"wb"); fwrite(c,4,X+1,f); fclose(f);
  f=fopen(argv[5],"wb"); fwrite(pc,4,X+1,f); fclose(f);
  unsigned long long P=0; for(long n=1;n<=X;n++) P+=pc[n];
  unsigned long long S=0; for(long n=1;n<=X;n++) S+=c[n];
  printf("X=%ld a in [%ld,%ld) partial unordered sum=%llu primitive=%llu\n",X,alo,ahi,S,P);
  return 0;
}
