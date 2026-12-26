/* Program C (independent of lucasv.c): Fibonacci pair (F_m, F_{m+1}) "index multiplication"
   modulo w; 64-bit limbs, product-then-reduce (separated operand scanning) Montgomery.
   For every prime r <= Y (plain bit sieve), multiplies the index by r exactly e_r times,
   e_r = floor(L2 / log2 r + 1e-9), L2 >= log2(w+1) given on the command line.
   Prints F_S mod w (hex). usage: fibpair64 Y L2 < "k w_hex R2_hex ninv64_hex" */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
#define ML 40
static int k; static u64 W[ML], RR[ML], np;
static void rd(u64 *a){ static char s[8192]; if(scanf("%8191s",s)!=1) exit(2); memset(a,0,8*ML); int L=strlen(s),pos=0;
  for(int i=L-1;i>=0;i--,pos++){ int c=s[i], v= c<='9'? c-'0' : (c|32)-'a'+10; a[pos/16] |= (u64)v << (4*(pos%16)); } }
static void pr(const u64 *a){ int i=k-1; while(i>0&&!a[i]) i--; printf("%llx",(unsigned long long)a[i]); for(i--;i>=0;i--) printf("%016llx",(unsigned long long)a[i]); printf("\n"); }
static int ge(const u64 *a,const u64 *b){ for(int i=k-1;i>=0;i--) if(a[i]!=b[i]) return a[i]>b[i]; return 1; }
static void sub_w(u64 *a){ u64 br=0; for(int i=0;i<k;i++){ u64 x=a[i], y=W[i]; u64 d=x-y-br; br = (x<y) || (x==y && br) ? 1:0; a[i]=d; } }
static void add(u64 *r,const u64 *a,const u64 *b){ u64 c=0; for(int i=0;i<k;i++){ u128 s=(u128)a[i]+b[i]+c; r[i]=(u64)s; c=(u64)(s>>64); } if(c||ge(r,W)) sub_w(r); }
static void sub(u64 *r,const u64 *a,const u64 *b){ u64 br=0; for(int i=0;i<k;i++){ u64 x=a[i], y=b[i]; u64 d=x-y-br; br=(x<y)||(x==y&&br)?1:0; r[i]=d; }
  if(br){ u64 c=0; for(int i=0;i<k;i++){ u128 s=(u128)r[i]+W[i]+c; r[i]=(u64)s; c=(u64)(s>>64);} } }
static void mul(u64 *r,const u64 *a,const u64 *b){
  u64 t[2*ML+2]; memset(t,0,8*(2*k+2));
  for(int i=0;i<k;i++){ u64 c=0; for(int j=0;j<k;j++){ u128 s=(u128)a[i]*b[j]+t[i+j]+c; t[i+j]=(u64)s; c=(u64)(s>>64); } t[i+k]=c; }
  for(int i=0;i<k;i++){ u64 m=t[i]*np; u64 c=0; for(int j=0;j<k;j++){ u128 s=(u128)m*W[j]+t[i+j]+c; t[i+j]=(u64)s; c=(u64)(s>>64); }
    for(int j=i+k;c && j<=2*k;j++){ u128 s=(u128)t[j]+c; t[j]=(u64)s; c=(u64)(s>>64); } }
  u64 *h=t+k; if(h[k]||ge(h,W)) sub_w(h); memcpy(r,h,8*k); }
int main(int argc,char**argv){ long Y=atol(argv[1]); double L2=atof(argv[2]);
  if(scanf("%d",&k)!=1) return 2; rd(W); rd(RR); { char s[40]; if(scanf("%39s",s)!=1) return 2; np=strtoull(s,0,16); }
  u64 one[ML]={0}, z[ML]={0}, f[ML], g[ML], bf[ML], bg[ML], t1[ML], t2[ML], t3[ML], R1[ML];
  one[0]=1; mul(R1,one,RR);
  memcpy(f,R1,8*k); memcpy(g,R1,8*k); /* (F_1,F_2) */
  char *comp=calloc(Y+1,1); long np_=0; double lsum=0;
  for(long i=2;i<=Y;i++){ if(comp[i]) continue; if((double)i*i<=Y) for(long j=i*i;j<=Y;j+=i) comp[j]=1;
    int e=(int)floor(L2/log2((double)i)+1e-9); if(e<1) e=1; np_++; lsum+=e*log2((double)i);
    for(int rep=0;rep<e;rep++){ memcpy(bf,f,8*k); memcpy(bg,g,8*k); memcpy(f,z,8*k); memcpy(g,R1,8*k);
      int top=62; while(!((i>>top)&1)) top--;
      for(int b=top;b>=0;b--){ add(t1,g,g); sub(t1,t1,f); mul(t2,f,t1); mul(t1,f,f); mul(t3,g,g); add(g,t1,t3); memcpy(f,t2,8*k);
        if((i>>b)&1){ mul(t1,f,bg); mul(t2,g,bf); mul(t3,f,bf); add(t1,t1,t2); sub(t1,t1,t3); mul(t2,g,bg); add(g,t2,t3); memcpy(f,t1,8*k); } } } }
  u64 out[ML]; mul(out,f,one); fprintf(stderr,"primes %ld log2S %.0f\n",np_,lsum); pr(out); return 0; }
