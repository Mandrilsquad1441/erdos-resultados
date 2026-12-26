/* Program B: V-ladder (Lucas sequence P=3,Q=1, V_n = L_{2n}) modulo N with
   Montgomery arithmetic. Computes V_{S} mod N where S = prod_{r<=Y prime} r^{e_r},
   e_r = max e with r^e <= B (B given as bit length: r^e < 2^bbits).
   Input on stdin (hex, little endian not needed): nlimbs, N, R2 (=2^(128*nlimbs) mod N), ninv.
   Output: V_S mod N in hex (normal form).  usage: lucasv Y bbits < input */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
#define MAXL 48
static int n; static uint64_t N[MAXL], R2[MAXL], ninv;
static void readhex(uint64_t *a){ char buf[4096]; if(scanf("%4095s",buf)!=1){fprintf(stderr,"read\n");exit(1);} 
  memset(a,0,sizeof(uint64_t)*MAXL); int L=strlen(buf); int limb=0,sh=0;
  for(int i=L-1;i>=0;i--){ char c=buf[i]; int v=(c>='0'&&c<='9')?c-'0':(c>='a'&&c<='f')?c-'a'+10:(c>='A'&&c<='F')?c-'A'+10:-1;
    if(v<0){fprintf(stderr,"bad hex\n");exit(1);} a[limb]|=((uint64_t)v)<<sh; sh+=4; if(sh==64){sh=0;limb++; if(limb>=MAXL){fprintf(stderr,"too big\n");exit(1);}} } }
static void printhex(const uint64_t *a){ int i=n-1; while(i>0&&a[i]==0)i--; printf("%llx",(unsigned long long)a[i]); for(i--;i>=0;i--) printf("%016llx",(unsigned long long)a[i]); printf("\n"); }
static int geq(const uint64_t *a,const uint64_t *b){ for(int i=n-1;i>=0;i--){ if(a[i]!=b[i]) return a[i]>b[i]; } return 1; }
static void subN(uint64_t *a,const uint64_t *b){ uint64_t br=0; for(int i=0;i<n;i++){ u128 t=(u128)a[i]-b[i]-br; a[i]=(uint64_t)t; br=(t>>64)?1:0; } }
static void addmod(uint64_t *r,const uint64_t *a,const uint64_t *b){ uint64_t c=0; for(int i=0;i<n;i++){ u128 t=(u128)a[i]+b[i]+c; r[i]=(uint64_t)t; c=(uint64_t)(t>>64);} if(c||geq(r,N)) subN(r,N); }
static void submod(uint64_t *r,const uint64_t *a,const uint64_t *b){ uint64_t br=0; for(int i=0;i<n;i++){ u128 t=(u128)a[i]-b[i]-br; r[i]=(uint64_t)t; br=(t>>64)?1:0; } if(br){ uint64_t c=0; for(int i=0;i<n;i++){ u128 t=(u128)r[i]+N[i]+c; r[i]=(uint64_t)t; c=(uint64_t)(t>>64);} } }
static void mmul(uint64_t *r,const uint64_t *a,const uint64_t *b){ /* CIOS */
  uint64_t t[MAXL+2]; memset(t,0,sizeof(uint64_t)*(n+2));
  for(int i=0;i<n;i++){ uint64_t c=0; for(int j=0;j<n;j++){ u128 s=(u128)a[j]*b[i]+t[j]+c; t[j]=(uint64_t)s; c=(uint64_t)(s>>64);} u128 s=(u128)t[n]+c; t[n]=(uint64_t)s; t[n+1]=(uint64_t)(s>>64);
    uint64_t m=t[0]*ninv; s=(u128)m*N[0]+t[0]; c=(uint64_t)(s>>64);
    for(int j=1;j<n;j++){ s=(u128)m*N[j]+t[j]+c; t[j-1]=(uint64_t)s; c=(uint64_t)(s>>64);} s=(u128)t[n]+c; t[n-1]=(uint64_t)s; t[n]=t[n+1]+(uint64_t)(s>>64); }
  if(t[n]||geq(t,N)) subN(t,N); memcpy(r,t,sizeof(uint64_t)*n); }
static uint64_t TWO[MAXL];
/* V_k(P) with Q=1, in Montgomery form */
static void ladder(uint64_t *res,const uint64_t *P,uint64_t k){
  uint64_t A[MAXL],B[MAXL],T[MAXL]; memcpy(A,TWO,8*n); memcpy(B,P,8*n);
  int top=63; while(top>=0 && !((k>>top)&1)) top--;
  for(int i=top;i>=0;i--){ if((k>>i)&1){ mmul(T,A,B); submod(A,T,P); mmul(T,B,B); submod(B,T,TWO);} else { mmul(T,A,B); submod(B,T,P); mmul(T,A,A); submod(A,T,TWO);} }
  memcpy(res,A,8*n); }
int main(int argc,char**argv){ if(argc<3){fprintf(stderr,"usage\n");return 1;} uint64_t Y=strtoull(argv[1],0,10); int bbits=atoi(argv[2]);
  if(scanf("%d",&n)!=1) return 1; readhex(N); readhex(R2); { char buf[64]; scanf("%63s",buf); ninv=strtoull(buf,0,16);} 
  uint64_t one[MAXL]; memset(one,0,sizeof one); one[0]=1; uint64_t V[MAXL],three[MAXL]; memset(three,0,sizeof three); three[0]=3; uint64_t two[MAXL]; memset(two,0,sizeof two); two[0]=2;
  mmul(TWO,two,R2); mmul(V,three,R2);
  /* segmented sieve of primes up to Y */
  uint64_t sq=(uint64_t)sqrt((double)Y)+2; char *small=calloc(sq+1,1); for(uint64_t i=2;i*i<=sq;i++) if(!small[i]) for(uint64_t j=i*i;j<=sq;j+=i) small[j]=1;
  uint64_t *sp=malloc(sizeof(uint64_t)*(sq+1)); int ns=0; for(uint64_t i=2;i<=sq;i++) if(!small[i]) sp[ns++]=i;
  const uint64_t SEG=1<<22; char *seg=malloc(SEG); uint64_t cnt=0; double lb=0;
  for(uint64_t lo=2;lo<=Y;lo+=SEG){ uint64_t hi=lo+SEG-1; if(hi>Y) hi=Y; memset(seg,0,SEG);
    for(int k=0;k<ns;k++){ uint64_t p=sp[k]; if(p*p>hi) break; uint64_t st=((lo+p-1)/p)*p; if(st<p*p) st=p*p; for(uint64_t j=st;j<=hi;j+=p) seg[j-lo]=1; }
    for(uint64_t x=lo;x<=hi;x++) if(!seg[x-lo]){ uint64_t r=x; /* exponent: r^e < 2^bbits */
        double lr=log2((double)r); int e=(int)floor((bbits-1e-9)/lr); if(e<1) e=1; 
        for(int t=0;t<e;t++) ladder(V,V,r); cnt++; lb+=e*lr; } }
  uint64_t out[MAXL]; mmul(out,V,one);
  fprintf(stderr,"primes used %llu, log2 S ~ %.0f\n",(unsigned long long)cnt,lb);
  printhex(out); return 0; }
