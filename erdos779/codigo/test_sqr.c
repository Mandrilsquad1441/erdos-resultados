#include <time.h>
/* Control for s779c.c: the same Montgomery code; checks mont_sqr(a) == mont_mul(a,a) on
   random and edge-case inputs (moduli of 1..190 limbs, a = x-1, x = 2^(64L)-1), then times
   one Miller-Rabin test at 11.6k bits.  cc -O3 -march=native -o test_sqr test_sqr.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64; typedef __uint128_t u128;
#define MAXL 400
typedef struct { int L; u64 d[MAXL]; } big;

static void big_set(big*a,u64 v){memset(a,0,sizeof(*a));a->d[0]=v;a->L=1;}
static void big_mulsmall(big*a,u64 m){u128 c=0;for(int i=0;i<a->L;i++){c+=(u128)a->d[i]*m;a->d[i]=(u64)c;c>>=64;} if(c){a->d[a->L++]=(u64)c;}}
static void big_addsmall(big*a,u64 v){u128 c=v;for(int i=0;i<a->L&&c;i++){c+=a->d[i];a->d[i]=(u64)c;c>>=64;} if(c){a->d[a->L++]=(u64)c;}}
static void big_add(big*r,const big*a,const big*b){int L=a->L>b->L?a->L:b->L;u128 c=0;for(int i=0;i<L;i++){u128 s=c;if(i<a->L)s+=a->d[i];if(i<b->L)s+=b->d[i];r->d[i]=(u64)s;c=s>>64;}r->L=L;if(c)r->d[r->L++]=(u64)c;}
static int big_bits(const big*a){int L=a->L;while(L>1&&a->d[L-1]==0)L--;u64 t=a->d[L-1];int b=0;while(t){b++;t>>=1;}return 64*(L-1)+b;}
static u64 big_modsmall(const big*a,u64 m){u128 r=0;for(int i=a->L-1;i>=0;i--){r=((r<<64)|a->d[i])%m;}return (u64)r;}

/* Montgomery arithmetic modulo odd x with L limbs */
static int ML; static u64 Mx[MAXL], Minv, MR1[MAXL], MR2[MAXL];
static void mont_mul(u64*r,const u64*a,const u64*b){
  u64 t[2*MAXL+2]; memset(t,0,sizeof(u64)*(ML+2));
  for(int i=0;i<ML;i++){
    u128 c=0; u64 ai=a[i];
    for(int k=0;k<ML;k++){c+=(u128)ai*b[k]+t[k];t[k]=(u64)c;c>>=64;}
    c+=t[ML]; t[ML]=(u64)c; t[ML+1]=(u64)(c>>64);
    u64 m=t[0]*Minv; c=(u128)m*Mx[0]+t[0]; c>>=64;
    for(int k=1;k<ML;k++){c+=(u128)m*Mx[k]+t[k];t[k-1]=(u64)c;c>>=64;}
    c+=t[ML]; t[ML-1]=(u64)c; c>>=64; t[ML]=t[ML+1]+(u64)c;
  }
  /* conditional subtract */
  int ge=1; if(t[ML]==0){for(int k=ML-1;k>=0;k--){if(t[k]!=Mx[k]){ge=t[k]>Mx[k];break;}}}
  if(ge){u64 br=0;for(int k=0;k<ML;k++){u128 s=(u128)t[k]-Mx[k]-br;r[k]=(u64)s;br=(s>>64)?1:0;}}
  else memcpy(r,t,sizeof(u64)*ML);
}

static void mont_sqr(u64*r,const u64*a){
  u64 t[2*MAXL+2]; memset(t,0,sizeof(u64)*(2*ML+1));
  for(int i=0;i<ML;i++){ u128 c=0; u64 ai=a[i];
    for(int k=i+1;k<ML;k++){ c+=(u128)ai*a[k]+t[i+k]; t[i+k]=(u64)c; c>>=64; }
    t[i+ML]=(u64)c; }
  { u64 cr=0; for(int k=0;k<2*ML;k++){ u64 nc=t[k]>>63; t[k]=(t[k]<<1)|cr; cr=nc; } }
  { u128 c=0; for(int i=0;i<ML;i++){ c+=(u128)a[i]*a[i]+t[2*i]; t[2*i]=(u64)c; c>>=64; c+=t[2*i+1]; t[2*i+1]=(u64)c; c>>=64; } }
  u64 extra=0;
  for(int i=0;i<ML;i++){ u64 m=t[i]*Minv; u128 c=0;
    for(int k=0;k<ML;k++){ c+=(u128)m*Mx[k]+t[i+k]; t[i+k]=(u64)c; c>>=64; }
    u128 s=(u128)t[i+ML]+(u64)c+extra; t[i+ML]=(u64)s; extra=(u64)(s>>64); }
  u64*h=t+ML; int ge=1;
  if(!extra){ for(int k=ML-1;k>=0;k--){ if(h[k]!=Mx[k]){ ge=h[k]>Mx[k]; break; } } }
  if(ge){ u64 br=0; for(int k=0;k<ML;k++){ u128 d=(u128)h[k]-Mx[k]-br; r[k]=(u64)d; br=(d>>64)?1:0; } }
  else memcpy(r,h,sizeof(u64)*ML);
}
static void mont_setup(const big*x){
  ML=x->L; while(ML>1&&x->d[ML-1]==0)ML--; memcpy(Mx,x->d,sizeof(u64)*ML);
  u64 inv=1; for(int i=0;i<7;i++) inv*=2-Mx[0]*inv; Minv=(u64)(-inv);
  /* R mod x and R^2 mod x by doubling from 1 */
  u64 v[MAXL+1]; memset(v,0,sizeof(v)); v[0]=1;
  for(int s=0;s<2*64*ML;s++){
    u64 c=0; for(int k=0;k<ML;k++){u64 nc=v[k]>>63; v[k]=(v[k]<<1)|c; c=nc;} v[ML]=c;
    int ge=1; if(v[ML]==0){for(int k=ML-1;k>=0;k--){if(v[k]!=Mx[k]){ge=v[k]>Mx[k];break;}}}
    if(ge){u64 br=0;for(int k=0;k<ML;k++){u128 d=(u128)v[k]-Mx[k]-br;v[k]=(u64)d;br=(d>>64)?1:0;} v[ML]=0;}
    if(s==64*ML-1) memcpy(MR1,v,sizeof(u64)*ML);
  }
  memcpy(MR2,v,sizeof(u64)*ML);
}
/* Strong probable-prime (Miller-Rabin) test to one base; x odd > base */
static void powmod_mont(u64*acc,const u64*bm,const big*e){
  static u64 tab[16][MAXL]; u64 tmp[MAXL];
  memcpy(tab[1],bm,sizeof(u64)*ML); mont_mul(tmp,bm,bm);
  for(int w=3;w<16;w+=2) mont_mul(tab[w],tab[w-2],tmp);
  int nb=big_bits(e);
  memcpy(acc,MR1,sizeof(u64)*ML);
  int i=nb-1;
  while(i>=0){
    int bit=(e->d[i/64]>>(i%64))&1;
    if(!bit){mont_sqr(acc,acc);i--;continue;}
    int l=i-3; if(l<0)l=0;
    while(!((e->d[l/64]>>(l%64))&1)) l++;
    int val=0; for(int t=i;t>=l;t--){val=(val<<1)|((e->d[t/64]>>(t%64))&1); mont_sqr(acc,acc);}
    mont_mul(acc,acc,tab[val]); i=l-1;
  }
}
static int mr_test(const big*x,u64 base){
  mont_setup(x);
  u64 b[MAXL],acc[MAXL],m1[MAXL]; memset(b,0,sizeof(b)); b[0]=base;
  mont_mul(b,b,MR2);
  /* m1 = Montgomery form of -1 = x - R mod x */
  { u64 br=0; for(int k=0;k<ML;k++){u128 s=(u128)Mx[k]-MR1[k]-br; m1[k]=(u64)s; br=(s>>64)?1:0;} }
  big d=*x; d.d[0]-=1; int s=0;
  while(!(d.d[0]&1)){ /* shift right by 1 */
    for(int k=0;k<d.L;k++){ d.d[k]=(d.d[k]>>1)|((k+1<d.L)?(d.d[k+1]<<63):0); } s++; }
  powmod_mont(acc,b,&d);
  if(!memcmp(acc,MR1,sizeof(u64)*ML)) return 1;
  if(!memcmp(acc,m1,sizeof(u64)*ML)) return (s==1)?2:1;
  for(int r=1;r<s;r++){ mont_sqr(acc,acc); if(!memcmp(acc,m1,sizeof(u64)*ML)) return (r==s-1)?2:1; if(!memcmp(acc,MR1,sizeof(u64)*ML)) return 0; }
  return 0;
}
static int fermat(const big*x,u64 base){ return mr_test(x,base); }
static u64 inv_mod(u64 a,u64 m){ long long t=0,nt=1; long long r=m,nr=a%m; while(nr){long long q=r/nr; long long tt=t-q*nt;t=nt;nt=tt; long long rr=r-q*nr;r=nr;nr=rr;} if(t<0)t+=m; return (u64)t;}


static uint32_t *pr; static u64 np;
static void gen_primes(int logB){
  u64 B=1ULL<<logB; uint8_t*cmp=calloc(B/2+1,1);
  for(u64 i=3;i*i<=B;i+=2) if(!cmp[i/2]) for(u64 j=i*i;j<=B;j+=2*i) cmp[j/2]=1;
  np=1; for(u64 i=3;i<=B;i+=2) if(!cmp[i/2]) np++;
  pr=malloc(sizeof(uint32_t)*np); np=0; pr[np++]=2; for(u64 i=3;i<=B;i+=2) if(!cmp[i/2]) pr[np++]=(uint32_t)i;
  free(cmp);
}
static int p_test(const big*p,int j){ /* strong PRP to bases pr[j..j+7], and some base gives a^((p-1)/2) = -1 */
  int euler=0;
  for(int t=0;t<8;t++){ int r=mr_test(p,pr[j+t]); if(!r) return 0; if(r==2){euler=1; if(t>=3) break;} }
  return euler;
}
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}

int main(){ srand(12345); int sizes[]={1,2,3,7,59,62,63,177,182,190}; long bad=0,tot=0;
 for(int si=0;si<10;si++){ int L=sizes[si];
  for(int trial=0;trial<(L>100?20:200);trial++){
   big x; x.L=L; for(int i=0;i<L;i++) x.d[i]=((u64)rand()<<42)^((u64)rand()<<21)^(u64)rand()^((u64)rand()<<60); x.d[0]|=1; if(trial%3==0) x.d[L-1]|=1ULL<<63; if(x.d[L-1]==0) x.d[L-1]=1;
   if(trial%5==1){ for(int i=0;i<L;i++) x.d[i]=~0ULL; } /* x = 2^(64L)-1 */
   mont_setup(&x);
   u64 a[MAXL],r1[MAXL],r2[MAXL]; for(int i=0;i<ML;i++) a[i]=((u64)rand()<<42)^((u64)rand()<<21)^(u64)rand();
   /* reduce a below x by Montgomery-multiplying by R^2 then normal form is irrelevant; just ensure a < x via mont_mul with R1 (gives a*R*R^-1 = a mod x) */
   mont_mul(a,a,MR1);
   if(trial%7==2){ u64 br=0; for(int k=0;k<ML;k++){ u128 d=(u128)Mx[k]-(k==0)-br; a[k]=(u64)d; br=(d>>64)?1:0; } } /* a = x-1 */
   mont_mul(r1,a,a); mont_sqr(r2,a); tot++; if(memcmp(r1,r2,8*ML)){ bad++; if(bad<5) printf("mismatch L=%d trial=%d\n",L,trial); }
  } }
 printf("squaring tests %ld mismatches %ld\n",tot,bad);
 /* timing */
 big x; x.L=182; for(int i=0;i<182;i++) x.d[i]=0x9e3779b97f4a7c15ULL*(i+7)^0x7654321ULL; x.d[0]|=1; x.d[181]|=1ULL<<63;
 clock_t t0=clock(); int c=0; for(int i=0;i<3;i++) c+=mr_test(&x,3+2*i); printf("11.6k-bit MR (sqr) %.3f s\n",(double)(clock()-t0)/CLOCKS_PER_SEC/3);
 return 0; }
